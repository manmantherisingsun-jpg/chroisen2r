/* web entry of the exact-source port (host code, no matched source).

   The page (port/web/app.mjs) mounts the browser's storage at /data, writes the player's APK into memory and calls
   main with the port host's usual arguments. port/host/main.c is compiled with its main renamed to C2R_port_main,
   and the SDL3 backend with SDL_Delay and SDL_RenderPresent renamed to the two functions below: a browser tab has
   one thread, so the game loop hands control back after every frame and while it waits (Asyncify). */
#include "../shared/touch-host.h"
#include "app.h"
#include "../mods/input-host.h"
#include "../mods/port-mods.h"
#include <emscripten.h>
#include <string.h>

int C2R_port_main(int argc, char **argv);

void c2r_web_delay(Uint32 ms) { emscripten_sleep(ms); }
bool c2r_web_present(SDL_Renderer *renderer) {
    static bool started;
    bool ok = SDL_RenderPresent(renderer);
    if (!started) {
        started = true;
        /* A phone starts with the touch controls, not with keyboard hints until the first touch. */
        if (EM_ASM_INT({ return matchMedia('(pointer: coarse)').matches; })) port_input_activity(C2R_INPUT_TOUCH);
    }
    emscripten_sleep(0);
    return ok;
}

/* Emscripten's fsync waits for IndexedDB and would yield from inside the save code. The page's storage already
   copies every file when it is closed (autoPersist in app.mjs), so there is nothing to wait for here. */
int fsync(int fd) { return 0; }

EM_JS(void, web_share, (const char *path), {
    Module.shareFile(UTF8ToString(path));
})
void platform_share(const char *path) { web_share(path); }

static SDL_DialogFileCallback pickCallback;
static void *pickData;
EM_JS(void, web_pick, (void), {
    Module.pickFile();
})
void platform_pick(SDL_DialogFileCallback callback, void *userdata) {
    pickCallback = callback;
    pickData = userdata;
    web_pick();
}
/* The page calls this with the chosen file's path, or an empty string when the player cancelled. */
EMSCRIPTEN_KEEPALIVE void c2r_web_picked(const char *path) {
    const char *files[2] = {path && *path ? path : NULL, NULL};
    if (pickCallback) pickCallback(pickData, files, -1);
    pickCallback = NULL;
}

/* Ticks played so far, for tools/src/port-web-test.ts. */
extern unsigned long long port_ticks(void);
EMSCRIPTEN_KEEPALIVE double c2r_web_ticks(void) { return (double)port_ticks(); }

EM_JS(void, web_ended, (int code, int restart), {
    Module.gameEnded(code, restart);
})

int main(int argc, char **argv) {
    int code;
    if (argc > 1 && !strncmp(argv[1], "--app-", 6)) return C2R_port_main(argc, argv);
    SDL_SetHint(SDL_HINT_EMSCRIPTEN_ASYNCIFY, "0"); /* yield only where the two functions above do */
    touch_host_open();
    code = C2R_port_main(argc, argv);
    web_ended(code, app_restart_requested());
    return code;
}
