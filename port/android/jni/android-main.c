/* Android entry for the exact-source port. Host code, not recovered.

   SDLActivity (SDL2's Java layer) loads libSDL2.so and libmain.so and calls SDL_main on its native thread with
   the arguments ExactActivity.getArguments() returns:
     --log FILE --apk APK --saves DIR --out DIR [host options...]
   --log is handled here (stdout/stderr go to logcat tag C2R_exact and to FILE); the rest goes unchanged to the
   port host's main (port/host/main.c, compiled as C2R_port_main), which runs the matched source behind its fake
   JavaVM/JNIEnv with the SDL2 backend (port/host/backend-sdl.c). Android's Back key arrives as
   SDLK_AC_BACK; an event filter turns it into the Escape key the backend sends to TouchBackBtnN.

   Touch follows the original GameView.onTouchEvent (classes.dex of the 1.0.6 APK; its packed switch over
   getAction() & 0xff): ACTION_DOWN and ACTION_POINTER_DOWN send event 23 with that finger's position,
   ACTION_UP, ACTION_POINTER_UP and ACTION_CANCEL send 24, ACTION_MOVE sends 25 for pointer index 0 only.
   So a second finger (attack while the first holds the d-pad) is a press of its own. SDL's one-finger
   mouse emulation is turned off and the filter rewrites each finger event into the left-button mouse event
   the backend already turns into 23/24/25; the renderer's logical-size watch then maps it to 800x480.
   Not reproduced: the original's ~1 game-pixel move threshold, and its pointer-id-as-index quirk on moves. */
#include <SDL2/SDL.h>
#include <SDL2/SDL_system.h>
#include <android/log.h>
#include <jni.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "app.h"
#include "launcher.h"
#include "../../mods/port-mods.h"
#define C2R_PORT 1
#include "../../../decomp/include/frame-buffer.h"

int C2R_port_main(int argc, char **argv);
int C2R_port_back_host(void); /* port/host/main.c's port_back, renamed by the CMake compile definitions */

/* The original 200% interpolation and full-screen alpha fill read the next
   RGB565 pixel even at the end of the buffer (DrawImageScale_MyInterpolation in
   decomp/module-24/color-change0.c and WINE_DrawHorLine in decomp/module-25/wine-sin.c). Bionic can place a guard page exactly there. The
   allocator uses its arguments only for capacity, keeping display dimensions
   in the descriptor. Reserve a spare row and define that last sample as black. */
extern FrameBuffer *__real_MC_grpCreateOffScreenFrameBuffer(int width, int height);
FrameBuffer *__wrap_MC_grpCreateOffScreenFrameBuffer(int width, int height) {
    FrameBuffer *buffer = __real_MC_grpCreateOffScreenFrameBuffer(width, height + 1);
    buffer->pixels[width * height] = 0;
    return buffer;
}

/* Back: the original Chroisen2Activity.onKeyDown(KEYCODE_BACK) called TouchBackBtn() and, when the game did
   not use the key (0), asked whether to quit (YES -> ExitGame). The backend calls port_back(); this wrapper
   adds that question through ExactActivity.confirmQuit() (real JNI, SDL's activity; not the game's fake env). */
int port_back(void) {
    int used = C2R_port_back_host();
    JNIEnv *env;
    jobject activity;
    jclass type;
    jmethodID method;
    if (used) return used;
    env = (JNIEnv *)SDL_AndroidGetJNIEnv();
    activity = env ? (jobject)SDL_AndroidGetActivity() : NULL;
    if (!activity) return used;
    type = (*env)->GetObjectClass(env, activity);
    method = (*env)->GetMethodID(env, type, "confirmQuit", "()V");
    if (method) (*env)->CallVoidMethod(env, activity, method);
    if ((*env)->ExceptionCheck(env)) (*env)->ExceptionClear(env);
    (*env)->DeleteLocalRef(env, type);
    (*env)->DeleteLocalRef(env, activity);
    return used;
}

#if !defined(__arm__)
/* Five matched units call the ARM EABI division helpers by name (port/host/android-runtime.c on Linux). */
int __aeabi_idiv(int a, int b) { return a / b; }
unsigned __aeabi_uidiv(unsigned a, unsigned b) { return a / b; }
#endif

static FILE *logFile;
static int logPipe[2];

static void *log_thread(void *unused) {
    char line[2048];
    FILE *in = fdopen(logPipe[0], "r");
    (void)unused;
    while (in && fgets(line, sizeof line, in)) {
        __android_log_write(ANDROID_LOG_INFO, "C2R_exact", line);
        if (logFile) fputs(line, logFile), fflush(logFile);
    }
    return NULL;
}

static void capture_output(const char *path) {
    pthread_t thread;
    if (path) logFile = fopen(path, "w");
    if (pipe(logPipe)) return;
    setvbuf(stdout, NULL, _IOLBF, 0);
    setvbuf(stderr, NULL, _IOLBF, 0);
    dup2(logPipe[1], 1);
    dup2(logPipe[1], 2);
    pthread_create(&thread, NULL, log_thread, NULL);
    pthread_detach(thread);
}

/* Fingers down, in press order: index 0 is the pointer whose moves the original forwarded. */
enum { MAX_FINGERS = 10 };
static SDL_FingerID fingers[MAX_FINGERS];
static int nfingers;

/* A second finger can hold attack while the first steers. Recheck the live
   fingers before repeating, even if an UP was lost on a focus change.
   Virtual-clock scripts use their explicit edges. */
extern signed char GetTouchAreaEx(int x, int y);
extern int port_mods_running(const char *id);

static int finger_on_attack(SDL_Window *window) {
    SDL_Renderer *renderer = SDL_GetRenderer(window);
    int w, h;
    if (!renderer) return 0;
    SDL_GetWindowSize(window, &w, &h);
    for (int i = 0; i < SDL_GetNumTouchDevices(); i++) {
        SDL_TouchID id = SDL_GetTouchDevice(i);
        for (int j = 0; j < SDL_GetNumTouchFingers(id); j++) {
            const SDL_Finger *finger = SDL_GetTouchFinger(id, j);
            float x, y;
            if (!finger) continue;
            SDL_RenderWindowToLogical(renderer, (int)(finger->x * w), (int)(finger->y * h), &x, &y);
            if (GetTouchAreaEx((int)x, (int)y) == 1) return 1;
        }
    }
    return 0;
}

int android_attack_held(void) {
    if (!SDL_WasInit(SDL_INIT_VIDEO)) return 1;
    SDL_Window *window = SDL_GetKeyboardFocus();
    if (window && finger_on_attack(window)) return 1;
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

static void finger_to_mouse(SDL_Event *event, Uint32 type) {
    SDL_TouchFingerEvent finger = event->tfinger;
    SDL_Window *window = finger.windowID ? SDL_GetWindowFromID(finger.windowID) : NULL;
    int w = 0, h = 0, x, y;
    Uint32 id;
    for (id = 1; !window && id < 8; id++) window = SDL_GetWindowFromID(id);
    if (window) SDL_GetWindowSize(window, &w, &h);
    x = (int)(finger.x * (float)w);
    y = (int)(finger.y * (float)h);
    SDL_zerop(event);
    event->type = type;
    if (type == SDL_MOUSEMOTION) {
        event->motion.timestamp = finger.timestamp;
        event->motion.windowID = window ? SDL_GetWindowID(window) : 0;
        event->motion.which = SDL_TOUCH_MOUSEID;
        event->motion.state = SDL_BUTTON_LMASK;
        event->motion.x = x, event->motion.y = y;
    } else {
        event->button.timestamp = finger.timestamp;
        event->button.windowID = window ? SDL_GetWindowID(window) : 0;
        event->button.which = SDL_TOUCH_MOUSEID;
        event->button.button = SDL_BUTTON_LEFT;
        event->button.state = type == SDL_MOUSEBUTTONDOWN ? SDL_PRESSED : SDL_RELEASED;
        event->button.clicks = 1;
        event->button.x = x, event->button.y = y;
    }
}

static int SDLCALL input_filter(void *unused, SDL_Event *event) {
    int i;
    (void)unused;
    /* Back (SDLK_AC_BACK with SDL_HINT_ANDROID_TRAP_BACK_BUTTON) -> Escape, which the backend maps to port_back(). */
    if ((event->type == SDL_KEYDOWN || event->type == SDL_KEYUP) && event->key.keysym.sym == SDLK_AC_BACK) {
        event->key.keysym.sym = SDLK_ESCAPE;
        event->key.keysym.scancode = SDL_SCANCODE_ESCAPE;
        return 1;
    }
    if (event->type != SDL_FINGERDOWN && event->type != SDL_FINGERUP && event->type != SDL_FINGERMOTION) return 1;
    if (event->tfinger.touchId == SDL_MOUSE_TOUCHID) return 0;
    for (i = 0; i < nfingers && fingers[i] != event->tfinger.fingerId; i++) {}
    if (event->type == SDL_FINGERDOWN) {
        if (i == nfingers && nfingers < MAX_FINGERS) fingers[nfingers++] = event->tfinger.fingerId;
        finger_to_mouse(event, SDL_MOUSEBUTTONDOWN);
    } else if (event->type == SDL_FINGERUP) {
        if (i < nfingers) memmove(&fingers[i], &fingers[i + 1], (size_t)(nfingers - i - 1) * sizeof *fingers), nfingers--;
        finger_to_mouse(event, SDL_MOUSEBUTTONUP);
    } else {
        if (i != 0 || !nfingers) return 0;
        finger_to_mouse(event, SDL_MOUSEMOTION);
    }
    return 1;
}

static void restart_game(void) {
    JNIEnv *env = (JNIEnv *)SDL_AndroidGetJNIEnv();
    jobject activity = env ? (jobject)SDL_AndroidGetActivity() : NULL;
    jclass type;
    jmethodID method;
    if (!activity) return;
    type = (*env)->GetObjectClass(env, activity);
    method = (*env)->GetMethodID(env, type, "restartGame", "()V");
    if (method) (*env)->CallVoidMethod(env, activity, method);
    if ((*env)->ExceptionCheck(env)) (*env)->ExceptionClear(env);
    (*env)->DeleteLocalRef(env, type);
    (*env)->DeleteLocalRef(env, activity);
}

/* right after a restart the old process can still be on its way out while holding the lock, so give
   it a moment (up to 3 s) before calling it "in use". A real second copy still gets the error. */
static int lock_profile(const char *dataDir, char *note, size_t size) {
    int lock, tries;
    for (tries = 0; (lock = launcher_lock_profile(dataDir, note, size)) < 0 && tries < 30; tries++) usleep(100000);
    return lock;
}

int main(int argc, char *argv[]) {
    char *args[64];
    int i, n = 0, lock = -1, replay = 0;
    const char *log = NULL, *saves = NULL;
    for (i = 0; i < argc && n < 63; i++) {
        if (i > 0 && !strcmp(argv[i], "--log") && i + 1 < argc) log = argv[++i];
        else {
            if (!strcmp(argv[i], "--saves") && i + 1 < argc) saves = argv[i + 1];
            /* the in-game menu's Mods tab lists the same manifests (port/app/app-mods.c app_mods_dir). */
            if (!strcmp(argv[i], "--mods-dir") && i + 1 < argc) setenv("C2R_MODS_DIR", argv[i + 1], 1);
            if (!strcmp(argv[i], "--script")) replay = 1;
            args[n++] = argv[i];
        }
    }
    args[n] = NULL;
    capture_output(log);
    if (saves) {
        char path[4096], note[256];
        if (!replay && strlen(saves) > 6 && !strcmp(saves + strlen(saves) - 6, "/saves")) {
            snprintf(path, sizeof path, "%.*s", (int)strlen(saves) - 6, saves);
            lock = lock_profile(path, note, sizeof note);
            if (lock < 0) return fprintf(stderr, "%s\n", note), 1;
        }
        /* Opt-in camera/mod trace for phone debugging: create files/c2r-trace (run-as touch) and the scope changes
           land in logs/exact.log. */
        snprintf(path, sizeof path, "%s/../c2r-trace", saves);
        if (!access(path, F_OK)) setenv("C2R_MODS_TRACE", "1", 1);
        snprintf(path, sizeof path, "%s/option.dat", saves);
        if (access(path, F_OK) && !app_map_options(saves, saves, note, sizeof note))
            fprintf(stderr, "Settings migration: %s\n", note);
    }
    fprintf(stderr, "chroisen2r exact-source port, %d host arguments\n", n - 1);
    SDL_SetHint(SDL_HINT_ANDROID_TRAP_BACK_BUTTON, "1");
    SDL_SetHint(SDL_HINT_ORIENTATIONS, "LandscapeLeft LandscapeRight");
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
    SDL_SetHint(SDL_HINT_TOUCH_MOUSE_EVENTS, "0");
    SDL_SetHint(SDL_HINT_MOUSE_TOUCH_EVENTS, "0");
    SDL_InitSubSystem(SDL_INIT_EVENTS);
    SDL_SetEventFilter(input_filter, NULL);
    i = C2R_port_main(n, args);
    if (lock >= 0) close(lock);
    fprintf(stderr, "port host returned %d\n", i);
    /* a slot delete asked for a restart (android-menu.c app_request_restart). The lock is already let
       go; ExactActivity.restartGame opens the restart screen, which waits for this process to end and then opens
       the launcher fresh, like the desktop's restart. */
    if (app_restart_requested()) restart_game();
    return i;
}
