/* The in-game menu's Saves tab runs between game ticks, including while waiting for the native picker. */
#ifndef C2R_APP_SAVES_H
#define C2R_APP_SAVES_H
#include "app-sdl.h"
void app_saves_open(const char *saves);
int app_saves_event(const SDL_Event *event);
void app_saves_draw(SDL_Renderer *renderer, int width);
void app_saves_crash_report(void); /* the title's held CONTINUE */
#endif
