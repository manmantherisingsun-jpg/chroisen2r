/* touch and file glue between the port host (SDL3 backend, in-game menu) and a touch platform. */
#ifndef C2R_TOUCH_HOST_H
#define C2R_TOUCH_HOST_H
#include <SDL3/SDL.h>
/* Fingers become the left-button mouse events port/host/backend-sdl3.c already maps (touch-host.c). Call before
   the game's main; needs SDL's events subsystem. */
void touch_host_open(void);

/* Provided by the platform (port/web/web-main.c, port/ios/ios-main.m). */
/* Offer a finished file (a save or crash ZIP inside the app's own folder) to the player. */
void platform_share(const char *path);
/* Ask for one file and answer like SDL_ShowOpenFileDialog, which neither platform has. */
void platform_pick(SDL_DialogFileCallback callback, void *userdata);
#endif
