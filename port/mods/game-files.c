/* Save-folder files that 0.1.32 reads and writes too. Each write goes to a temporary file beside the
   destination, which is then renamed into place (or linked, for a file that must not exist yet). */
#include "game-files.h"
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#include <io.h>
#define SYNC _commit
#define MKDIR(path) _mkdir(path)
#else
#include <unistd.h>
#define SYNC fsync
#define MKDIR(path) mkdir(path,0700)
#endif
#include "../../decomp/include/menu-state.h"
extern int SaveData(int);

int game_file_path(char *path, const char *format, unsigned slot) {
    int n = snprintf(path, GAME_PATH, format, getDocumentFolder(), slot);
    return slot < 6 && n > 0 && n < GAME_PATH;
}

int game_mod_directory(const char *id) {
    char path[GAME_PATH];
    int n = snprintf(path, sizeof path, "%s/moddata", getDocumentFolder());
    if (n < 0 || n >= GAME_PATH || (MKDIR(path) && errno != EEXIST)) return 0;
    n = snprintf(path, sizeof path, "%s/moddata/%s", getDocumentFolder(), id);
    return n > 0 && n < GAME_PATH && (!MKDIR(path) || errno == EEXIST);
}

int port_game_selection_tip(const char *key) {
    char path[GAME_PATH];
    if (!key || strcmp(key,"selection_tip") || !game_mod_directory("bulk_sell") ||
        !game_file_path(path,"%s/moddata/bulk_sell/selection_tip.flag",0)) return -1;
    FILE *f = fopen(path,"wx");
    if (!f) return errno == EEXIST ? 0 : -1;
    return fclose(f) ? -1 : 1;
}

int game_publish(const char *path, const void *data, size_t bytes, int create) {
    char temp[GAME_PATH+48];
    int n = snprintf(temp, sizeof temp, "%s.%lu.tmp", path, (unsigned long)getpid());
    if (n < 0 || (size_t)n >= sizeof temp) return 0;
    FILE *f = fopen(temp, "wbx");
    if (!f) return 0;
    int ok = fwrite(data,1,bytes,f) == bytes && !fflush(f) && !SYNC(fileno(f));
    if (fclose(f)) ok = 0;
#ifdef _WIN32
    if (ok) ok = MoveFileExA(temp,path,MOVEFILE_WRITE_THROUGH | (create ? 0 : MOVEFILE_REPLACE_EXISTING));
#else
    if (ok) ok = create ? !link(temp,path) : !rename(temp,path);
#endif
    if (!ok || create) remove(temp);
    return ok;
}

/* SaveData owns serialization. Its port hook hands only requested checkpoints
   to this writer, so a failed replacement is observable by the caller. */
static int publishing;
int port_game_publish_save(const char *name, const void *data, unsigned bytes) {
    if (!publishing) return -1;
    char path[GAME_PATH];
    int n = snprintf(path,sizeof path,"%s/%s",getDocumentFolder(),name);
    return n > 0 && n < GAME_PATH && game_publish(path,data,bytes,0);
}
int game_checkpoint(void) {
    if (SelectedSaveSlot >= 6 || publishing) return 0;
    publishing = 1;
    int ok = SaveData(SelectedSaveSlot);
    publishing = 0;
    return ok == 1;
}
