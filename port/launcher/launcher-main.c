/* the launcher's entry point, headless import/verify, the data folder, launcher.json and the Play arguments
   (see launcher.h). No SDL here, so the headless commands work in every build. */
/* Paths and messages are bounded (the data folder is at most 3000 bytes); truncating snprintf is intended. */
#pragma GCC diagnostic ignored "-Wformat-truncation"
#include "launcher.h"
#include "import.h"
#ifdef C2R_APP_SHELL
#include "../app/app.h"
#endif
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <sys/file.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

const char *const launcherActions[BIND_ACTIONS] = {"up", "down", "left", "right", "attack", "back"};
const char *const launcherScaleModes[3] = {"letterbox", "integer", "stretch"};

int launcher_wanted(int argc, char **argv) {
    if (argc == 1) return 1;
    return !strcmp(argv[1], "--launcher") || !strcmp(argv[1], "--import") || !strcmp(argv[1], "--verify") ||
           !strcmp(argv[1], "--import-saves") ||
           !strcmp(argv[1], "--identify") || !strcmp(argv[1], "--data");
}

const char *launcher_self(const char *argv0) {
    static char path[PATH_MAX];
    ssize_t n = readlink("/proc/self/exe", path, sizeof path - 1);
    if (n > 0) path[n] = 0;
    else if (!realpath(argv0, path)) snprintf(path, sizeof path, "%s", argv0);
    return path;
}

const char *launcher_default_data(const char *self) {
    static char dir[PATH_MAX];
    const char *env = getenv("C2R_USERDATA"), *base = self;
    char *slash;
#ifdef __APPLE__
    if (!env && getenv("HOME")) {
        snprintf(dir, sizeof dir, "%s/Library/Application Support/Chroisen2R", getenv("HOME"));
        return dir;
    }
#endif
    if (env && *env) return snprintf(dir, sizeof dir, "%s", env), dir;
    if (getenv("APPIMAGE") && *getenv("APPIMAGE")) base = getenv("APPIMAGE");
    snprintf(dir, sizeof dir, "%s", base);
    if ((slash = strrchr(dir, '/'))) *slash = 0;
    else snprintf(dir, sizeof dir, ".");
    if (strlen(dir) + 10 < sizeof dir) strcat(dir, "/userdata");
    return dir;
}

/* ---- launcher.json ------------------------------------------------------------------------------ */
void launcher_defaults(LauncherSettings *s) {
    memset(s, 0, sizeof *s);
    s->scale = 2;
    s->scaleMode = SCALE_LETTERBOX;
    s->music = s->effects = 100;
    host_bindings(NULL, s->keys);
}

static int json_int(const char *text, const char *key, int lo, int hi, int *out) {
    char pattern[64];
    const char *p;
    int v;
    snprintf(pattern, sizeof pattern, "\"%s\": ", key);
    if (!(p = strstr(text, pattern)) || sscanf(p + strlen(pattern), "%d", &v) != 1 || v < lo || v > hi) return 0;
    return *out = v, 1;
}
static int json_bool(const char *text, const char *key, int *out) {
    char pattern[64];
    const char *p;
    snprintf(pattern, sizeof pattern, "\"%s\": ", key);
    if (!(p = strstr(text, pattern))) return 0;
    p += strlen(pattern);
    if (!strncmp(p, "true", 4)) return *out = 1, 1;
    if (!strncmp(p, "false", 5)) return *out = 0, 1;
    return 0;
}
static int json_string(const char *text, const char *key, char *out, size_t size) {
    char pattern[64], fmt[32];
    const char *p;
    snprintf(pattern, sizeof pattern, "\"%s\": \"", key);
    snprintf(fmt, sizeof fmt, "%%%zu[^\"]", size - 1);
    return (p = strstr(text, pattern)) && sscanf(p + strlen(pattern), fmt, out) == 1;
}

int launcher_load(const char *dataDir, LauncherSettings *s) {
    char path[4096], text[8192], word[32];
    size_t n;
    int a, i;
    FILE *f;
    launcher_defaults(s);
    snprintf(path, sizeof path, "%s/launcher.json", dataDir);
    if (!(f = fopen(path, "r"))) return 0;
    n = fread(text, 1, sizeof text - 1, f);
    fclose(f);
    text[n] = 0;
    if (!strstr(text, "\"schema\": 1")) return 0;
    json_int(text, "scale", 1, 4, &s->scale);
    json_bool(text, "fullscreen", &s->fullscreen);
    if (json_string(text, "scaleMode", word, sizeof word))
        for (i = 0; i < 3; i++)
            if (!strcmp(word, launcherScaleModes[i])) s->scaleMode = i;
    if (json_string(text, "filter", word, sizeof word)) s->linear = !strcmp(word, "linear");
    json_int(text, "music", 0, 100, &s->music);
    json_int(text, "effects", 0, 100, &s->effects);
    json_bool(text, "mute", &s->mute);
    for (a = 0; a < BIND_ACTIONS; a++) {
        char pattern[40];
        const char *p, *end;
        int k = 0;
        snprintf(pattern, sizeof pattern, "\"%s\": [", launcherActions[a]);
        if (!(p = strstr(text, pattern)) || !(end = strchr(p, ']'))) continue;
        memset(s->keys[a], 0, sizeof s->keys[a]);
        for (p += strlen(pattern); k < BIND_KEYS && (p = strchr(p, '"')) && p < end; k++) {
            const char *close = strchr(p + 1, '"');
            if (!close || close > end || close - p - 1 >= 32) break;
            memcpy(s->keys[a][k], p + 1, (size_t)(close - p - 1));
            p = close + 1;
        }
    }
    return 1;
}

int launcher_save(const char *dataDir, const LauncherSettings *s) {
    char path[4096], tmp[4200];
    int a, k;
    FILE *f;
    if (import_mkdirs(dataDir)) return 0;
    snprintf(path, sizeof path, "%s/launcher.json", dataDir);
    snprintf(tmp, sizeof tmp, "%s.tmp", path);
    if (!(f = fopen(tmp, "w"))) return 0;
    fprintf(f,
            "{\n  \"schema\": 1,\n  \"window\": {\n    \"scale\": %d,\n    \"fullscreen\": %s,\n    \"scaleMode\": \"%s\",\n"
            "    \"filter\": \"%s\"\n  },\n  \"audio\": {\n    \"music\": %d,\n    \"effects\": %d,\n    \"mute\": %s\n  },\n"
            "  \"keys\": {\n",
            s->scale, s->fullscreen ? "true" : "false", launcherScaleModes[s->scaleMode], s->linear ? "linear" : "nearest",
            s->music, s->effects, s->mute ? "true" : "false");
    for (a = 0; a < BIND_ACTIONS; a++) {
        fprintf(f, "    \"%s\": [", launcherActions[a]);
        for (k = 0; k < BIND_KEYS && s->keys[a][k][0]; k++) fprintf(f, "%s\"%s\"", k ? ", " : "", s->keys[a][k]);
        fprintf(f, "]%s\n", a + 1 < BIND_ACTIONS ? "," : "");
    }
    fprintf(f, "  }\n}\n");
    if (fclose(f) || rename(tmp, path)) return 0;
    return 1;
}

/* ---- Play ---------------------------------------------------------------------------------------- */
char **launcher_play_args(const char *self, const char *dataDir, const char *gameDir, const LauncherSettings *s) {
    static char strings[8192], *argv[64];
    static char extra[2048];
    char path[4096], *at = strings;
    int argc = 0, a, k;
    const char *env = getenv("C2R_LAUNCHER_PLAY_ARGS");
    FILE *f;
#define ARG(...)                                                                                                       \
    do {                                                                                                               \
        int n_ = snprintf(at, sizeof strings - (size_t)(at - strings), __VA_ARGS__);                                   \
        if (n_ < 0 || (size_t)n_ >= sizeof strings - (size_t)(at - strings) || argc >= 62) return NULL;                \
        argv[argc++] = at, at += n_ + 1;                                                                               \
    } while (0)
    ARG("%s", self);
    ARG("--apk");
    ARG("%s", gameDir);
    ARG("--saves");
    ARG("%s/saves", dataDir);
#ifdef C2R_APP_SHELL
    const char *mods = app_mods_dir(self);
    if (mods) {
        ARG("--mods-dir");
        ARG("%s", mods);
    }
#endif
    ARG("--out");
    ARG("%s/logs", dataDir);
    ARG("--width");
    ARG("auto");
    ARG("--window");
    ARG("%dx%d", 800 * s->scale, 480 * s->scale);
    if (s->fullscreen) ARG("--fullscreen");
    ARG("--scale-mode");
    ARG("%s,%s", launcherScaleModes[s->scaleMode], s->linear ? "linear" : "nearest");
    ARG("--volume");
    ARG("%d,%d", s->mute ? 0 : s->music, s->mute ? 0 : s->effects);
    snprintf(path, sizeof path, "%s/cache", dataDir);
    import_mkdirs(path);
    snprintf(path, sizeof path, "%s/cache/bindings.txt", dataDir);
    if ((f = fopen(path, "w"))) {
        fprintf(f, "# written by the launcher from launcher.json\n");
        for (a = 0; a < BIND_ACTIONS; a++)
            for (k = 0; k < BIND_KEYS && s->keys[a][k][0]; k++) fprintf(f, "%s %s\n", launcherActions[a], s->keys[a][k]);
        if (!fclose(f)) {
            ARG("--bindings");
            ARG("%s", path);
        }
    }
    if (env && *env) {
        char *word;
        snprintf(extra, sizeof extra, "%s", env);
        for (word = strtok(extra, " "); word && argc < 62; word = strtok(NULL, " ")) argv[argc++] = word;
    }
#undef ARG
    argv[argc] = NULL;
    return argv;
}

/* ---- save backups and the profile lock ------------------------------------------------------------- */
static int copy_file(const char *from, const char *to) {
    char buf[65536];
    size_t n;
    int ok = 1;
    FILE *in = fopen(from, "rb"), *out = in ? fopen(to, "wbx") : NULL;
    if (!in || !out) ok = 0;
    while (ok && (n = fread(buf, 1, sizeof buf, in)) > 0) ok = fwrite(buf, 1, n, out) == n;
    if (in && ferror(in)) ok = 0;
    if (in) fclose(in);
    if (out && fclose(out)) ok = 0;
    return ok;
}

static int by_name_desc(const void *a, const void *b) { return strcmp(*(char *const *)b, *(char *const *)a); }

static void remove_backup(const char *dir) {
    DIR *d = opendir(dir);
    struct dirent *e;
    char path[4200];
    while (d && (e = readdir(d)))
        if (e->d_name[0] != '.' || !strcmp(e->d_name, ".pending-reward-journal"))
            snprintf(path, sizeof path, "%s/%s", dir, e->d_name), unlink(path);
    if (d) closedir(d);
    rmdir(dir);
}

int launcher_backup_saves(const char *dataDir, int keep, char *message, size_t size) {
    char saves[4096], backups[4096], target[4200], from[4400], to[4400], stamp[40];
    char *names[512];
    DIR *dir;
    struct dirent *e;
    struct stat st;
    time_t now = time(NULL);
    struct tm tm;
    int copied = 0, n = 0, i;
    snprintf(saves, sizeof saves, "%s/saves", dataDir);
    snprintf(backups, sizeof backups, "%s/backups", dataDir);
    if (!(dir = opendir(saves))) {
        if (errno == ENOENT) return snprintf(message, size, "No saves to back up yet."), 0;
        return snprintf(message, size, "Cannot read %s.", saves), -1;
    }
    gmtime_r(&now, &tm);
    strftime(stamp, sizeof stamp, "%Y-%m-%dT%H-%M-%SZ", &tm);
    while ((e = readdir(dir))) {
        if (e->d_name[0] == '.' && strcmp(e->d_name, ".pending-reward-journal")) continue;
        snprintf(from, sizeof from, "%s/%s", saves, e->d_name);
        if (lstat(from, &st)) return closedir(dir), snprintf(message, size, "Cannot inspect %s.", from), -1;
        if (!S_ISREG(st.st_mode)) continue; /* mods/, moddata/ are not saves */
        if (!copied) {
            /* Startup, delete and import can all occur in the same second. Never merge snapshots. */
            size_t len = strlen(stamp);
            if (import_mkdirs(backups)) return closedir(dir), snprintf(message, size, "Cannot create %s.", backups), -1;
            for (int suffix = 0; ; suffix++) {
                if (suffix) snprintf(stamp + len, sizeof stamp - len, "-%03d", suffix);
                snprintf(target, sizeof target, "%s/%s", backups, stamp);
                if (!mkdir(target, 0755)) break;
                if (errno != EEXIST || suffix >= 999)
                    return closedir(dir), snprintf(message, size, "Cannot create %s.", target), -1;
            }
        }
        snprintf(to, sizeof to, "%s/%s", target, e->d_name);
        if (!copy_file(from, to)) {
            closedir(dir);
            remove_backup(target);
            return snprintf(message, size, "Cannot back up %s.", from), -1;
        }
        copied++;
    }
    closedir(dir);
    if (!copied) return snprintf(message, size, "No saves to back up yet."), 0;
    if ((dir = opendir(backups))) {
        while ((e = readdir(dir)) && n < 512)
            if (e->d_name[0] != '.') names[n++] = strdup(e->d_name);
        closedir(dir);
        qsort(names, (size_t)n, sizeof *names, by_name_desc);
        for (i = 0; i < n; i++) {
            if (i >= keep) snprintf(to, sizeof to, "%s/%s", backups, names[i]), remove_backup(to);
            free(names[i]);
        }
    }
    snprintf(message, size, "Backed up %d save file(s) to backups/%s (newest %d kept).", copied, stamp, keep);
    return copied;
}

int launcher_list_backups(const char *dataDir, char names[][40], int max) {
    char path[4096];
    char *all[512];
    DIR *dir;
    struct dirent *e;
    int n = 0, i;
    snprintf(path, sizeof path, "%s/backups", dataDir);
    if (!(dir = opendir(path))) return 0;
    while ((e = readdir(dir)) && n < 512)
        if (e->d_name[0] != '.' && strlen(e->d_name) < 40) all[n++] = strdup(e->d_name);
    closedir(dir);
    qsort(all, (size_t)n, sizeof *all, by_name_desc);
    for (i = 0; i < n; i++) {
        if (i < max) snprintf(names[i], 40, "%s", all[i]);
        free(all[i]);
    }
    return n < max ? n : max;
}

int launcher_restore_backup(const char *dataDir, const char *name, int keep, char *message, size_t size) {
    char from[4096], to[4096], src[4400], dst[4400], tmp[4500], note[512];
    DIR *dir;
    struct dirent *e;
    struct stat st;
    int restored = 0;
    if (!name[0] || strchr(name, '/') || !strcmp(name, "..")) return snprintf(message, size, "Bad backup name."), 0;
    snprintf(from, sizeof from, "%s/backups/%s", dataDir, name);
    snprintf(to, sizeof to, "%s/saves", dataDir);
    if (stat(from, &st) || !S_ISDIR(st.st_mode)) return snprintf(message, size, "No backup %s.", name), 0;
    /* Keep the selected backup safe from the pruning the next backup does: copy its list first. */
    if (launcher_backup_saves(dataDir, keep + 1, note, sizeof note) < 0) return snprintf(message, size, "%s", note), 0;
    if (stat(from, &st)) return snprintf(message, size, "Backup %s was pruned.", name), 0;
    if (import_mkdirs(to) || !(dir = opendir(from))) return snprintf(message, size, "Cannot open %s.", from), 0;
    while ((e = readdir(dir))) {
        if (e->d_name[0] == '.' && strcmp(e->d_name, ".pending-reward-journal")) continue;
        snprintf(src, sizeof src, "%s/%s", from, e->d_name);
        snprintf(dst, sizeof dst, "%s/%s", to, e->d_name);
        snprintf(tmp, sizeof tmp, "%s.restore-tmp", dst);
        unlink(tmp);
        if (lstat(src, &st) || !S_ISREG(st.st_mode)) continue;
        if (!copy_file(src, tmp) || rename(tmp, dst)) {
            unlink(tmp);
            closedir(dir);
            return snprintf(message, size, "Cannot restore %s.", e->d_name), 0;
        }
        restored++;
    }
    closedir(dir);
    snprintf(message, size, "Restored %d save file(s) from backups/%s. %s", restored, name, note);
    return 1;
}

int launcher_lock_profile(const char *dataDir, char *message, size_t size) {
    char path[4096];
    int fd;
    snprintf(path, sizeof path, "%s/saves", dataDir);
    if (import_mkdirs(path)) return snprintf(message, size, "Cannot create %s.", path), -1;
    snprintf(path, sizeof path, "%s/saves/.c2r-profile.lock", dataDir);
    if ((fd = open(path, O_RDWR | O_CREAT | O_CLOEXEC, 0644)) < 0)
        return snprintf(message, size, "Cannot open %s.", path), -1;
    if (flock(fd, LOCK_EX | LOCK_NB)) {
        close(fd);
        return snprintf(message, size, "Another Chroisen2R launcher is using this data folder (%s).", dataDir), -1;
    }
    message[0] = 0;
    return fd;
}

/* ---- old saves ---------------------------------------------------------------------------------------- */

/* Finding and importing earlier Chroisen2R saves. With the app shell
   (port/app, C2R_APP_SHELL) both go through its verified one-time import: profile files plus mods/ and moddata/,
   SHA-256 checked, Windows %APPDATA%\\Chroisen2R\\saves included, 0.1.x options.dat mapped to option.dat, and
   nothing offered again once saves/.c2r-migrated exists. Without it, the plain copy below. */
#ifdef C2R_APP_SHELL
int launcher_find_old_saves(const char *self, const char *dataDir, char dirs[][4096], int max) {
    return app_migrated(dataDir) ? 0 : app_find_old_profiles(self, dataDir, dirs, max);
}

int launcher_import_old_saves(const char *dataDir, const char *from, int keep, char *message, size_t size) {
    (void)keep; /* app_migrate backs up through launcher_backup_saves with the same 10 */
    return app_migrate(dataDir, from, message, size);
}
#else
static int has_old_slot(const char *dir) {
    char path[4200];
    struct stat st;
    int slot;
    for (slot = 0; slot < 6; slot++) {
        snprintf(path, sizeof path, "%s/save%d.dat", dir, slot);
        if (!stat(path, &st) && S_ISREG(st.st_mode)) return 1;
    }
    return 0;
}

static int same_dir(const char *a, const char *b) {
#ifdef _WIN32 /* no inode numbers: compare the full paths */
    char ra[PATH_MAX], rb[PATH_MAX];
    return realpath(a, ra) && realpath(b, rb) && !strcasecmp(ra, rb);
#else
    struct stat sa, sb;
    return !stat(a, &sa) && !stat(b, &sb) && sa.st_dev == sb.st_dev && sa.st_ino == sb.st_ino;
#endif
}

static void add_old(const char *dir, const char *own, char dirs[][4096], int max, int *n) {
    int i;
    if (*n >= max || !has_old_slot(dir) || same_dir(dir, own)) return;
    for (i = 0; i < *n; i++)
        if (same_dir(dir, dirs[i])) return;
    snprintf(dirs[(*n)++], 4096, "%s", dir);
}

int launcher_find_old_saves(const char *self, const char *dataDir, char dirs[][4096], int max) {
    char base[PATH_MAX], parent[PATH_MAX], own[4200], path[PATH_MAX + 300], *slash;
    const char *xdg = getenv("XDG_DATA_HOME"), *home = getenv("HOME");
    DIR *dir;
    struct dirent *e;
    int n = 0;
    snprintf(own, sizeof own, "%s/saves", dataDir);
    snprintf(base, sizeof base, "%s", getenv("APPIMAGE") && *getenv("APPIMAGE") ? getenv("APPIMAGE") : self);
    if ((slash = strrchr(base, '/'))) *slash = 0;
    snprintf(path, sizeof path, "%s/userdata/saves", base); /* the same folder as an old AppImage or exe */
    add_old(path, own, dirs, max, &n);
    snprintf(parent, sizeof parent, "%s", base);
    if ((slash = strrchr(parent, '/')) && (*slash = 0, (dir = opendir(parent[0] ? parent : "/")))) {
        while ((e = readdir(dir)) && n < max) /* an old game folder next to this one */
            if (e->d_name[0] != '.') {
                snprintf(path, sizeof path, "%s/%s/userdata/saves", parent, e->d_name);
                add_old(path, own, dirs, max, &n);
            }
        closedir(dir);
    }
#if !defined(_WIN32) && !defined(__APPLE__)
    if (xdg && *xdg) snprintf(path, sizeof path, "%s/chroisen2r/saves", xdg), add_old(path, own, dirs, max, &n);
    else if (home && *home) snprintf(path, sizeof path, "%s/.local/share/chroisen2r/saves", home), add_old(path, own, dirs, max, &n);
#else
    (void)xdg, (void)home;
#endif
    return n;
}

int launcher_import_old_saves(const char *dataDir, const char *from, int keep, char *message, size_t size) {
    char to[4096], src[4400], dst[4400], tmp[4500], note[512];
    DIR *dir;
    struct dirent *e;
    struct stat st;
    int copied = 0;
    if (!has_old_slot(from)) return snprintf(message, size, "No saves (save0-5.dat) in %s.", from), 0;
    if (launcher_backup_saves(dataDir, keep, note, sizeof note) < 0) return snprintf(message, size, "%s", note), 0;
    snprintf(to, sizeof to, "%s/saves", dataDir);
    if (import_mkdirs(to) || !(dir = opendir(from))) return snprintf(message, size, "Cannot open %s.", from), 0;
    while ((e = readdir(dir))) {
        size_t len = strlen(e->d_name);
        if (e->d_name[0] == '.' || len < 5 || strcmp(e->d_name + len - 4, ".dat")) continue;
        snprintf(src, sizeof src, "%s/%s", from, e->d_name);
        snprintf(dst, sizeof dst, "%s/%s", to, e->d_name);
        snprintf(tmp, sizeof tmp, "%s.import-tmp", dst);
        unlink(tmp);
        if (lstat(src, &st) || !S_ISREG(st.st_mode)) continue;
        if (!copy_file(src, tmp) || rename(tmp, dst)) {
            unlink(tmp);
            closedir(dir);
            return snprintf(message, size, "Cannot import %s.", e->d_name), 0;
        }
        copied++;
    }
    closedir(dir);
    snprintf(message, size, "Imported %d save file(s) from %s. %s", copied, from, note);
    return 1;
}

#endif

/* ---- headless commands ---------------------------------------------------------------------------- */
static int usage(void) {
    fprintf(stderr, "usage: chroisen2-port [--launcher] [--data DIR] [--launcher-script FILE [--out DIR]]\n"
                    "       chroisen2-port --import APK [--data DIR] [--deep] [--force]\n"
                    "       chroisen2-port --verify [--deep] [--data DIR]\n"
                    "       chroisen2-port --identify APK\n"
                    "       chroisen2-port --import-saves DIR|auto [--data DIR]   (an earlier Chroisen2R's saves)\n"
                    "       chroisen2-port --apk FILE|DIR [game flags...]   (the game; see port/README.md)\n");
    return 2;
}

int launcher_entry(int argc, char **argv) {
    const char *self = launcher_self(argv[0]), *data = NULL, *apk = NULL, *script = NULL, *shots = ".";
    int i, deep = 0, force = 0, mode = 0; /* 0 window, 1 import, 2 verify, 3 identify, 4 import old saves */
    ImportJob job;
    for (i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--launcher")) mode = 0;
        else if (!strcmp(argv[i], "--import") && i + 1 < argc) mode = 1, apk = argv[++i];
        else if (!strcmp(argv[i], "--verify")) mode = 2;
        else if (!strcmp(argv[i], "--identify") && i + 1 < argc) mode = 3, apk = argv[++i];
        else if (!strcmp(argv[i], "--data") && i + 1 < argc) data = argv[++i];
        else if (!strcmp(argv[i], "--launcher-script") && i + 1 < argc) script = argv[++i];
        else if (!strcmp(argv[i], "--out") && i + 1 < argc) shots = argv[++i];
        else if (!strcmp(argv[i], "--deep")) deep = 1;
        else if (!strcmp(argv[i], "--import-saves") && i + 1 < argc) mode = 4, apk = argv[++i];
        else if (!strcmp(argv[i], "--force")) force = 1;
        else return fprintf(stderr, "unknown launcher argument %s\n", argv[i]), usage();
    }
    if (!data) data = launcher_default_data(self);
    if (data[0] != '/') { /* Play passes the folders to a child process: make them absolute */
        static char absolute[PATH_MAX];
        char cwd[PATH_MAX];
        if (getcwd(cwd, sizeof cwd) && strlen(cwd) + strlen(data) + 2 < sizeof absolute)
            snprintf(absolute, sizeof absolute, "%s/%s", cwd, data), data = absolute;
    }
    memset(&job, 0, sizeof job);
    if (mode == 1) {
        int ok = import_apk(apk, data, deep, force, &job);
        printf("%s: %s\n", ok ? job.status : job.verdict[0] && strcmp(job.verdict, "ok") ? job.verdict : job.status,
               job.message);
        return ok ? 0 : 1;
    }
    if (mode == 2) {
        int ok = import_verify(data, deep, &job);
        printf("%s: %s\n", job.status, job.message);
        return ok ? 0 : 1;
    }
    if (mode == 4) { /* --import-saves DIR (DIR "auto": the first old save folder found) */
        char found[4][4096], message[1200];
        int ok;
        if (!strcmp(apk, "auto")) {
            if (!launcher_find_old_saves(self, data, found, 4)) return printf("no old saves found\n"), 1;
            apk = found[0];
        }
        ok = launcher_import_old_saves(data, apk, 10, message, sizeof message);
        printf("%s\n", message);
        return ok ? 0 : 1;
    }
    if (mode == 3) {
        int ok = import_identify(apk, &job);
        printf("%s: %s\nsha256 %s\n", job.verdict, job.message, job.sha256);
        return ok ? 0 : 1;
    }
#if C2R_HOST_SDL == 3
    return launcher_ui(self, data, script, shots);
#else
    (void)script, (void)shots;
    fprintf(stderr, "this build has no SDL3, so no launcher window (data folder: %s)\n", data);
    return usage();
#endif
}
