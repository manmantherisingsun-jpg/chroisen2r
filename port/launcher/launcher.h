/* the launcher: the port executable started with no arguments, or with a launcher flag, runs
   the launcher instead of the game. Host code, no matched source.

     chroisen2-port                               the launcher window (SDL3 builds; others print usage)
     chroisen2-port --launcher [--data DIR] [--launcher-script FILE [--out DIR]]
     chroisen2-port --import APK [--data DIR] [--deep] [--force]      headless import (same result as apk-import.ts)
     chroisen2-port --verify [--deep] [--data DIR]                     headless quick/deep check
     chroisen2-port --identify APK                                     verdict only

   --data defaults to $C2R_USERDATA, else ~/Library/Application Support/Chroisen2R (macOS), else userdata/ beside
   the AppImage ($APPIMAGE) or the executable (defaultDataDir in tools/src/apk-import.ts). Inside it: game/ (import),
   saves/, logs/, cache/ and launcher.json. */
#ifndef C2R_LAUNCHER_H
#define C2R_LAUNCHER_H
#include "backend.h"
#include <stddef.h>

typedef struct {
    int scale;      /* window = scale x 800x480, 1..4 */
    int fullscreen; /* borderless fullscreen */
    int scaleMode;  /* SCALE_LETTERBOX / SCALE_INTEGER / SCALE_STRETCH */
    int linear;     /* filter: 0 nearest, 1 linear */
    int music, effects, mute;
    char keys[BIND_ACTIONS][BIND_KEYS][32]; /* SDL key names, "" unused */
} LauncherSettings;

/* 1 when argv asks for the launcher (no arguments, or a launcher flag first). */
int launcher_wanted(int argc, char **argv);
/* Runs the launcher (CLI or window); the process exit status. */
int launcher_entry(int argc, char **argv);

/* Shared by launcher-main.c and launcher-ui.c. */
extern const char *const launcherActions[BIND_ACTIONS];
extern const char *const launcherScaleModes[3];
void launcher_defaults(LauncherSettings *s);
int launcher_load(const char *dataDir, LauncherSettings *s); /* 1 when launcher.json was read */
int launcher_save(const char *dataDir, const LauncherSettings *s);
/* The game's argv for Play (NULL-terminated, strings in a static buffer); writes cache/bindings.txt. Extra
   arguments from $C2R_LAUNCHER_PLAY_ARGS (space-separated; used by scripted tests) go last. */
char **launcher_play_args(const char *self, const char *dataDir, const char *gameDir, const LauncherSettings *s);
/* Copies the top-level files of <data>/saves (save0-5.dat, option.dat...) to <data>/backups/<UTC time>/ and keeps
   the newest `keep` backups. Returns the number of files copied (0: nothing to back up), -1 on an error. */
int launcher_backup_saves(const char *dataDir, int keep, char *message, size_t size);
/* Backup folder names under <data>/backups, newest first (at most max). */
int launcher_list_backups(const char *dataDir, char names[][40], int max);
/* Restores backups/<name> into saves/ after backing up the current saves (so a restore can be undone). 1 on success. */
int launcher_restore_backup(const char *dataDir, const char *name, int keep, char *message, size_t size);
/* Exclusive lock on <data>/saves/.c2r-profile.lock (the same file 0.1.x locks), held while the launcher
   runs so two launchers cannot start games on the same saves. The fd, or -1 with a message. */
int launcher_lock_profile(const char *dataDir, char *message, size_t size);
/* Save folders of an earlier Chroisen2R (0.1.x keeps userdata/saves/save0-5.dat beside its exe or AppImage; Linux
   also ~/.local/share/chroisen2r/saves) found next to this program, other than <data>/saves. Returns the count. */
int launcher_find_old_saves(const char *self, const char *dataDir, char dirs[][4096], int max);
/* Backs up <data>/saves, then copies the top-level *.dat files of `from` into it. 1 on success. */
int launcher_import_old_saves(const char *dataDir, const char *from, int keep, char *message, size_t size);
/* This executable's path (for Play), and the default data folder. Static buffers. */
const char *launcher_self(const char *argv0);
const char *launcher_default_data(const char *self);

#if C2R_HOST_SDL == 3
/* The launcher window (launcher-ui.c). script: --launcher-script FILE or NULL; shots: folder for its `shot`s. */
int launcher_ui(const char *self, const char *dataDir, const char *script, const char *shots);
#endif
#endif
