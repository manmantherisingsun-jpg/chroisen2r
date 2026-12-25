/* save archives, slot delete and crash reports for the port's launcher (see app.h). Host code.
   Archive format, shared with 0.1.x and the Android save manager (SaveArchive.java): manifest.json first,
   {"format":1,"appVersion":"..","timestamp":"..","files":[{"name":..,"size":..,"sha256":".."}]}, then the files. */
/* Paths and messages are bounded by their buffers on purpose: a truncated path fails its open, a truncated
   message is still shown. */
#pragma GCC diagnostic ignored "-Wformat-truncation"
#include "app.h"
#include "app-zip.h"
#include "import.h"
#include "launcher.h"
#include "sha256.h"
#include <errno.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

enum { FILE_LIMIT = 1024 * 1024, TOTAL_LIMIT = 8 * 1024 * 1024, MANIFEST_LIMIT = 64 * 1024, ENTRY_LIMIT = 64 };

static int slot_name(const char *name, const char *prefix, const char *suffix) {
    size_t p = strlen(prefix);
    return !strncmp(name, prefix, p) && name[p] >= '0' && name[p] <= '5' && !strcmp(name + p + 1, suffix);
}

int app_profile_file(const char *name) {
    static const char *const fixed[] = {"options.dat",   "mods.dat",     "camera-zoom.dat",   "big-minimap.dat",
                                        "controller.cfg", "keyboard.cfg", "options-width.dat", ".pending-reward-journal",
                                        "exinven.dat"};
    size_t i;
    for (i = 0; i < sizeof fixed / sizeof *fixed; i++)
        if (!strcmp(name, fixed[i])) return 1;
    return slot_name(name, "save", ".dat") || slot_name(name, "save", ".pending") || slot_name(name, "chro", ".dat") ||
           slot_name(name, "exinven", ".dat");
}

static int msgf(char *msg, size_t size, int result, const char *format, const char *a, const char *b) {
    if (msg && size) snprintf(msg, size, format, a ? a : "", b ? b : "");
    return result;
}

static void utc_stamp(char *out, size_t size, const char *format) {
    time_t now = time(NULL);
    struct tm *t = gmtime(&now);
    if (!t || !strftime(out, size, format, t)) snprintf(out, size, "19800101-000000");
}

/* <data>/exports/<prefix>-<UTC time>[-n].zip, opened exclusively (never overwrites). */
static int open_export(AppZipWriter *zip, const char *dataDir, const char *prefix, char *path, size_t pathSize) {
    char dir[4096], stamp[32];
    int n;
    snprintf(dir, sizeof dir, "%s/exports", dataDir);
    if (import_mkdirs(dir)) return 0;
    utc_stamp(stamp, sizeof stamp, "%Y%m%d-%H%M%S");
    for (n = 1; n < 100; n++) {
        if (n == 1) snprintf(path, pathSize, "%s/%s-%s.zip", dir, prefix, stamp);
        else snprintf(path, pathSize, "%s/%s-%s-%d.zip", dir, prefix, stamp, n);
        if (app_zip_begin(zip, path)) return 1;
    }
    return 0;
}

static void json_quote(char *out, size_t size, const char *s) {
    size_t at = 0;
    if (size < 3) return;
    out[at++] = '"';
    for (; *s && at + 8 < size; s++) {
        unsigned char c = (unsigned char)*s;
        if (c == '"' || c == '\\') out[at++] = '\\', out[at++] = (char)c;
        else if (c < 0x20) at += (size_t)snprintf(out + at, size - at, "\\u%04x", c);
        else out[at++] = (char)c;
    }
    out[at++] = '"', out[at] = 0;
}

typedef struct {
    char name[64];
    uint8_t *data;
    size_t size;
} ProfileFile;

static int by_name(const void *a, const void *b) { return strcmp(((const ProfileFile *)a)->name, ((const ProfileFile *)b)->name); }

/* Reads the profile files of a saves folder (sorted by name). Returns the count or -1. */
static int read_profile(const char *saves, ProfileFile *files, int max, char *msg, size_t size) {
    DIR *dir = opendir(saves);
    struct dirent *e;
    int n = 0, hasWidth = 0;
    size_t total = 0;
    char current[4400];
    snprintf(current, sizeof current, "%s/option.dat", saves);
    int liveOptions = !access(current, F_OK);
    if (!dir) return msgf(msg, size, -1, "No saves folder at %s.", saves, NULL);
    while ((e = readdir(dir))) {
        char path[4400];
        struct stat st;
        /* Only the plural name is portable. Prefer the current game's settings
           over the preserved 0.1.x copy, as Android's ProfileArchive does. */
        const char *name = e->d_name;
        /* the live option.dat goes out as options.dat, so its width goes with it (added below), not 0.1.x's */
        if (liveOptions && (!strcmp(name, "options.dat") || !strcmp(name, "options-width.dat"))) continue;
        if (!strcmp(name, "option.dat")) name = "options.dat";
        if (!app_profile_file(name) || n >= max) continue;
        snprintf(path, sizeof path, "%s/%s", saves, e->d_name);
        if (lstat(path, &st) || !S_ISREG(st.st_mode)) continue;
        snprintf(files[n].name, sizeof files[n].name, "%s", name);
        if (!strcmp(name, "options-width.dat")) hasWidth = 1;
        if (!(files[n].data = app_read_file(path, FILE_LIMIT, &files[n].size)) || (total += files[n].size) > TOTAL_LIMIT - MANIFEST_LIMIT) {
            closedir(dir);
            for (int i = 0; i <= n; i++) free(files[i].data);
            return msgf(msg, size, -1, "Cannot read %s (missing or larger than the archive limit).", files[n].name, NULL);
        }
        n++;
    }
    closedir(dir);
    /* Carry option.dat's own width (missing: 800, what older ports used) so the receiving device re-anchors from
       the right layout. */
    if (liveOptions && !hasWidth && n < max) {
        char text[16];
        int width = app_option_width(saves);
        snprintf(text, sizeof text, "%d\n", width ? width : 800);
        strcpy(files[n].name, "options-width.dat");
        files[n].data = (uint8_t *)strdup(text);
        if (!files[n].data) {
            for (int i = 0; i < n; i++) free(files[i].data);
            return msgf(msg, size, -1, "Cannot allocate the save archive.", NULL, NULL);
        }
        files[n].size = strlen(text);
        n++;
    }
    qsort(files, (size_t)n, sizeof *files, by_name);
    return n;
}

static void free_profile(ProfileFile *files, int n) {
    for (int i = 0; i < n; i++) free(files[i].data);
}

int app_export_saves(const char *dataDir, const char *version, char *path, size_t pathSize, char *msg, size_t size) {
    char saves[4096], stamp[40], manifest[MANIFEST_LIMIT], quoted[300];
    ProfileFile files[ENTRY_LIMIT];
    AppZipWriter *zip;
    size_t used;
    int n, i, ok;
    snprintf(saves, sizeof saves, "%s/saves", dataDir);
    if ((n = read_profile(saves, files, ENTRY_LIMIT - 1, msg, size)) < 0) return 0;
    if (!n) return msgf(msg, size, 0, "There are no saves to export in %s.", saves, NULL);
    utc_stamp(stamp, sizeof stamp, "%Y-%m-%dT%H:%M:%SZ");
    json_quote(quoted, sizeof quoted, version);
    used = (size_t)snprintf(manifest, sizeof manifest, "{\"format\":1,\"appVersion\":%s,\"timestamp\":\"%s\",\"files\":[", quoted, stamp);
    for (i = 0; i < n && used < sizeof manifest; i++) {
        char hex[65];
        sha256_hex(files[i].data, files[i].size, hex);
        used += (size_t)snprintf(manifest + used, sizeof manifest - used, "%s{\"name\":\"%s\",\"size\":%zu,\"sha256\":\"%s\"}",
                                 i ? "," : "", files[i].name, files[i].size, hex);
    }
    if (used < sizeof manifest) used += (size_t)snprintf(manifest + used, sizeof manifest - used, "]}\n");
    if (used >= sizeof manifest) return free_profile(files, n), msgf(msg, size, 0, "The save manifest is too large.", NULL, NULL);
    if (!(zip = malloc(sizeof *zip))) return free_profile(files, n), 0;
    if (!open_export(zip, dataDir, "chroisen2r-saves", path, pathSize)) {
        free(zip), free_profile(files, n);
        return msgf(msg, size, 0, "Cannot create a file in %s/exports.", dataDir, NULL);
    }
    app_zip_add(zip, "manifest.json", manifest, used);
    for (i = 0; i < n; i++) app_zip_add(zip, files[i].name, files[i].data, files[i].size);
    ok = app_zip_end(zip);
    free(zip), free_profile(files, n);
    if (!ok) return unlink(path), msgf(msg, size, 0, "Writing %s failed.", path, NULL);
    if (msg && size) snprintf(msg, size, "Exported %d file(s) to %s.", n, path);
    return 1;
}

/* ---- manifest ------------------------------------------------------------------------------------------- */
typedef struct {
    char name[64], sha256[65];
    size_t size;
} Listed;

static const char *skip_ws(const char *p) {
    while (*p == ' ' || *p == '\n' || *p == '\r' || *p == '\t') p++;
    return p;
}
static const char *take(const char *p, char c) {
    p = skip_ws(p);
    return *p == c ? p + 1 : NULL;
}
static const char *string(const char *p, char *out, size_t size) {
    size_t n = 0;
    if (!(p = take(p, '"'))) return NULL;
    for (; *p && *p != '"'; p++) {
        if ((unsigned char)*p < 0x20) return NULL;
        if (*p == '\\') {
            p++;
            if (*p == 'u') { /* keep the escape as '?': only names, versions and times are read */
                for (int i = 1; i <= 4; i++)
                    if (!p[i]) return NULL;
                p += 4;
                if (n + 1 < size) out[n++] = '?';
                continue;
            }
            if (!*p) return NULL;
        }
        if (n + 1 < size) out[n++] = *p;
        else return NULL;
    }
    if (*p != '"') return NULL;
    out[n] = 0;
    return p + 1;
}
static const char *number(const char *p, size_t *out) {
    char *end;
    unsigned long long v;
    p = skip_ws(p);
    if (*p < '0' || *p > '9' || (*p == '0' && p[1] >= '0' && p[1] <= '9')) return NULL;
    v = strtoull(p, &end, 10);
    if (end - p > 15) return NULL;
    *out = (size_t)v;
    return end;
}

/* {"format":1,"appVersion":"..","timestamp":"..","files":[{"name":..,"size":..,"sha256":..},..]}, keys in any
   order, each exactly once (SaveArchive.java requires exactly these four keys). */
static int parse_manifest(const char *text, Listed *listed, int *count, AppArchiveSummary *summary) {
    const char *p = take(text, '{');
    int seen = 0;
    *count = 0;
    while (p) {
        char key[32];
        if (!(p = string(p, key, sizeof key)) || !(p = take(p, ':'))) return 0;
        if (!strcmp(key, "format") && !(seen & 1)) {
            size_t v;
            if (!(p = number(p, &v)) || v != 1) return 0;
            seen |= 1;
        } else if (!strcmp(key, "appVersion") && !(seen & 2)) {
            if (!(p = string(p, summary->version, sizeof summary->version))) return 0;
            seen |= 2;
        } else if (!strcmp(key, "timestamp") && !(seen & 4)) {
            if (!(p = string(p, summary->timestamp, sizeof summary->timestamp))) return 0;
            seen |= 4;
        } else if (!strcmp(key, "files") && !(seen & 8)) {
            if (!(p = take(p, '['))) return 0;
            if (*skip_ws(p) == ']') p = skip_ws(p) + 1;
            else
                for (;;) {
                    Listed *l = &listed[*count];
                    int fields = 0;
                    if (*count >= ENTRY_LIMIT || !(p = take(p, '{'))) return 0;
                    for (;;) {
                        char field[16];
                        if (!(p = string(p, field, sizeof field)) || !(p = take(p, ':'))) return 0;
                        if (!strcmp(field, "name") && !(fields & 1)) p = string(p, l->name, sizeof l->name), fields |= 1;
                        else if (!strcmp(field, "size") && !(fields & 2)) p = number(p, &l->size), fields |= 2;
                        else if (!strcmp(field, "sha256") && !(fields & 4)) p = string(p, l->sha256, sizeof l->sha256), fields |= 4;
                        else return 0;
                        if (!p) return 0;
                        p = skip_ws(p);
                        if (*p == ',') p++;
                        else if (*p == '}') { p++; break; }
                        else return 0;
                    }
                    if (fields != 7) return 0;
                    (*count)++;
                    p = skip_ws(p);
                    if (*p == ',') p++;
                    else if (*p == ']') { p++; break; }
                    else return 0;
                }
            seen |= 8;
        } else return 0;
        p = skip_ws(p);
        if (*p == ',') p++;
        else if (*p == '}') return seen == 15 && !*skip_ws(p + 1);
        else return 0;
    }
    return 0;
}

/* Reads, checks and (when files is not NULL) keeps the archive's profile files. */
static int load_archive(const char *zipPath, AppZipEntry *entries, int *count, AppArchiveSummary *summary, char *msg, size_t size) {
    Listed listed[ENTRY_LIMIT];
    int n, nlisted = 0, i, j, manifest = -1;
    memset(summary, 0, sizeof *summary);
    n = app_zip_read(zipPath, entries, ENTRY_LIMIT, FILE_LIMIT, TOTAL_LIMIT, summary->sha256, msg, size);
    if (n < 0) return 0;
    for (i = 0; i < n; i++) {
        if (!strcmp(entries[i].name, "manifest.json")) manifest = i;
        else if (!strcmp(entries[i].name, "options.dat") && entries[i].size != 150)
            return app_zip_free(entries, n), msgf(msg, size, 0, "Unexpected options.dat size.", NULL, NULL);
        else if (!app_profile_file(entries[i].name)) {
            snprintf(msg, size, "Unexpected file in the save archive: %s.", entries[i].name);
            return app_zip_free(entries, n), 0;
        }
    }
    if (manifest < 0) return app_zip_free(entries, n), msgf(msg, size, 0, "Missing manifest.json: not a Chroisen2R save archive.", NULL, NULL);
    if (entries[manifest].size > MANIFEST_LIMIT || strlen((char *)entries[manifest].data) != entries[manifest].size ||
        !parse_manifest((char *)entries[manifest].data, listed, &nlisted, summary))
        return app_zip_free(entries, n), msgf(msg, size, 0, "Unsupported save manifest.", NULL, NULL);
    if (nlisted != n - 1) return app_zip_free(entries, n), msgf(msg, size, 0, "The manifest does not list every file.", NULL, NULL);
    for (j = 0; j < nlisted; j++) {
        char hex[65];
        for (i = 0; i < n && (i == manifest || strcmp(entries[i].name, listed[j].name)); i++) {}
        if (i == n) return app_zip_free(entries, n), msgf(msg, size, 0, "Invalid manifest file: %s.", listed[j].name, NULL);
        sha256_hex(entries[i].data, entries[i].size, hex);
        if (entries[i].size != listed[j].size || strcmp(hex, listed[j].sha256))
            return app_zip_free(entries, n), msgf(msg, size, 0, "Hash mismatch for %s: the archive is damaged.", listed[j].name, NULL);
        for (int k = 0; k < j; k++)
            if (!strcmp(listed[k].name, listed[j].name)) return app_zip_free(entries, n), msgf(msg, size, 0, "Duplicate manifest file.", NULL, NULL);
        summary->files++;
        if (slot_name(listed[j].name, "save", ".dat")) summary->slots[listed[j].name[4] - '0'] = 1;
    }
    *count = n;
    return 1;
}

int app_inspect_saves(const char *zip, AppArchiveSummary *summary, char *msg, size_t size) {
    AppZipEntry *entries = calloc(ENTRY_LIMIT, sizeof *entries);
    int n = 0, ok = entries && load_archive(zip, entries, &n, summary, msg, size);
    if (ok) {
        char slots[32] = "";
        for (int s = 0; s < 6; s++)
            if (summary->slots[s]) snprintf(slots + strlen(slots), sizeof slots - strlen(slots), "%s%d", slots[0] ? ", " : "", s + 1);
        snprintf(msg, size, "%d file(s) from Chroisen2R %s (%s); slots: %s.", summary->files, summary->version, summary->timestamp,
                 slots[0] ? slots : "none");
        app_zip_free(entries, n);
    }
    free(entries);
    return ok;
}

int app_import_saves(const char *dataDir, const char *zip, const char *approvedSha256, char *msg, size_t size) {
    AppZipEntry *entries = calloc(ENTRY_LIMIT, sizeof *entries);
    AppArchiveSummary summary;
    char saves[4096], note[600] = "cannot create saves folder";
    int n = 0, i, written = 0, hadOptions = 0;
    if (!entries) return 0;
    if (!load_archive(zip, entries, &n, &summary, msg, size)) return free(entries), 0;
    if (approvedSha256 && strcmp(approvedSha256, summary.sha256)) {
        app_zip_free(entries, n), free(entries);
        return msgf(msg, size, 0, "The archive changed after it was confirmed; nothing was imported.", NULL, NULL);
    }
    snprintf(saves, sizeof saves, "%s/saves", dataDir);
    if (import_mkdirs(saves) || launcher_backup_saves(dataDir, 10, note, sizeof note) < 0) {
        app_zip_free(entries, n), free(entries);
        return msgf(msg, size, 0, "Cannot back up the current saves: %s", note, NULL);
    }
    for (i = 0; i < n; i++) {
        char path[4400];
        if (!strcmp(entries[i].name, "manifest.json")) continue;
        snprintf(path, sizeof path, "%s/%s", saves, entries[i].name);
        if (!app_write_file(path, entries[i].data, entries[i].size)) {
            app_zip_free(entries, n), free(entries);
            snprintf(msg, size, "Writing %s failed after %d file(s). Check userdata/backups. %s", path, written, note);
            return 0;
        }
        written++;
        if (!strcmp(entries[i].name, "options.dat")) hadOptions = 1;
    }
    app_zip_free(entries, n), free(entries);
    /* a 0.1.x zip carries its settings as options.dat; the game reads option.dat, so map it like the folder import */
    if (hadOptions) {
        char opts[300];
        if (!app_map_options(saves, saves, opts, sizeof opts))
            return msgf(msg, size, 0, "Files copied but settings failed: %s. %s", opts, note);
    }
    snprintf(msg, size, "Imported %d file(s) from Chroisen2R %s. %s", written, summary.version, note);
    return 1;
}

int app_slot_info(const char *dataDir, int slot, long *bytes, long long *mtime) {
    char path[4200];
    struct stat st;
    snprintf(path, sizeof path, "%s/saves/save%d.dat", dataDir, slot);
    if (slot < 0 || slot > 5 || stat(path, &st) || !S_ISREG(st.st_mode)) return *bytes = -1, *mtime = 0, 0;
    *bytes = (long)st.st_size, *mtime = (long long)st.st_mtime;
    return 1;
}

int app_delete_slot(const char *dataDir, int slot, char *msg, size_t size) {
    static const char *const forms[] = {"save%d.dat", "save%d.pending", "chro%d.dat", "exinven%d.dat"};
    char note[600], path[4300], name[32];
    long bytes;
    long long mtime;
    int removed = 0;
    size_t i;
    if (slot < 0 || slot > 5) return msgf(msg, size, 0, "No such slot.", NULL, NULL);
    if (!app_slot_info(dataDir, slot, &bytes, &mtime)) {
        snprintf(msg, size, "Slot %d is already empty.", slot + 1);
        return 0;
    }
    if (launcher_backup_saves(dataDir, 10, note, sizeof note) <= 0)
        return msgf(msg, size, 0, "Nothing was deleted: the backup failed (%s).", note, NULL);
    for (i = 0; i < sizeof forms / sizeof *forms; i++) {
        snprintf(name, sizeof name, forms[i], slot);
        snprintf(path, sizeof path, "%s/saves/%s", dataDir, name);
        if (!unlink(path)) removed++;
        else if (errno != ENOENT) return msgf(msg, size, 0, "Cannot delete %s. %s", name, note);
    }
    snprintf(msg, size, "Deleted slot %d (%d file(s)). %s", slot + 1, removed, note);
    return 1;
}

/* ---- crash report ---------------------------------------------------------------------------------------- */
static int newest_logs(const char *dir, char names[][128], int max) {
    DIR *d = opendir(dir);
    struct dirent *e;
    int n = 0, i, j;
    while (d && (e = readdir(d))) {
        size_t len = strlen(e->d_name);
        if (len < 5 || len >= 128 || strcmp(e->d_name + len - 4, ".log")) continue;
        if (n < max) snprintf(names[n++], 128, "%s", e->d_name);
        else {
            for (i = 0, j = 0; i < n; i++)
                if (strcmp(names[i], names[j]) < 0) j = i;
            if (strcmp(e->d_name, names[j]) > 0) snprintf(names[j], 128, "%s", e->d_name);
        }
    }
    if (d) closedir(d);
    for (i = 0; i < n; i++) /* newest (largest UTC name) first */
        for (j = i + 1; j < n; j++)
            if (strcmp(names[j], names[i]) > 0) {
                char t[128];
                memcpy(t, names[i], 128), memcpy(names[i], names[j], 128), memcpy(names[j], t, 128);
            }
    return n;
}

int app_crash_report(const char *dataDir, const char *version, char *path, size_t pathSize, char *msg, size_t size) {
    enum { LOG_TAIL = 256 * 1024 };
    char dir[4096], file[4400], report[8192], stamp[40], logs[3][128], entry[200];
    ProfileFile files[ENTRY_LIMIT];
    AppZipWriter *zip = malloc(sizeof(AppZipWriter));
    size_t used, n;
    int nlogs, nfiles, i, ok;
    uint8_t *data;
    if (!zip) return 0;
    utc_stamp(stamp, sizeof stamp, "%Y-%m-%dT%H:%M:%SZ");
    snprintf(dir, sizeof dir, "%s/logs", dataDir);
    nlogs = newest_logs(dir, logs, 3);
    snprintf(dir, sizeof dir, "%s/saves", dataDir);
    nfiles = read_profile(dir, files, ENTRY_LIMIT, NULL, 0);
    used = (size_t)snprintf(report, sizeof report,
                            "Chroisen2R crash report\nversion: %s\ncreated: %s\nos: %s\ndata folder: %s\nlogs: %d\nprofile files: %d\n",
                            version, stamp,
#ifdef _WIN32
                            "windows",
#elif defined(__APPLE__)
                            "macos",
#elif defined(__ANDROID__)
                            "android",
#else
                            "linux",
#endif
                            dataDir, nlogs, nfiles < 0 ? 0 : nfiles);
    for (i = 0; i < nfiles && used < sizeof report; i++)
        used += (size_t)snprintf(report + used, sizeof report - used, "  %s %zu\n", files[i].name, files[i].size);
    if (used >= sizeof report) used = sizeof report - 1;
    if (!open_export(zip, dataDir, "chroisen2r-crash", path, pathSize)) {
        free(zip);
        if (nfiles > 0) free_profile(files, nfiles);
        return msgf(msg, size, 0, "Cannot create a file in %s/exports.", dataDir, NULL);
    }
    app_zip_add(zip, "report.txt", report, used);
    for (i = 0; i < nlogs; i++) {
        snprintf(file, sizeof file, "%s/logs/%s", dataDir, logs[i]);
        if ((data = app_read_file(file, 64u * 1024 * 1024, &n))) {
            snprintf(entry, sizeof entry, "logs/%s", logs[i]);
            app_zip_add(zip, entry, n > LOG_TAIL ? data + n - LOG_TAIL : data, n > LOG_TAIL ? LOG_TAIL : n);
            free(data);
        }
    }
    snprintf(file, sizeof file, "%s/launcher.json", dataDir);
    if ((data = app_read_file(file, 65536, &n))) app_zip_add(zip, "launcher.json", data, n), free(data);
    for (i = 0; i < nfiles; i++) {
        snprintf(entry, sizeof entry, "saves/%s", files[i].name);
        app_zip_add(zip, entry, files[i].data, files[i].size);
    }
    ok = app_zip_end(zip);
    free(zip);
    if (nfiles > 0) free_profile(files, nfiles);
    if (!ok) return unlink(path), msgf(msg, size, 0, "Writing %s failed.", path, NULL);
    snprintf(msg, size, "Crash report written: %s (%d log(s), %d save file(s)). Send this file with your report.", path, nlogs,
             nfiles < 0 ? 0 : nfiles);
    return 1;
}
