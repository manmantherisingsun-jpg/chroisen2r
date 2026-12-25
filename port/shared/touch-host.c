/* touch input and the Saves page's files for the SDL3 backend on touch platforms (web, iOS). Host code.

   Touch follows the original GameView.onTouchEvent, as port/android/jni/android-main.c does for SDL2: every finger
   that goes down is a press (event 23), every finger that goes up a release (24), and only the first finger's moves
   are forwarded (25), so a thumb can hold the d-pad while the other attacks. A mouse is left alone.

   The builds compile port/app/app-saves.c with four calls renamed to the C2R_touch_* functions below: exports are
   handed to the platform after they are written, and the platform's own picker replaces SDL's missing one. */
#include "touch-host.h"
#include "app.h"
#include "../mods/input-host.h"
#include "../mods/port-mods.h"
#include <stdio.h>
#include <string.h>

enum { MAX_FINGERS = 10 };
static SDL_FingerID fingers[MAX_FINGERS];
static int nfingers;

static SDL_Window *game_window(SDL_WindowID id) {
    SDL_Window *window = id ? SDL_GetWindowFromID(id) : NULL, **all;
    if (window || !(all = SDL_GetWindows(NULL))) return window;
    window = all[0];
    SDL_free(all);
    return window;
}

static void finger_to_mouse(SDL_Event *event, Uint32 type) {
    SDL_TouchFingerEvent finger = event->tfinger;
    SDL_Window *window = game_window(finger.windowID);
    int w = 0, h = 0;
    if (window) SDL_GetWindowSize(window, &w, &h);
    SDL_zerop(event);
    event->type = type;
    event->common.timestamp = finger.timestamp;
    if (type == SDL_EVENT_MOUSE_MOTION) {
        event->motion.windowID = window ? SDL_GetWindowID(window) : 0;
        event->motion.which = SDL_TOUCH_MOUSEID;
        event->motion.state = SDL_BUTTON_LMASK;
        event->motion.x = finger.x * (float)w, event->motion.y = finger.y * (float)h;
    } else {
        event->button.windowID = window ? SDL_GetWindowID(window) : 0;
        event->button.which = SDL_TOUCH_MOUSEID;
        event->button.button = SDL_BUTTON_LEFT;
        event->button.down = type == SDL_EVENT_MOUSE_BUTTON_DOWN;
        event->button.clicks = 1;
        event->button.x = finger.x * (float)w, event->button.y = finger.y * (float)h;
    }
}

static bool SDLCALL input_filter(void *unused, SDL_Event *event) {
    int i;
    if (event->type != SDL_EVENT_FINGER_DOWN && event->type != SDL_EVENT_FINGER_UP &&
        event->type != SDL_EVENT_FINGER_MOTION && event->type != SDL_EVENT_FINGER_CANCELED) return true;
    if (event->tfinger.touchID == SDL_MOUSE_TOUCHID) return false;
    for (i = 0; i < nfingers && fingers[i] != event->tfinger.fingerID; i++) {}
    if (event->type == SDL_EVENT_FINGER_DOWN) {
        if (i == nfingers && nfingers < MAX_FINGERS) fingers[nfingers++] = event->tfinger.fingerID;
        port_input_activity(C2R_INPUT_TOUCH); /* the backend no longer sees the finger */
        finger_to_mouse(event, SDL_EVENT_MOUSE_BUTTON_DOWN);
    } else if (event->type == SDL_EVENT_FINGER_MOTION) {
        if (i || !nfingers) return false;
        finger_to_mouse(event, SDL_EVENT_MOUSE_MOTION);
    } else {
        if (i < nfingers) {
            nfingers--;
            memmove(&fingers[i], &fingers[i + 1], (size_t)(nfingers - i) * sizeof *fingers);
        }
        finger_to_mouse(event, SDL_EVENT_MOUSE_BUTTON_UP);
    }
    return true;
}

void touch_host_open(void) {
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "0");
    SDL_InitSubSystem(SDL_INIT_EVENTS);
    SDL_SetEventFilter(input_filter, NULL);
}

/* ---- turbo_attack with two thumbs (port/mods/hooks.c; same rule as android-main.c) ----------------------- */
extern signed char GetTouchAreaEx(int x, int y);
extern int port_mods_running(const char *id);

static int finger_on_attack(void) {
    SDL_Window *window = game_window(0);
    SDL_Renderer *renderer = window ? SDL_GetRenderer(window) : NULL;
    SDL_TouchID *devices;
    int w, h, ndevices = 0, hit = 0;
    if (!renderer || !(devices = SDL_GetTouchDevices(&ndevices))) return 0;
    SDL_GetWindowSize(window, &w, &h);
    for (int i = 0; i < ndevices && !hit; i++) {
        int n = 0;
        SDL_Finger **live = SDL_GetTouchFingers(devices[i], &n);
        for (int j = 0; live && j < n && !hit; j++) {
            float x, y;
            SDL_RenderCoordinatesFromWindow(renderer, live[j]->x * (float)w, live[j]->y * (float)h, &x, &y);
            hit = GetTouchAreaEx((int)x, (int)y) == 1;
        }
        SDL_free(live);
    }
    SDL_free(devices);
    return hit;
}

int android_attack_held(void) {
    if (!SDL_WasInit(SDL_INIT_VIDEO)) return 1; /* scripts use their own press and release */
    if (finger_on_attack()) return 1;
    C2rAttackInput up = {.path = C2R_INPUT_TOUCH};
    port_mods_event("attack_input", &up);
    return 0;
}

void android_attack_input(int event, int x, int y) {
    if (!port_mods_running("turbo_attack")) return;
    C2rAttackInput input = {.path = C2R_INPUT_TOUCH};
    if (event == 23) {
        PortGameState state;
        port_game_state(&state);
        if (state.menu != 2 || state.blocked || state.popup || !state.ended || state.fading ||
            GetTouchAreaEx(x, y) != 1) return;
        input.down = 1;
    } else if (SDL_WasInit(SDL_INIT_VIDEO)) {
        android_attack_held();
        return;
    } else if (event == 25 && GetTouchAreaEx(x, y) == 1) return;
    port_mods_event("attack_input", &input);
}

/* ---- the in-game Saves page (port/app/app-saves.c) ------------------------------------------------------- */
int C2R_touch_export_saves(const char *dataDir, const char *version, char *path, size_t pathSize, char *msg, size_t size) {
    int ok = app_export_saves(dataDir, version, path, pathSize, msg, size);
    if (ok) platform_share(path);
    return ok;
}
int C2R_touch_crash_report(const char *dataDir, const char *version, char *path, size_t pathSize, char *msg, size_t size) {
    int ok = app_crash_report(dataDir, version, path, pathSize, msg, size);
    if (ok) platform_share(path);
    return ok;
}
void SDLCALL C2R_touch_open_dialog(SDL_DialogFileCallback callback, void *userdata, SDL_Window *window,
                                   const SDL_DialogFileFilter *filters, int nfilters, const char *folder, bool many) {
    platform_pick(callback, userdata);
}
bool SDLCALL C2R_touch_open_folder(const char *url) {
    return SDL_SetError("Use Export saves ZIP instead.");
}
