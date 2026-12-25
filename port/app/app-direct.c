/* Desktop startup. Keep the original invocation for a clean reset after a save change:
   the game and mods cache profile state in globals that survive a menu transition. */
#if C2R_HOST_SDL == 3
#include "app.h"
#include "import.h"
#include "launcher.h"
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

static char **originalArgs;
static int profileLock = -1, restart;

static int startup_error(const char *message) {
    fprintf(stderr, "Chroisen2R: %s\n", message);
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Chroisen2R", message, NULL);
    return 0;
}


int app_prepare_game(int *argc, char ***argv) {
    originalArgs = *argv;
    return 1;
}

void app_request_restart(void) {
    SDL_Event quit = {.type = SDL_EVENT_QUIT};
    restart = 1;
    SDL_PushEvent(&quit);
}

int app_restart_requested(void) { return restart; }

int app_restart_game(void) {
    const char *self = launcher_self(originalArgs[0]);
    if (profileLock >= 0) close(profileLock);
#ifdef _WIN32
    originalArgs[0] = (char *)self;
    SDL_Process *child = SDL_CreateProcess((const char *const *)originalArgs, false);
    if (child) {
        SDL_DestroyProcess(child);
        return 0;
    }
#else
    /* Keep the AppImage mount and the launcher parent's wait alive. */
    execv(self, originalArgs);
#endif
    startup_error("Saves changed. Please start Chroisen2R again to load them.");
    return 1;
}
#endif
