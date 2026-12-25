/* the launcher's game settings as port flags (host code, no SDL). Parsed here, applied by the SDL
   backends (backend-sdl3.c, backend-sdl.c); the headless backend ignores them.

     --window WxH          initial window size in pixels (default 1600x960, 2x of 800x480)
     --fullscreen          borderless fullscreen on the current display (F11 or Alt+Enter toggles in SDL3)
     --scale-mode MODE     letterbox | integer | stretch, optionally with ",linear" or ",nearest" (default
                           letterbox,nearest)
     --bindings FILE       keyboard bindings: lines "ACTION KEY" (ACTION = up down left right attack back, KEY an SDL
                           key name such as W, Up, Return, Space, Escape); an action named in the file loses its
                           default keys; up to 4 keys per action; # comments
     --volume M[,E]        music and effects volume 0-100 (E defaults to M) */
#include "backend.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

HostSettings hostSettings = {1600, 960, 0, SCALE_LETTERBOX, 0, 100, 100, NULL};

static const char *const ACTIONS[BIND_ACTIONS] = {"up", "down", "left", "right", "attack", "back"};
static const char *const DEFAULTS[BIND_ACTIONS][BIND_KEYS] = {
    {"Up", "W"}, {"Down", "S"}, {"Left", "A"}, {"Right", "D"}, {"Z", "Return", "Space"}, {"Escape", "Backspace"}};

static int percent(const char *text, int *out) {
    char *end;
    long v = strtol(text, &end, 10);
    if (end == text || v < 0 || v > 100) return 0;
    *out = (int)v;
    return 1;
}

int host_settings_arg(int argc, char **argv, int *i) {
    const char *a = argv[*i], *v = *i + 1 < argc ? argv[*i + 1] : NULL;
    if (!strcmp(a, "--fullscreen")) return hostSettings.fullscreen = 1;
    if (!strcmp(a, "--window") || !strcmp(a, "--scale-mode") || !strcmp(a, "--bindings") || !strcmp(a, "--volume")) {
        if (!v) return fprintf(stderr, "%s needs a value\n", a), -1;
        ++*i;
    } else return 0;
    if (!strcmp(a, "--window")) {
        int w, h;
        char tail;
        if (sscanf(v, "%dx%d%c", &w, &h, &tail) != 2 || w < 200 || h < 120 || w > 16384 || h > 16384)
            return fprintf(stderr, "--window: expected WxH (200x120 to 16384x16384), got %s\n", v), -1;
        hostSettings.windowW = w, hostSettings.windowH = h;
    } else if (!strcmp(a, "--scale-mode")) {
        char mode[16] = "", filter[16] = "nearest";
        if (sscanf(v, "%15[a-z],%15[a-z]", mode, filter) < 1) mode[0] = 0;
        if (!strcmp(mode, "letterbox")) hostSettings.scaleMode = SCALE_LETTERBOX;
        else if (!strcmp(mode, "integer")) hostSettings.scaleMode = SCALE_INTEGER;
        else if (!strcmp(mode, "stretch")) hostSettings.scaleMode = SCALE_STRETCH;
        else return fprintf(stderr, "--scale-mode: letterbox, integer or stretch[,linear|nearest], got %s\n", v), -1;
        if (strcmp(filter, "nearest") && strcmp(filter, "linear"))
            return fprintf(stderr, "--scale-mode: filter must be linear or nearest, got %s\n", v), -1;
        hostSettings.linear = !strcmp(filter, "linear");
    } else if (!strcmp(a, "--bindings")) {
        char names[BIND_ACTIONS][BIND_KEYS][32];
        if (!host_bindings(v, names)) return -1;
        hostSettings.bindings = v;
    } else {
        const char *comma = strchr(v, ',');
        if (!percent(v, &hostSettings.music) || !percent(comma ? comma + 1 : v, &hostSettings.effects))
            return fprintf(stderr, "--volume: expected M[,E] with 0-100, got %s\n", v), -1;
    }
    return 1;
}

int host_bindings(const char *path, char names[BIND_ACTIONS][BIND_KEYS][32]) {
    char line[256], action[32], key[64];
    int a, k, replaced[BIND_ACTIONS] = {0}, lineNo = 0;
    FILE *f;
    memset(names, 0, sizeof(char[BIND_ACTIONS][BIND_KEYS][32]));
    for (a = 0; a < BIND_ACTIONS; a++)
        for (k = 0; k < BIND_KEYS && DEFAULTS[a][k]; k++) snprintf(names[a][k], 32, "%s", DEFAULTS[a][k]);
    if (!path) return 1;
    if (!(f = fopen(path, "r"))) return fprintf(stderr, "--bindings: cannot open %s\n", path), 0;
    while (fgets(line, sizeof line, f)) {
        char *p = line;
        lineNo++;
        while (*p == ' ' || *p == '\t') p++;
        if (!*p || *p == '#' || *p == '\n' || *p == '\r') continue;
        /* KEY may contain spaces ("Left Shift"): it is the rest of the line. */
        if (sscanf(p, "%31s %63[^\r\n#]", action, key) != 2) goto bad;
        for (k = (int)strlen(key); k > 0 && (key[k - 1] == ' ' || key[k - 1] == '\t'); k--) key[k - 1] = 0;
        for (a = 0; a < BIND_ACTIONS && strcmp(action, ACTIONS[a]); a++) {}
        if (a == BIND_ACTIONS || !key[0] || strlen(key) > 31) goto bad;
        if (!replaced[a]) memset(names[a], 0, sizeof names[a]), replaced[a] = 1;
        for (k = 0; k < BIND_KEYS && names[a][k][0]; k++) {}
        if (k == BIND_KEYS) goto bad;
        snprintf(names[a][k], 32, "%s", key);
    }
    fclose(f);
    return 1;
bad:
    fprintf(stderr, "--bindings: %s line %d: expected \"ACTION KEY\" (ACTION up/down/left/right/attack/back, at most %d keys)\n",
            path, lineNo, BIND_KEYS);
    fclose(f);
    return 0;
}

/* title-screen Delete data keeps a backup, as in 0.1.33.
   The original asks (KeyTitleMenu KEY_POUND -> popup 1), then KeyPopup calls
   DeleteData(slot) -> MC_fsRemove("saveN.dat") -> remove("<documents>/saveN.dat"). This host definition of remove()
   copies the save folder to <data>/backups/<UTC time> first (launcher_backup_saves, the launcher's Play backup) when
   the folder is a launcher profile (<data>/saves holding .c2r-profile.lock); the deletion itself is unchanged. If the
   backup fails the file is kept. Matched source is not touched; other paths behave as libc remove(). */
#ifndef _WIN32
#include <errno.h>
#include <sys/stat.h>
#include <unistd.h>
extern const char *getDocumentFolder(void);
int launcher_backup_saves(const char *dataDir, int keep, char *message, size_t size) __attribute__((weak));

static int launcher_slot_file(const char *path, char *data, size_t size) {
    const char *dir = getDocumentFolder(), *name = strrchr(path, '/');
    size_t n = strlen(dir);
    char lock[4200];
    struct stat st;
    if (!name || strncmp(path, dir, n) || path + n != name || strlen(name) != 10 || strncmp(name, "/save", 5) ||
        name[5] < '0' || name[5] > '5' || strcmp(name + 6, ".dat") || n < 6 || strcmp(dir + n - 6, "/saves") ||
        n - 6 >= size)
        return 0;
    snprintf(lock, sizeof lock, "%s/.c2r-profile.lock", dir);
    if (stat(lock, &st)) return 0;
    memcpy(data, dir, n - 6), data[n - 6] = 0;
    return 1;
}

int remove(const char *path) {
    char data[4096], message[512];
    struct stat st;
    if (launcher_backup_saves && launcher_slot_file(path, data, sizeof data)) {
        if (launcher_backup_saves(data, 10, message, sizeof message) < 0) {
            fprintf(stderr, "Delete data: %s; the save is kept.\n", message);
            errno = EIO;
            return -1;
        }
        printf("Delete data: %s\n", message);
    }
    if (lstat(path, &st)) return -1;
    return S_ISDIR(st.st_mode) ? rmdir(path) : unlink(path);
}
#endif
