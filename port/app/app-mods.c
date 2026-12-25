/* mod manifests and mods.dat for the launcher's Mods screen (see app.h). Host code.
   Manifests: mods/builtin/<id>/mod.txt (docs/modding.md). Settings: <saves>/mods.dat in the 0.1.x format, which
   port/mods/port-mods.c also reads: "chroisen2r-mods-v1", then "<id> 0|1" and "<id>.<setting> <value>".
   A rewrite keeps every line it does not own, so a 0.1.x release and the game's own loader share the file safely. */
/* Paths and messages are bounded by their buffers on purpose: a truncated path fails its open, a truncated
   message is still shown. */
#pragma GCC diagnostic ignored "-Wformat-truncation"
#include "app.h"
#include "app-zip.h"
#include "import.h"
#include <dirent.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#ifndef PATH_MAX
#define PATH_MAX 4096
#endif

static int is_dir(const char *path) {
    struct stat st;
    return !stat(path, &st) && S_ISDIR(st.st_mode);
}

const char *app_mods_dir(const char *self) {
    static char dir[PATH_MAX];
    static const char *const below[] = {"/mods/builtin", "/../share/chroisen2r/mods/builtin"};
    const char *env = getenv("C2R_MODS_DIR");
    char base[PATH_MAX], *slash;
    size_t i;
    if (env && *env) return is_dir(env) ? (snprintf(dir, sizeof dir, "%s", env), dir) : NULL;
    snprintf(base, sizeof base, "%s", self ? self : "");
    slash = strrchr(base, '/');
#ifdef _WIN32
    if (strrchr(base, '\\') > slash) slash = strrchr(base, '\\');
#endif
    if (slash) {
        *slash = 0;
        for (i = 0; i < sizeof below / sizeof *below; i++) {
            snprintf(dir, sizeof dir, "%s%s", base, below[i]);
            if (is_dir(dir)) return dir;
        }
    }
    snprintf(dir, sizeof dir, "mods/builtin");
    return is_dir(dir) ? dir : NULL;
}

static char *trim(char *s) {
    char *end;
    while (*s == ' ' || *s == '\t') s++;
    end = s + strlen(s);
    while (end > s && (end[-1] == '\n' || end[-1] == '\r' || end[-1] == ' ' || end[-1] == '\t')) *--end = 0;
    return s;
}

/* setting = <name> <toggle|slider|choice|action> <default> "Label" ["Description"] [a|b|c or "a|b|c"] min= max= step= */
static void parse_setting(AppMod *mod, const char *text) {
    AppModSetting *s;
    char kind[16], def[32], quoted[4][200];
    const char *p, *bare = NULL;
    int nquoted = 0;
    if (mod->nsettings >= APP_MAX_SETTINGS) return;
    s = &mod->settings[mod->nsettings];
    memset(s, 0, sizeof *s);
    if (sscanf(text, "%47s %15s %31s", s->name, kind, def) != 3) return;
    if (!strcmp(kind, "toggle")) s->type = 0, s->max = 1, s->def = !strcmp(def, "on");
    else if (!strcmp(kind, "slider")) s->type = 1, s->def = atoi(def);
    else if (!strcmp(kind, "choice")) s->type = 2;
    else return; /* "action" (key rebinding) is edited in the game */
    s->step = 1;
    for (p = text; *p; p++) {
        if (*p == '"') {
            const char *close = strchr(p + 1, '"');
            if (!close) break;
            if (nquoted < 4) snprintf(quoted[nquoted++], sizeof quoted[0], "%.*s", (int)(close - p - 1), p + 1);
            p = close;
        } else if (p[0] == ' ' && p[1] != '"') {
            if (!strncmp(p, " min=", 5)) s->min = atoi(p + 5);
            else if (!strncmp(p, " max=", 5)) s->max = atoi(p + 5);
            else if (!strncmp(p, " step=", 6)) s->step = atoi(p + 6);
            else if (strchr(p + 1, '|') && strcspn(p + 1, " ") > strcspn(p + 1, "|") && !bare && nquoted) bare = p + 1;
        }
    }
    if (nquoted) snprintf(s->label, sizeof s->label, "%s", quoted[0]);
    if (s->type == 2) {
        char options[200] = "", *tok, *bar;
        if (bare) snprintf(options, sizeof options, "%.*s", (int)strcspn(bare, " \n"), bare);
        else if (nquoted > 1 && strchr(quoted[nquoted - 1], '|')) snprintf(options, sizeof options, "%s", quoted[nquoted - 1]);
        for (tok = options; options[0] && tok && s->nchoices < 8; tok = bar ? bar + 1 : NULL) {
            if ((bar = strchr(tok, '|'))) *bar = 0;
            snprintf(s->choices[s->nchoices++], sizeof s->choices[0], "%s", tok);
        }
        s->max = s->nchoices ? s->nchoices - 1 : 0;
        if (def[0] >= '0' && def[0] <= '9') s->def = atoi(def);
        else
            for (int i = 0; i < s->nchoices; i++)
                if (!strcmp(s->choices[i], def)) s->def = i;
    }
    if (nquoted > 1 && !(s->type == 2 && !bare && nquoted == 2)) snprintf(s->description, sizeof s->description, "%s", quoted[1]);
    if (s->step < 1) s->step = 1;
    s->value = s->def, s->stored = 0;
    mod->nsettings++;
}

static int load_manifest(const char *dir, const char *id, AppMod *mod) {
    char path[PATH_MAX + 64], line[1024];
    FILE *f;
    int desktop = -1;
    snprintf(path, sizeof path, "%s/%s/mod.txt", dir, id);
    if (!(f = fopen(path, "r"))) return 0;
    memset(mod, 0, sizeof *mod);
    snprintf(mod->id, sizeof mod->id, "%s", id);
    snprintf(mod->name, sizeof mod->name, "%s", id);
    mod->order = 1000;
    while (fgets(line, sizeof line, f)) {
        char *eq = strchr(line, '='), *key, *value;
        if (line[0] == '#' || !eq) continue;
        *eq = 0, key = trim(line), value = trim(eq + 1);
        if (!strcmp(key, "id") && strcmp(value, id)) return fclose(f), 0; /* folder and id must agree */
        if (!strcmp(key, "name")) snprintf(mod->name, sizeof mod->name, "%s", value);
        else if (!strcmp(key, "description")) snprintf(mod->description, sizeof mod->description, "%s", value);
        else if (!strcmp(key, "author")) snprintf(mod->author, sizeof mod->author, "%s", value);
        else if (!strcmp(key, "version")) snprintf(mod->version, sizeof mod->version, "%s", value);
        else if (!strcmp(key, "default")) mod->defaultOn = !strcmp(value, "on");
        else if (!strcmp(key, "default_desktop")) desktop = !strcmp(value, "on");
        else if (!strcmp(key, "network")) mod->network = !strcmp(value, "required");
        else if (!strcmp(key, "order")) mod->order = atoi(value);
        else if (!strcmp(key, "setting")) parse_setting(mod, value);
    }
    fclose(f);
#if !defined(__ANDROID__) && !defined(C2R_PHONE) /* C2R_PHONE: the iOS build (tools/src/port-ios.ts) */
    if (desktop >= 0) mod->defaultOn = desktop; /* the port is a desktop build (as port-mods.c) */
#else
    (void)desktop; /* Android keeps the plain default, as its loader (port-mods.c) does */
#endif
    mod->enabled = mod->defaultOn;
    return 1;
}

static int by_order(const void *a, const void *b) {
    const AppMod *x = a, *y = b;
    return x->order != y->order ? (x->order < y->order ? -1 : 1) : strcmp(x->id, y->id);
}

static AppMod *find(AppMod *mods, int count, const char *id) {
    for (int i = 0; i < count; i++)
        if (!strcmp(mods[i].id, id)) return &mods[i];
    return NULL;
}

int app_mods_load(const char *modsDir, const char *dataDir, int (*supported)(const char *id), AppMod *mods, int max) {
    char saves[PATH_MAX];
    snprintf(saves, sizeof saves, "%s/saves", dataDir);
    return app_mods_load_saves(modsDir, saves, supported, mods, max);
}

int app_mods_load_saves(const char *modsDir, const char *savesDir, int (*supported)(const char *id), AppMod *mods, int max) {
    DIR *dir = modsDir ? opendir(modsDir) : NULL;
    struct dirent *e;
    char path[PATH_MAX + 64], line[512];
    FILE *f;
    int n = 0;
    while (dir && (e = readdir(dir)) && n < max)
        if (e->d_name[0] != '.' && strlen(e->d_name) < sizeof mods[0].id && load_manifest(modsDir, e->d_name, &mods[n])) n++;
    if (dir) closedir(dir);
    qsort(mods, (size_t)n, sizeof *mods, by_order);
    for (int i = 0; i < n; i++) mods[i].supported = supported ? supported(mods[i].id) : 1;
    snprintf(path, sizeof path, "%s/mods.dat", savesDir);
    if (!(f = fopen(path, "r"))) return n;
    if (!fgets(line, sizeof line, f) || strcmp(trim(line), "chroisen2r-mods-v1")) return fclose(f), n;
    while (fgets(line, sizeof line, f)) {
        char key[160], *dot;
        long value;
        AppMod *mod;
        if (sscanf(line, "%159s %ld", key, &value) != 2) continue;
        if ((dot = strchr(key, '.'))) {
            *dot = 0;
            if ((mod = find(mods, n, key)))
                for (int s = 0; s < mod->nsettings; s++)
                    if (!strcmp(mod->settings[s].name, dot + 1)) mod->settings[s].value = (int)value, mod->settings[s].stored = 1;
        } else if ((mod = find(mods, n, key)) && (value == 0 || value == 1))
            mod->enabled = (int)value, mod->stored = 1;
    }
    fclose(f);
    return n;
}

/* 1 when a mods.dat line belongs to a stored value of these mods (it is rewritten from the table). */
static int owned(const AppMod *mods, int count, const char *key) {
    char id[160], *dot;
    snprintf(id, sizeof id, "%s", key);
    if ((dot = strchr(id, '.'))) *dot = 0;
    for (int i = 0; i < count; i++) {
        if (strcmp(mods[i].id, id)) continue;
        if (!dot) return mods[i].stored;
        for (int s = 0; s < mods[i].nsettings; s++)
            if (!strcmp(mods[i].settings[s].name, dot + 1)) return mods[i].settings[s].stored;
    }
    return 0;
}

int app_mods_save(const char *dataDir, const AppMod *mods, int count, char *msg, size_t size) {
    char saves[PATH_MAX];
    snprintf(saves, sizeof saves, "%s/saves", dataDir);
    return app_mods_save_saves(saves, mods, count, msg, size);
}

int app_mods_save_saves(const char *saves, const AppMod *mods, int count, char *msg, size_t size) {
    char path[PATH_MAX + 64], line[512], key[160];
    char *out = malloc(256 * 1024);
    size_t used = 0, cap = 256 * 1024;
    FILE *f;
    int ok;
    if (!out) return 0;
    snprintf(path, sizeof path, "%s/mods.dat", saves);
    used += (size_t)snprintf(out, cap, "chroisen2r-mods-v1\n");
    if ((f = fopen(path, "r"))) {
        if (fgets(line, sizeof line, f) && !strcmp(trim(line), "chroisen2r-mods-v1"))
            while (fgets(line, sizeof line, f) && used + sizeof line < cap) {
                char *t = trim(line);
                if (!*t || (sscanf(t, "%159s", key) == 1 && owned(mods, count, key))) continue;
                used += (size_t)snprintf(out + used, cap - used, "%s\n", t);
            }
        fclose(f);
    }
    for (int i = 0; i < count && used + 256 < cap; i++) {
        if (mods[i].stored) used += (size_t)snprintf(out + used, cap - used, "%s %d\n", mods[i].id, mods[i].enabled);
        for (int s = 0; s < mods[i].nsettings && used + 256 < cap; s++)
            if (mods[i].settings[s].stored)
                used += (size_t)snprintf(out + used, cap - used, "%s.%s %d\n", mods[i].id, mods[i].settings[s].name, mods[i].settings[s].value);
    }
    ok = !import_mkdirs(saves) && app_write_file(path, out, used);
    free(out);
    if (msg && size) snprintf(msg, size, ok ? "Saved mod settings to %s." : "Cannot write %s.", path);
    return ok;
}

void app_mods_all_off(AppMod *mods, int count) {
    for (int i = 0; i < count; i++) mods[i].enabled = 0, mods[i].stored = 1;
}
