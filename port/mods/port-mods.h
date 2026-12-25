/* mod loader for the exact-source port (host code, not recovered). It hosts the public mod API
   (mods/api/chroisen2r_mod.h, version 4, the same API as 0.1.x) next to the matched game code, so the
   built-in mod.c files written for 0.1.x run unchanged. The hooks are host seams (the Java setTimer call,
   the finished framebuffer, polled original globals, original functions called between ticks), link-time
   wraps of original functions (draw-*.c, menu-*.c), and a few calls the game source makes only in the port
   build (#ifdef C2R_PORT: the port_game_* functions of game-*.c). The byte check compiles without C2R_PORT. */
#ifndef C2R_PORT_MODS_H
#define C2R_PORT_MODS_H
#include "../../mods/api/chroisen2r_mod.h"
#include <stdint.h>

/* Command-line options, parsed before port_mods_open. Returns how many argv entries it consumed (0 when the
   argument is not a mod option): --no-mods, --mods-dir DIR, --mod ID=0|1 or ID.SETTING=VALUE (this run only),
   --mod-store ID=0|1 or ID.SETTING=VALUE (written to mods.dat, the launcher's settings path). */
int port_mods_arg(int argc, char **argv, int at);

/* Read the manifests (DIR/<id>/mod.txt), the save folder's mods.dat (same format as 0.1.x),
   apply --mod overrides in memory, then initialize every linked native built-in. With --no-mods, or when
   no mod ends up enabled, every hook below is a no-op that returns its input unchanged. */
void port_mods_open(const char *saveDir, int verbose);

/* 1 when at least one mod is enabled. */
int port_mods_active(void);

/* 1 once port_mods_open ran without --no-mods, even with every mod off (the SYSTEM tab's Mods button). */
int port_mods_loader_on(void);

/* Java setTimer: the period TimerCB asked for. Returns the period to schedule ("game_tick_period_ms"). */
int port_mods_timer(int period);

/* After each timerCallbackN: "tick" and "frame", plus the polled "map_changed" and "level_up" events.
   now_ms is the host clock the game also reads. */
void port_mods_after_tick(uint64_t now_ms);

/* Game input seam (port_event): the attack key (keypad -5) and the attack HUD button feed "attack_input". */
void port_mods_input(int event, int x, int y);

/* After each game input event (port_event): "hotbar_switch_animation" (quick_hotbar), so a skill pressed right after
   the page button already sees the new page. */
void port_mods_after_event(void);

/* Before each timerCallbackN: "attack_repeat" (turbo_attack). When a mod asks for a repeat in an idle field,
   inject(2, -5, 0) delivers one more attack key-down, the event Android key repeat sends. */
void port_mods_before_tick(void (*inject)(int event, int x, int y));

/* Finished frame ("present"). Returns 1 and fills out, outWidth and outHeight (a buffer owned by the loader, valid until the
   next call) when a mod produced a different image; *linear reports the mod's smoothing request. */
int port_mods_present(const uint16_t *pixels, int width, int height, int targetWidth, int targetHeight,
                      const uint16_t **out, int *outWidth, int *outHeight, int *linear);

/* Generic dispatch, for host seams. */
void port_mods_event(const char *name, void *payload);
int port_mods_filter_int(const char *name, int value, int count, const int *extra);

/* Run one script built-in (lua-mods.c): <mods-dir>/<id>/main.lua against its API table. 0 on success. */
int port_lua_mod(const C2rModApi *api, const char *path);

/* Implemented by game.c (original globals and functions). */
typedef struct PortGameState {
    int menu;          /* GetMenuStateVal(0) */
    int speed;         /* MyOption game speed 0..6 */
    int frameDelay;    /* FrameDelay */
    int loaded;        /* a character is in the world */
    int ended;         /* no event script running */
    int popup;         /* a popup or formal message is open */
    int fading;        /* screen fade in progress */
    int blocked;       /* network request pending */
    int dungeon;       /* inside a dungeon */
    int map;           /* current map id */
    int level;         /* player level */
    unsigned quests;   /* not filled in: "quest_rewarded" comes from port_game_rewarded (game-chro.c) */
} PortGameState;
void port_game_state(PortGameState *state);
void port_game_try_pickup(unsigned range);
void port_game_hotbar(void);
int port_game_save(void);
void port_game_notice(const char *text, unsigned color);
void port_game_message(const char *text);
int port_game_add_chro(int amount);
#endif
