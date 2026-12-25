#ifndef C2R_PORT_GAME_RECOVERY_H
#define C2R_PORT_GAME_RECOVERY_H
#include <stddef.h>
/* The in-game menu's Quest Recovery tab (port/app/app-overlay.c) calls review once when it opens, then
   confirm only on Yes, and cancel when the tab or the menu is left. Review and confirm return 1 on success
   and fill the caller's display line. */
int port_game_recovery_review(char *message, size_t size);
int port_game_recovery_confirm(char *message, size_t size);
void port_game_recovery_cancel(void);
#endif
