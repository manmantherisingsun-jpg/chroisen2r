/* the in-game menu over the exact-source port's window, with the pages 0.1.33 drew over its game screen
   (Mods, the controls help, the changelog). Host code; the game is paused while it is open and
   nothing is drawn or read while it is closed, so a closed menu leaves every frame and input as before.

     the game's own SYSTEM tab opens it on Mods (its 8th button, as in 0.1.32: port/mods/menu-system.c);
     F10 does the same. F4 opens it on Saves, also at the title; Esc closes it. Tabs: Mods, Controls, News,
     Quest Recovery, Saves.
     Mods: Up/Down pick a row, Left/Right/Enter change it, the mouse clicks rows; settings apply at once, ON/OFF at
     the next start (mods are initialized at start), both stored in mods.dat through the loader (port-mods.c).

   The backend (SDL3, or SDL2 on Android) calls three functions: app_overlay_event for each window event (1 = consumed),
   app_overlay_active to skip the game tick, app_overlay_draw after the game frame. */
#ifndef C2R_PORT_APP_OVERLAY_H
#define C2R_PORT_APP_OVERLAY_H
/* event: SDL_Event *, renderer: SDL_Renderer * (void * keeps SDL out of this header). */
int app_overlay_event(const void *event);
int app_overlay_active(void);
void app_overlay_draw(void *renderer);
/* Tests: use this saves folder instead of the game's (getDocumentFolder). */
void app_overlay_saves(const char *dir);
/* Opens the menu on a tab (0 Mods, 1 Controls, 2 News, 3 Quest Recovery, 4 Saves) or closes it (-1).
   Quest Recovery (port/mods/game-recovery.h): opening the tab calls port_game_recovery_review once; Yes is
   enabled only when it returned 1 and calls port_game_recovery_confirm; No, leaving the tab or closing the menu
   calls port_game_recovery_cancel. The game stays paused throughout. */
void app_overlay_show(int tab);
#endif
