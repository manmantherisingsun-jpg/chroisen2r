/* one-time verified import of an earlier Chroisen2R's profile (see app.h). Host code.
   0.1.33 copied a Windows AppData or Linux ~/.local/share profile
   into userdata/saves once, verified it and wrote saves/.c2r-migrated ("C2R verified portable migration v1").
   The port uses the same marker and file set, so a folder 0.1.33 already migrated is not offered again, and
   0.1.33 still recognises a folder this launcher migrated. The source is only ever read. */
/* Paths and messages are bounded by their buffers on purpose: a truncated path fails its open, a truncated
   message is still shown. */
#pragma GCC diagnostic ignored "-Wformat-truncation"
#include "app.h"
#include "app-zip.h"
#include "viewport.h" /* app_hud_width */
#include "import.h"
#include "launcher.h"
#include "sha256.h"
#include <dirent.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

static const char MARKER[] = "C2R verified portable migration v1\n";

static int has_slot(const char *dir) {
    char path[4200];
    struct stat st;
    for (int slot = 0; slot < 6; slot++) {
        snprintf(path, sizeof path, "%s/save%d.dat", dir, slot);
        if (!stat(path, &st) && S_ISREG(st.st_mode)) return 1;
    }
    return 0;
}

static int same_dir(const char *a, const char *b) {
#ifdef _WIN32
    char ra[PATH_MAX], rb[PATH_MAX];
    return realpath(a, ra) && realpath(b, rb) && !strcasecmp(ra, rb);
#else
    struct stat sa, sb;
    return !stat(a, &sa) && !stat(b, &sb) && sa.st_dev == sb.st_dev && sa.st_ino == sb.st_ino;
#endif
}

/* The last path separator ('/' or, on Windows, '\\'). */
static char *last_sep(char *path) {
    char *slash = strrchr(path, '/');
#ifdef _WIN32
    char *back = strrchr(path, '\\');
    if (back && (!slash || back > slash)) slash = back;
#endif
    return slash;
}

static void add(const char *dir, const char *own, char dirs[][4096], int max, int *n) {
    if (*n >= max || !has_slot(dir) || same_dir(dir, own)) return;
    for (int i = 0; i < *n; i++)
        if (same_dir(dir, dirs[i])) return;
    snprintf(dirs[(*n)++], 4096, "%s", dir);
}

int app_find_old_profiles(const char *self, const char *dataDir, char dirs[][4096], int max) {
    char own[4200], base[PATH_MAX], parent[PATH_MAX], path[PATH_MAX + 300], *slash;
    const char *env;
    DIR *dir;
    struct dirent *e;
    int n = 0;
    snprintf(own, sizeof own, "%s/saves", dataDir);
    env = getenv("APPIMAGE");
    snprintf(base, sizeof base, "%s", env && *env ? env : self);
    if ((slash = last_sep(base))) *slash = 0;
    snprintf(path, sizeof path, "%s/userdata/saves", base); /* the 0.1.x layout beside this program */
    add(path, own, dirs, max, &n);
    snprintf(parent, sizeof parent, "%s", base);
    if ((slash = last_sep(parent)) && (*slash = 0, (dir = opendir(parent[0] ? parent : "/")))) {
        while ((e = readdir(dir)) && n < max) /* an old game folder next to this one (an unzipped 0.1.32) */
            if (e->d_name[0] != '.') {
                snprintf(path, sizeof path, "%s/%s/userdata/saves", parent, e->d_name);
                add(path, own, dirs, max, &n);
            }
        closedir(dir);
    }
    /* Windows builds before 0.1.33 kept saves in %APPDATA%\\Chroisen2R\\saves.
       Checked wherever APPDATA is set, so the search can be tested on Linux and under Wine. */
    if ((env = getenv("APPDATA")) && *env) snprintf(path, sizeof path, "%s/Chroisen2R/saves", env), add(path, own, dirs, max, &n);
#if !defined(_WIN32) && !defined(__APPLE__)
    if ((env = getenv("XDG_DATA_HOME")) && *env) snprintf(path, sizeof path, "%s/chroisen2r/saves", env), add(path, own, dirs, max, &n);
    else if ((env = getenv("HOME")) && *env)
        snprintf(path, sizeof path, "%s/.local/share/chroisen2r/saves", env), add(path, own, dirs, max, &n);
#endif
    return n;
}

int app_migrated(const char *dataDir) {
    char path[4200], magic[sizeof MARKER] = {0};
    FILE *f;
    size_t n;
    snprintf(path, sizeof path, "%s/saves/.c2r-migrated", dataDir);
    if (!(f = fopen(path, "rb"))) return 0;
    n = fread(magic, 1, sizeof MARKER - 1, f);
    fclose(f);
    return n == sizeof MARKER - 1 && !memcmp(magic, MARKER, n);
}

static int write_marker(const char *dataDir, const char *extra) {
    char path[4200], text[5000];
    int n = snprintf(text, sizeof text, "%sversion=%s\nutc_epoch=%lld\n%s", MARKER, app_version(), (long long)time(NULL), extra);
    snprintf(path, sizeof path, "%s/saves/.c2r-migrated", dataDir);
    return n > 0 && (size_t)n < sizeof text && app_write_file(path, text, (size_t)n);
}

int app_migrate_skip(const char *dataDir, char *msg, size_t size) {
    char saves[4200];
    snprintf(saves, sizeof saves, "%s/saves", dataDir);
    if (import_mkdirs(saves) || !write_marker(dataDir, "skipped=1\n")) return snprintf(msg, size, "Cannot write %s.", saves), 0;
    snprintf(msg, size, "The old saves stay where they are; this offer will not be shown again.");
    return 1;
}

typedef struct {
    unsigned files;
    unsigned long long bytes;
    char error[600];
} Copy;

/* Copies one regular file and verifies the copy's SHA-256 against the source bytes. */
static int copy_verified(const char *from, const char *to, Copy *copy) {
    size_t n, m;
    uint8_t *data = app_read_file(from, 256u * 1024 * 1024, &n), *back;
    char a[65], b[65];
    int ok;
    if (!data) return snprintf(copy->error, sizeof copy->error, "Cannot read %s.", from), 0;
    sha256_hex(data, n, a);
    ok = app_write_file(to, data, n);
    free(data);
    if (!ok) return snprintf(copy->error, sizeof copy->error, "Cannot write %s.", to), 0;
    if (!(back = app_read_file(to, 256u * 1024 * 1024, &m))) return snprintf(copy->error, sizeof copy->error, "Cannot re-read %s.", to), 0;
    sha256_hex(back, m, b);
    free(back);
    if (m != n || strcmp(a, b)) return snprintf(copy->error, sizeof copy->error, "Verification failed for %s.", to), 0;
    copy->files++, copy->bytes += n;
    return 1;
}

/* mods/ and moddata/: every regular file below, folders recreated, links and special files skipped. */
static int copy_tree(const char *from, const char *to, int depth, Copy *copy) {
    DIR *dir;
    struct dirent *e;
    int ok = 1;
    if (depth > 8) return 1;
    if (!(dir = opendir(from))) return 1; /* absent: nothing to copy */
    if (import_mkdirs(to)) return closedir(dir), snprintf(copy->error, sizeof copy->error, "Cannot create %s.", to), 0;
    while (ok && (e = readdir(dir))) {
        char src[4400], dst[4400];
        struct stat st;
        if (!strcmp(e->d_name, ".") || !strcmp(e->d_name, "..")) continue;
        snprintf(src, sizeof src, "%s/%s", from, e->d_name);
        snprintf(dst, sizeof dst, "%s/%s", to, e->d_name);
        if (lstat(src, &st)) continue;
        if (S_ISDIR(st.st_mode)) ok = copy_tree(src, dst, depth + 1, copy);
        else if (S_ISREG(st.st_mode) && !strstr(e->d_name, ".app-tmp")) ok = copy_verified(src, dst, copy);
    }
    closedir(dir);
    return ok;
}


/* ---- 0.1.x settings -> the port's own files ------------------------------------------------------------------
   0.1.x's options.dat holds the original 150-byte OptionsRecord, the same bytes the port's LoadOption
   reads from option.dat, except that 0.1.x laid the HUD out for its window width (options-width.dat, 320..4096).
   The port's copy is written for 800 and re-anchored to the real width at start (app_hud_width). The record also
   carries profile state, not just settings: openSaveSlotMask (0x72), rebirthUnlock (0x6c) and extraBags (0x93).
   keyboard.cfg maps onto the launcher's six keys. */
#include "hud-layout.c" /* TouchUIPosDefaultSet as rebuilt in port/recovered/hud-layout.c (wine_hud_layout) */

enum { OPT_SIZE = 150, HUD_SLOTS = 44, OPT_SPEED = 0x5a, OPT_ZOOM = 0x6b, OPT_USER_CREATED = 0x6e,
       OPT_LAYOUT = 0x70, OPT_USER_ID = 0x73, OPT_USER_ID_SIZE = 32, PORT_WIDTH = 800 };

typedef struct { int width; } LayoutWidth;
static int32_t lw_x(void *c) { return ((LayoutWidth *)c)->width; }
static int32_t lw_y(void *c) { return (void)c, 480; }
static int32_t lw_half(void *c) { return ((LayoutWidth *)c)->width / 2; }
/* The default HUD at a width, as 0.1.x built it (one 2-pixel scale step). */
static int hud_default(uint8_t *out, uint8_t fill, int width, int arrangement, int large) {
    LayoutWidth size = {width};
    uint8_t *p = out;
    static const int32_t scale = 2;
    const int32_t *scalePointer = &scale;
    WineHudLayoutOwner owner = {.options = &p, .options_size = OPT_SIZE, .scale = &scalePointer, .context = &size,
                                .screen_x = lw_x, .screen_y = lw_y, .half_x = lw_half};
    memset(out, fill, OPT_SIZE);
    return wine_hud_layout(&owner, arrangement, large);
}
static unsigned hud_slot(const uint8_t *p, unsigned i) { return p[2 * i] | (unsigned)p[2 * i + 1] << 8; }

/* The width the 0.1.x HUD was saved at: the sidecar, else a layout that still equals the default at slot 18 + 34,
   else the 800 the original used. */
static int options_width(const char *from, const uint8_t *o) {
    char path[4400], text[16] = {0};
    FILE *f;
    long w = 0;
    snprintf(path, sizeof path, "%s/options-width.dat", from);
    if ((f = fopen(path, "rb"))) {
        if (fread(text, 1, sizeof text - 1, f)) w = strtol(text, NULL, 10);
        fclose(f);
        if (w >= 320 && w <= 4096) return (int)w;
    }
    w = (long)hud_slot(o, 18) + 34;
    if (w >= 320 && w <= 4096 && o[OPT_LAYOUT] <= 1 && o[WINE_HUD_ENLARGED] <= 1) {
        uint8_t zero[OPT_SIZE], ones[OPT_SIZE];
        int ok = hud_default(zero, 0, (int)w, o[OPT_LAYOUT], o[WINE_HUD_ENLARGED]) &&
                 hud_default(ones, 0xff, (int)w, o[OPT_LAYOUT], o[WINE_HUD_ENLARGED]);
        for (unsigned i = 0; ok && i < HUD_SLOTS * 2; i++)
            if (zero[i] == ones[i] && zero[i] != o[i]) ok = 0;
        if (ok) return (int)w;
    }
    return PORT_WIDTH;
}

/* Right-anchored controls move by what the default layout moves between the two widths;
   0 when the arrangement is not one the layout knows. */
static int hud_retarget(uint8_t *o, int from, int to) {
    uint8_t a[OPT_SIZE], b[OPT_SIZE];
    if (from == to || o[OPT_LAYOUT] > 1 || o[WINE_HUD_ENLARGED] > 1 || !hud_default(a, 0, from, o[OPT_LAYOUT], o[WINE_HUD_ENLARGED]) ||
        !hud_default(b, 0, to, o[OPT_LAYOUT], o[WINE_HUD_ENLARGED]))
        return 0;
    for (unsigned i = 0; i < HUD_SLOTS; i++) {
        unsigned v = (hud_slot(o, i) + hud_slot(b, i) - hud_slot(a, i)) & 0xffff;
        o[2 * i] = (uint8_t)v, o[2 * i + 1] = (uint8_t)(v >> 8);
    }
    return 1;
}

/* The width the port's option.dat is laid out for, in its own option-width.dat (decimal + newline).
   It can't share 0.1.x's options-width.dat: that one describes options.dat, and
   after an in-place upgrade the two files hold different layouts (0.1.32 at the phone width, the port at 800). */
static int write_hud_width(const char *saves, int width) {
    char path[4400], text[16];
    int n = snprintf(text, sizeof text, "%d\n", width);
    snprintf(path, sizeof path, "%s/option-width.dat", saves);
    return app_write_file(path, text, (size_t)n);
}

/* What option.dat is laid out for (option-width.dat; missing: 800, what every earlier port build wrote), or 0. */
int app_option_width(const char *saves) {
    char path[4400], text[16] = {0};
    FILE *f;
    long w = 0;
    snprintf(path, sizeof path, "%s/option-width.dat", saves);
    if ((f = fopen(path, "rb"))) {
        w = fread(text, 1, sizeof text - 1, f) ? strtol(text, NULL, 10) : 0;
        fclose(f);
    }
    return w >= 320 && w <= 4096 ? (int)w : 0;
}

/* this run's canvas is WIDTH wide; option.dat was laid out for option-width.dat. The game
   reads option.dat once in startClet, so this runs before. */
int app_hud_width(const char *saves, int width) {
    char path[4400];
    uint8_t *data;
    size_t n = 0;
    int from = app_option_width(saves);
    if (from == width) return from;
    if (!from) {
        if (width == PORT_WIDTH) return PORT_WIDTH; /* the 800 layout as every replay and older build wrote it */
        from = PORT_WIDTH;
    }
    snprintf(path, sizeof path, "%s/option.dat", saves);
    if ((data = app_read_file(path, 4096, &n)) && n == OPT_SIZE) {
        int laidOut = 0;
        for (unsigned i = 0; i < HUD_SLOTS * 2; i++) laidOut |= data[i];
        /* an all-zero HUD has no layout yet; the game lays out its own default */
        if (laidOut && hud_retarget(data, from, width) && !app_write_file(path, data, OPT_SIZE)) {
            free(data);
            fprintf(stderr, "HUD: cannot rewrite %s for width %d\n", path, width);
            return from;
        }
        fprintf(stderr, "HUD: option.dat %d -> %d px\n", from, width);
    }
    free(data);
    if (!write_hud_width(saves, width)) fprintf(stderr, "HUD: cannot write %s/option-width.dat\n", saves);
    return from;
}

int app_map_options(const char *from, const char *saves, char *note, size_t size) {
    char path[4400];
    uint8_t o[OPT_SIZE + 1], mine[OPT_SIZE + 1];
    size_t n = 0, m = 0;
    uint8_t *data, *own;
    int width, kept = 0;
    snprintf(path, sizeof path, "%s/options.dat", from);
    if (!(data = app_read_file(path, 4096, &n))) return snprintf(note, size, "no 0.1.x options.dat"), 1;
    if (n != OPT_SIZE) return free(data), snprintf(note, size, "options.dat is %zu bytes, not 150: not mapped", n), 0;
    memcpy(o, data, OPT_SIZE), free(data);
    width = options_width(from, o);
    hud_retarget(o, width, PORT_WIDTH);
    if (o[OPT_SPEED] > 6) o[OPT_SPEED] = 6;  /* the game speed option stops at 6 */
    if (o[OPT_ZOOM] > 2) o[OPT_ZOOM] = 1;    /* the original has three camera scopes */
    snprintf(path, sizeof path, "%s/option.dat", saves);
    if ((own = app_read_file(path, 4096, &m)) && m == OPT_SIZE) { /* keep the port's own login identity */
        memcpy(mine, own, OPT_SIZE);
        o[OPT_USER_CREATED] = mine[OPT_USER_CREATED];
        memcpy(o + OPT_USER_ID, mine + OPT_USER_ID, OPT_USER_ID_SIZE);
        kept = 1;
    }
    free(own);
    if (!app_write_file(path, o, OPT_SIZE)) return snprintf(note, size, "cannot write %s", path), 0;
    /* option.dat is at 800 now; the start-time re-anchor (app_hud_width) moves it to this screen's width */
    if (!write_hud_width(saves, PORT_WIDTH)) return snprintf(note, size, "cannot write option-width.dat"), 0;
    snprintf(note, size, "options.dat -> option.dat (HUD %d -> %d px%s)", width, PORT_WIDTH, kept ? ", port login id kept" : "");
    return 1;
}

/* keyboard.cfg ("action = SDL key name") -> launcher.json: up/down/left/right as they are, attack = attack, confirm
   and confirm-alt (the port's one attack/confirm action), back = back and back-alt. Other rows (skills, journal,
   map...) belong to the keyboard_shortcuts mod and stay in saves/keyboard.cfg. */
int app_map_keyboard(const char *from, const char *dataDir, char *note, size_t size) {
    static const struct { const char *row; int action; } rows[] = {
        {"up", BIND_UP}, {"down", BIND_DOWN}, {"left", BIND_LEFT}, {"right", BIND_RIGHT}, {"attack", BIND_ATTACK},
        {"confirm", BIND_ATTACK}, {"confirm-alt", BIND_ATTACK}, {"back", BIND_BACK}, {"back-alt", BIND_BACK}};
    char path[4400], line[256], keys[BIND_ACTIONS][BIND_KEYS][32];
    LauncherSettings s;
    FILE *f;
    int mapped = 0, seen[BIND_ACTIONS] = {0};
    snprintf(path, sizeof path, "%s/keyboard.cfg", from);
    if (!(f = fopen(path, "r"))) return snprintf(note, size, "no keyboard.cfg"), 1;
    memset(keys, 0, sizeof keys);
    while (fgets(line, sizeof line, f)) {
        char *eq = strchr(line, '='), *name = line, *key, *end;
        size_t r;
        if (line[0] == '#' || !eq) continue;
        *eq = 0, key = eq + 1;
        while (*name == ' ') name++;
        for (end = eq; end > name && end[-1] == ' '; end--) end[-1] = 0;
        while (*key == ' ') key++;
        key[strcspn(key, "\r\n")] = 0;
        for (end = key + strlen(key); end > key && end[-1] == ' '; end--) end[-1] = 0;
        for (r = 0; r < sizeof rows / sizeof *rows; r++) {
            int a = rows[r].action, k;
            if (strcmp(name, rows[r].row) || !*key || strlen(key) > 31) continue;
            for (k = 0; k < BIND_KEYS && keys[a][k][0] && strcmp(keys[a][k], key); k++) {}
            if (k < BIND_KEYS && !keys[a][k][0]) snprintf(keys[a][k], 32, "%s", key), seen[a] = 1, mapped++;
        }
    }
    fclose(f);
    if (!mapped) return snprintf(note, size, "keyboard.cfg had no movement/attack/back rows"), 1;
    launcher_load(dataDir, &s);
    for (int a = 0; a < BIND_ACTIONS; a++)
        if (seen[a]) memcpy(s.keys[a], keys[a], sizeof keys[a]);
    if (!launcher_save(dataDir, &s)) return snprintf(note, size, "cannot write launcher.json"), 0;
    snprintf(note, size, "keyboard.cfg -> launcher.json (%d keys)", mapped);
    return 1;
}

int app_migrate(const char *dataDir, const char *from, char *msg, size_t size) {
    char saves[4200], note[600] = "cannot create saves folder", src[4400], dst[4400], extra[4300];
    Copy copy;
    DIR *dir;
    struct dirent *e;
    int ok = 1;
    memset(&copy, 0, sizeof copy);
    if (!has_slot(from)) return snprintf(msg, size, "No saves (save0-5.dat) in %s.", from), 0;
    snprintf(saves, sizeof saves, "%s/saves", dataDir);
    if (same_dir(from, saves)) return snprintf(msg, size, "That is this launcher's own saves folder."), 0;
    if (import_mkdirs(saves) || launcher_backup_saves(dataDir, 10, note, sizeof note) < 0)
        return snprintf(msg, size, "Nothing was copied: the backup of the current saves failed (%s).", note), 0;
    if (!(dir = opendir(from))) return snprintf(msg, size, "Cannot open %s.", from), 0;
    while (ok && (e = readdir(dir))) {
        struct stat st;
        if (!app_profile_file(e->d_name)) continue;
        snprintf(src, sizeof src, "%s/%s", from, e->d_name);
        snprintf(dst, sizeof dst, "%s/%s", saves, e->d_name);
        if (!lstat(src, &st) && S_ISREG(st.st_mode)) ok = copy_verified(src, dst, &copy);
    }
    closedir(dir);
    snprintf(src, sizeof src, "%s/mods", from), snprintf(dst, sizeof dst, "%s/mods", saves);
    if (ok) ok = copy_tree(src, dst, 0, &copy);
    snprintf(src, sizeof src, "%s/moddata", from), snprintf(dst, sizeof dst, "%s/moddata", saves);
    if (ok) ok = copy_tree(src, dst, 0, &copy);
    if (!ok) return snprintf(msg, size, "Import stopped: %s Your old saves are unchanged; the previous saves here are backed up.", copy.error), 0;
    {
        char opts[300] = "", keysNote[200] = "";
        if (!app_map_options(from, saves, opts, sizeof opts) || !app_map_keyboard(from, dataDir, keysNote, sizeof keysNote))
            return snprintf(msg, size, "Saves copied. Could not finish importing settings. %s %s", opts, keysNote), 0;
        snprintf(extra, sizeof extra, "files=%u\nbytes=%llu\nsource=%s\nsettings=%s; %s\n", copy.files, copy.bytes, from, opts, keysNote);
        if (!write_marker(dataDir, extra)) return snprintf(msg, size, "Copied, but the marker could not be written."), 0;
        snprintf(msg, size, "Imported %u file(s) (saves, settings, mods.dat and mod files) from %s; each copy verified by SHA-256. "
                 "The originals are kept. Settings: %s; %s. %s", copy.files, from, opts, keysNote, note);
    }
    return 1;
}
