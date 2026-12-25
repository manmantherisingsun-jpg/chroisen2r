#if C2R_HOST_SDL == 3 || defined(__ANDROID__) /* Android's SDL2 host too (app-sdl.h) */
#include "app-saves.h"
#include "app.h"
#include "app-native.h" /* drawn in the game frame with the game's boxes and font */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

enum { EXPORT, IMPORT, FOLDER, CRASH, SLOT, ROWS = SLOT + 6 };
/* rows 28 high, text centred on the box (the game's small font draws its glyphs well below its y, so text
   at y + 2 sat on the 23-px box's bottom border). */
enum { TOP = 76, ROW = 28, SLOTS_GAP = 28, LEFT = 32, ANSWER_Y = 414, MESSAGE_Y = 388 };
#ifdef __ANDROID__
/* Android exports, imports and writes crash reports through its document picker (SaveManagerActivity,
   CrashReportActivity: port/android/jni/android-menu.c); it has no saves folder to open. */
extern void C2R_AndroidSaveManager(int import);
extern void C2R_AndroidCrashReport(void);
static const char *const actions[] = {"Export saves ZIP...", "Import saves ZIP...", "Open saves folder", "Create crash report..."};
static const char *const hints[] = {"Choose where to save the ZIP.",
                                    "Choose a PC or Android save ZIP.",
                                    "Not available on Android.",
                                    "Includes logs and saves. Review first."};
#else
static const char *const actions[] = {"Export saves ZIP", "Import saves ZIP...", "Open saves folder", "Create crash report ZIP"};
static const char *const hints[] = {"Copy saves to userdata/exports.",
                                    "Choose a PC or Android save ZIP.",
                                    "View the files in userdata/saves.",
                                    "Includes logs and saves. Review first."};
#endif
static char data[4096], message[4600], archive[4096];
static AppArchiveSummary summary;
static int selected, confirming, picking;
static long bytes[6];
static long long modified[6];
#ifndef __ANDROID__
static SDL_AtomicInt picked;
static SDL_Window *window;
#endif

static int row_y(int row) { return TOP + row * ROW + (row >= SLOT ? SLOTS_GAP : 0); }

void app_saves_open(const char *saves) {
    size_t len = strlen(saves);
    selected = confirming = 0;
    data[0] = message[0] = 0;
    /* Archive helpers work on the parent of saves/. Never touch a different
       profile when the developer supplied an arbitrary --saves directory. */
    if (len < sizeof data) {
        SDL_strlcpy(data, saves, sizeof data);
        for (char *p = data; *p; p++) if (*p == '\\') *p = '/';
        while (len && data[len - 1] == '/') data[--len] = 0;
        if (len > 6 && !strcmp(data + len - 6, "/saves")) data[len - 6] = 0;
        else if (!strcmp(data, "saves")) strcpy(data, ".");
        else data[0] = 0;
    }
    if (!data[0]) return;
    for (int i = 0; i < 6; i++) app_slot_info(data, i, &bytes[i], &modified[i]);
}

#ifndef __ANDROID__
/* SDL can deliver the picker result on a different thread. Only publish the
   path here. Inspection and the confirmed import both run on the game thread. */
static void SDLCALL chosen(void *unused, const char *const *files, int filter) {
    int state = !files ? -1 : !files[0] ? 1 : 2;
    if (state == 2 && SDL_strlcpy(archive, files[0], sizeof archive) >= sizeof archive) state = -1;
    SDL_SetAtomicInt(&picked, state);
}

static void open_folder(void) {
    char absolute[4096], url[3 * sizeof absolute + 16] = "file://";
    if (!realpath(data, absolute)) {
        snprintf(message, sizeof message, "Cannot locate %s.", data);
        return;
    }
    char *at = url + strlen(url);
    if (absolute[0] != '/') *at++ = '/';
    for (const unsigned char *p = (const unsigned char *)absolute; *p; p++) {
        if (SDL_isalnum(*p) || strchr("/:-_.~", *p)) *at++ = (char)*p;
        else at += sprintf(at, "%%%02X", *p);
    }
    strcpy(at, "/saves");
    if (!SDL_OpenURL(url)) snprintf(message, sizeof message, "Cannot open folder. %s", SDL_GetError());
}

#endif

#ifdef __ANDROID__
static void activate(void) {
    message[0] = 0;
    if (selected == EXPORT || selected == IMPORT) C2R_AndroidSaveManager(selected == IMPORT);
    else if (selected == CRASH) C2R_AndroidCrashReport();
    else if (selected == FOLDER) snprintf(message, sizeof message, "Android keeps saves inside the app. Use Export.");
    else if (bytes[selected - SLOT] >= 0) {
        confirming = 1;
        snprintf(message, sizeof message, "Delete slot %d and its companion files?", selected - SLOT + 1);
    }
}
#else
static void activate(void) {
    static const SDL_DialogFileFilter filter = {"Chroisen2R save ZIP", "zip"};
    char path[4300];
    int ok;
    message[0] = 0;
    if (selected == IMPORT) {
        picking = 1;
        SDL_ShowOpenFileDialog(chosen, NULL, window, &filter, 1, NULL, false);
    } else if (selected == FOLDER) open_folder();
    else if (selected >= SLOT) {
        if (bytes[selected - SLOT] < 0) return;
        confirming = 1;
        snprintf(message, sizeof message, "Delete slot %d and its companion files?", selected - SLOT + 1);
    } else {
        if (selected == EXPORT) ok = app_export_saves(data, app_version(), path, sizeof path, message, sizeof message);
        else ok = app_crash_report(data, app_version(), path, sizeof path, message, sizeof message);
        if (ok) snprintf(message, sizeof message, "Saved to %s", path);
    }
}
#endif

/* CONTINUE held at the title (port/mods/menu-title.c), after app_overlay_show(TAB_SAVES): the Saves
   tab's own "Create crash report ZIP" row, so its "Saved to <path>" line is the message shown. */
void app_saves_crash_report(void) {
    selected = CRASH;
    activate();
}

static void confirm(void) {
    int ok = selected == IMPORT ? app_import_saves(data, archive, summary.sha256, message, sizeof message)
                                : app_delete_slot(data, selected - SLOT, message, sizeof message);
    confirming = 0;
    if (ok) app_request_restart();
}

int app_saves_event(const SDL_Event *e) {
    int key = e->type == SDL_EVENT_KEY_DOWN;
    int click = e->type == SDL_EVENT_MOUSE_BUTTON_DOWN && e->button.button == SDL_BUTTON_LEFT;
    if (!key && !click) return 0;
    if (picking || app_restart_requested()) return 1;
    if (confirming) {
        if (key && !e->key.repeat && APP_KEY(e) == SDLK_Y) confirm();
        else if (key && (APP_KEY(e) == SDLK_N || APP_KEY(e) == SDLK_ESCAPE || APP_KEY(e) == SDLK_BACKSPACE))
            confirming = 0, message[0] = 0;
        else if (click && e->button.y >= ANSWER_Y && e->button.y < ANSWER_Y + 24) {
            float x = e->button.x - LEFT;
            if (x >= 0 && x < 128) confirm();
            else if (x >= 144 && x < 272) confirming = 0, message[0] = 0;
        }
        return 1;
    }
    if (!data[0]) return 0;
    if (click && e->button.x >= LEFT && e->button.x < LEFT + 224) {
        for (int i = 0; i < ROWS; i++)
            if (e->button.y >= row_y(i) && e->button.y < row_y(i) + ROW - 2) {
                selected = i;
                activate();
                return 1;
            }
    }
    if (!key) return 0;
    switch (APP_KEY(e)) {
    case SDLK_UP: case SDLK_W: selected = (selected + ROWS - 1) % ROWS; break;
    case SDLK_DOWN: case SDLK_S: selected = (selected + 1) % ROWS; break;
    case SDLK_RETURN: case SDLK_SPACE: case SDLK_Z:
        if (!e->key.repeat) activate();
        break;
    default: return 0;
    }
    return 1;
}

static void label(SDL_Renderer *r, int x, int y, const char *s, Uint32 rgb) {
    (void)r;
    app_native_text(s, x, y - 3, app_native_rgb(rgb), NATIVE_FONT_SMALL, 0);
}

static void button(SDL_Renderer *r, int x, int y, int width, const char *name, int focus, int enabled) {
    (void)r;
    app_native_box(x, y, width, ROW - 2, focus);
    app_native_text(name, x + 12, y + (ROW - 2) / 2 - 16, !enabled ? NATIVE_GREY : focus ? NATIVE_TITLE : NATIVE_WHITE, NATIVE_FONT_SMALL, 0);
}

void app_saves_draw(SDL_Renderer *r, int width) {
    char line[160];
#ifndef __ANDROID__
    window = SDL_GetRenderWindow(r);
#endif
    if (!data[0]) {
        label(r, LEFT, TOP, "Save management needs a profile with a saves/ folder.", 0xffdc89);
        return;
    }
#ifndef __ANDROID__
    if (picking) {
        int state = SDL_GetAtomicInt(&picked);
        if (state) {
            SDL_SetAtomicInt(&picked, 0);
            picking = 0;
            if (state == 2) confirming = app_inspect_saves(archive, &summary, message, sizeof message);
            else if (state < 0) strcpy(message, "Could not open the file picker or read the selected path.");
        }
    }
#endif
    for (int i = 0; i < SLOT; i++) {
#ifdef __ANDROID__
        button(r, LEFT, row_y(i), 224, actions[i], selected == i, i != FOLDER);
#else
        button(r, LEFT, row_y(i), 224, actions[i], selected == i, 1);
#endif
        app_native_fit(hints[i], NATIVE_FONT_SMALL, width - LEFT * 2 - 240, line, sizeof line);
        label(r, LEFT + 240, row_y(i) + (ROW - 2) / 2 - 13, line, 0xbcc8d8);
    }
    label(r, LEFT, row_y(SLOT) - 20, "CHARACTER SLOTS", 0xffcf72);
    label(r, LEFT + 240, row_y(SLOT) - 20, "LAST SAVED   /   LOCAL TIME", 0xffcf72);
    for (int i = 0; i < 6; i++) {
        int y = row_y(SLOT + i);
        time_t t = (time_t)modified[i];
        struct tm *local = localtime(&t);
        snprintf(line, sizeof line, bytes[i] < 0 ? "Slot %d" : "Delete slot %d...", i + 1);
        button(r, LEFT, y, 224, line, selected == SLOT + i, bytes[i] >= 0);
        if (bytes[i] < 0) strcpy(line, "Empty");
        else if (!local || !strftime(line, sizeof line, "%Y-%m-%d    %H:%M", local)) strcpy(line, "Saved");
        label(r, LEFT + 240, y + (ROW - 2) / 2 - 13, line, bytes[i] < 0 ? 0x919bad : 0xe9edf6);
    }
    if (confirming) {
        label(r, LEFT, MESSAGE_Y - 2, selected == IMPORT ? "Replace local files with the saves in this ZIP?" : message, 0xffcd81);
        if (selected == IMPORT) {
            app_native_fit(message, NATIVE_FONT_SMALL, width - LEFT * 2, line, sizeof line);
            label(r, LEFT, MESSAGE_Y + 12, line, 0xe9edf6);
        }
        button(r, LEFT, ANSWER_Y, 128, "Yes (Y)", 0, 1);
        button(r, LEFT + 144, ANSWER_Y, 128, "Cancel (N)", 1, 1);
        label(r, LEFT, 446, "Backup and restart. Unsaved progress will be lost.", 0xffcd81);
    } else {
#ifdef __ANDROID__
        const char *p = message[0] ? message : "Deleting a slot makes a backup first.";
#else
        const char *p = picking ? "Choose a ZIP file..." : message[0] ? message :
            "Imports and deletions create a backup in userdata/backups.";
#endif
        for (int y = MESSAGE_Y; *p && y < 444; y += 18) {
            p = app_native_line(p, NATIVE_FONT_SMALL, width - 2 * LEFT - 150, line, sizeof line);
            label(r, LEFT, y, line, 0xd5dfec);
        }
    }
}
#endif
