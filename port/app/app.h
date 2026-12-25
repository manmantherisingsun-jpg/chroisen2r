/* the app shell around the exact-source port (host code, no matched source): what the port offers
   outside the game itself, for the launcher and the in-game menu.

   0.1.x in these comments means the earlier Chroisen2R releases (0.1.0 to 0.1.33, listed in changelog.inc). They
   were built from a different codebase that is not in this repository. The port reads and writes their save
   ZIPs, mods.dat and settings, and keeps several of their screens.

     app-archive.c   save ZIP export/import in the Android SaveArchive format, slot delete with backup,
                     crash-report ZIP
     app-migrate.c   one-time verified copy of an earlier Chroisen2R's saves, settings and mods.dat
     app-mods.c      mod manifests (mods/builtin/<id>/mod.txt) and mods.dat in the 0.1.x format
     app-cli.c       headless commands (--app-...) for scripts and tests

   Everything works on a data folder (the launcher's userdata: saves/, backups/, exports/, imports/, logs/). */
#ifndef C2R_PORT_APP_H
#define C2R_PORT_APP_H
#include <stddef.h>

/* SDL3 desktop (app-direct.c). app_prepare_game keeps the original arguments for a restart. The restart runs the program again
   after the live saves changed. */
int app_prepare_game(int *argc, char ***argv);
void app_request_restart(void);
int app_restart_requested(void);
int app_restart_game(void);

/* ---- save archives (app-archive.c) ---------------------------------------------------------------------- */
/* 1 when name is a profile file the Android app's SaveArchive accepts (save0-5.dat/.pending, chro0-5.dat,
   options.dat, exinven[0-5].dat, mods.dat, camera-zoom.dat, big-minimap.dat, controller.cfg, keyboard.cfg,
   options-width.dat, .pending-reward-journal). */
int app_profile_file(const char *name);
/* Writes <data>/exports/chroisen2r-saves-<UTC time>[-n].zip from <data>/saves: manifest.json
   {"format":1,"appVersion","timestamp","files":[{name,size,sha256}]} plus every profile file, the same format
   as SaveArchive.java writes. path gets the ZIP's path. 1 on success. */
int app_export_saves(const char *dataDir, const char *version, char *path, size_t pathSize, char *msg, size_t size);
/* Reads and checks a save ZIP (allow-listed names only, no folders or links, size limits, manifest hashes).
   Fills summary (slots found, app version) and returns 1 when the archive is acceptable. */
typedef struct {
    int slots[6];   /* 1 when saveN.dat is in the archive */
    int files;      /* profile files in the archive */
    char version[64];
    char timestamp[64];
    char sha256[65]; /* the ZIP file's own SHA-256 (what the confirmation approved) */
} AppArchiveSummary;
int app_inspect_saves(const char *zip, AppArchiveSummary *summary, char *msg, size_t size);
/* Imports a checked ZIP into <data>/saves: backs the current saves up first (launcher backups/), then writes
   each file atomically. approvedSha256 (or NULL) must equal the ZIP's hash, so an archive changed after the
   confirmation is refused. Local files the archive lacks are kept, as in 0.1.x. 1 on success. */
int app_import_saves(const char *dataDir, const char *zip, const char *approvedSha256, char *msg, size_t size);
/* Slot list for the Saves screen: size of saveN.dat (or -1) and its modification time. */
int app_slot_info(const char *dataDir, int slot, long *bytes, long long *mtime);
/* Delete data for one slot (title-screen Delete in 0.1.33): backs up the whole saves/ folder, then removes only
   saveN.dat, saveN.pending, chroN.dat and exinvenN.dat of that slot. Other slots stay untouched. 1 on success. */
int app_delete_slot(const char *dataDir, int slot, char *msg, size_t size);
/* Crash report: <data>/exports/chroisen2r-crash-<UTC time>.zip with report.txt (version, OS, data folder
   listing), the newest game logs (tail-bounded), launcher.json, and the profile files (bounded), like the
   0.1.x crash report. path gets the ZIP. 1 on success. */
int app_crash_report(const char *dataDir, const char *version, char *path, size_t pathSize, char *msg, size_t size);

/* ---- one-time import from an earlier Chroisen2R (app-migrate.c) ---------------------------------------- */
/* Old profile folders (the folder that holds save0-5.dat), most likely first: our own exe/AppImage folder's
   userdata/saves when this data folder is elsewhere, sibling game folders' userdata/saves, Windows
   %APPDATA%\Chroisen2R\saves, Linux $XDG_DATA_HOME/chroisen2r/saves (~/.local/share), and the Android export
   folder <data>/imports. Folders equal to <data>/saves are skipped. Returns the count. */
int app_find_old_profiles(const char *self, const char *dataDir, char dirs[][4096], int max);
/* 1 when <data>/saves/.c2r-migrated exists (the one-time import already ran, or the player skipped it). */
int app_migrated(const char *dataDir);
/* Copies an old profile folder into <data>/saves once: profile files plus mods/ and moddata/ folders, each
   verified by SHA-256 after the copy; current saves are backed up first; the source is only read. Writes
   <data>/saves/.c2r-migrated ("C2R verified portable migration v1" + source) as the last step. */
int app_migrate(const char *dataDir, const char *from, char *msg, size_t size);
/* 0.1.x settings -> the port's (run by app_migrate after the copy; each writes a one-line note):
   options.dat -> option.dat (same 150-byte record, HUD moved from the 0.1.x width to 800, speed/zoom clamped, the
   port's own login id kept when option.dat already exists); keyboard.cfg -> launcher.json movement/attack/back keys. */
int app_map_options(const char *from, const char *savesDir, char *note, size_t size);
int app_option_width(const char *saves); /* option.dat's layout width (option-width.dat), 0 when unknown */
int app_map_keyboard(const char *from, const char *dataDir, char *note, size_t size);
/* Records that the player declined the offer, so it is not shown again. */
int app_migrate_skip(const char *dataDir, char *msg, size_t size);

/* ---- mods (app-mods.c) ----------------------------------------------------------------------------------- */
#define APP_MAX_MODS 48
#define APP_MAX_SETTINGS 12
typedef struct {
    char name[48], label[64], description[200];
    int type; /* 0 toggle, 1 slider, 2 choice */
    int def, min, max, step, value, stored;
    char choices[8][32];
    int nchoices;
} AppModSetting;
typedef struct {
    char id[48], name[64], description[400], author[48], version[16];
    int defaultOn, enabled, stored, supported, network, order;
    AppModSetting settings[APP_MAX_SETTINGS];
    int nsettings;
} AppMod;
/* The manifest folder: $C2R_MODS_DIR, <exe dir>/mods/builtin, <exe dir>/../share/chroisen2r/mods/builtin,
   then ./mods/builtin. NULL when none exists. */
const char *app_mods_dir(const char *self);
/* Reads every manifest (sorted by order, then id) and <data>/saves/mods.dat. supported(id) (may be NULL) marks
   the mods the port can run. Returns the count. */
int app_mods_load(const char *modsDir, const char *dataDir, int (*supported)(const char *id), AppMod *mods, int max);
/* Writes mods.dat in the 0.1.x format ("chroisen2r-mods-v1", "<id> 0|1", "<id>.<setting> <value>"), keeping
   every line it does not own. Only stored values are written. 1 on success. */
int app_mods_save(const char *dataDir, const AppMod *mods, int count, char *msg, size_t size);
/* The same with the saves folder itself (the game knows its saves folder, not the data folder). */
int app_mods_load_saves(const char *modsDir, const char *savesDir, int (*supported)(const char *id), AppMod *mods, int max);
int app_mods_save_saves(const char *savesDir, const AppMod *mods, int count, char *msg, size_t size);
/* All mods off: an explicit, stored 0 for every id, so no manifest default turns one back on. */
void app_mods_all_off(AppMod *mods, int count);

/* ---- headless commands (app-cli.c) -------------------------------------------------------------------------- */
int app_wanted(int argc, char **argv);
int app_entry(int argc, char **argv);
/* The version shown by the launcher and in exports. */
const char *app_version(void);
#endif
