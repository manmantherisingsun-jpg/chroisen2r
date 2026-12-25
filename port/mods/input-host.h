/* input host for the exact-source port (host code, not recovered). It gives the three input mods
   their hooks: keyboard_shortcuts (host keys and keyboard.cfg), controller_support
   (SDL gamepads through the controller-bindings policy that 0.1.x used) and adaptive_controls (input activity,
   binding hints and the movement-pad mask). Every game action goes through the original input entry points
   (handleCletEventN key codes, TouchBackBtnN), between two ticks. With the three mods off every function here
   returns its input untouched, so the game gets the same input as without the input host. */
#ifndef C2R_PORT_INPUT_HOST_H
#define C2R_PORT_INPUT_HOST_H
#include "../../mods/api/chroisen2r_mod.h"
#include <stddef.h>
#include <stdint.h>

/* A physical key from an SDL backend, by SDL key name ("A", "1", "Tab", "F1", "Return", ...). Returns 1 when the
   input host used it. Otherwise the backend handles the key with its own bindings, using `out` (keyboard.cfg
   translation; an empty string drops the key). down 1/0, repeat 1 for OS key repeat, ctrl 1 with Ctrl held. */
int port_input_key(const char *name, int down, int repeat, int ctrl, char *out, size_t size);

/* The host's own handling of a key that no mod used (the port's default bindings), for scripts and the pad:
   arrows/WASD walk, Z/Return/Space attack (-5), Escape/Backspace the Android Back button. */
void port_input_vanilla(const char *name, int down);

/* A pointer event (23 press, 24 release, 25 drag, game pixels) from the backend. Returns 1 when the pause or
   controls screen took it (the controls screen's [ Back ] corner closes it); the game never sees those. */
int port_input_pointer(int event, int x, int y);

/* 1 while the pause or controls screen is up: the game is frozen (port_tick does nothing). */
int port_input_frozen(void);
/* a bound key's keypad event (2 down, 3 up; code -1..-5) before the backend's port_event. Returns 1 when the
   input host held it back (the title's LOAD GAME hold, port/mods/menu-title.c port_menu_title_key). */
int port_input_game_key(int event, int code);
/* Top of port_tick: delivers one queued host key code to the game (KeyProc takes one key-down per frame) and
   returns port_input_frozen(). */
int port_input_tick(void);
/* 1 after Ctrl+Q (keyboard_shortcuts). */
int port_input_quit(void);
/* The presented frame: `frame` itself, or a copy with the pause/controls screen or the adaptive_controls hints
   drawn on it. The game's framebuffer is never written. */
const uint16_t *port_input_compose(const uint16_t *frame, int width, int height);

/* Gamepads (controller_support). port_input_pad_enabled: open SDL gamepads only when 1. The backend polls the
   pad every loop and passes the raw state: buttons as bits in this order (a b x y lb rb lt rt l3 r3 start
   select; the triggers as axes), dpad bits 1 up 2 right 4 down 8 left, the left stick, the trigger axes, now in
   ms and the controller family (0 unknown, 1 Xbox, 2 PlayStation, 3 Nintendo). */
int port_input_pad_enabled(void);
void port_input_pad_update(unsigned buttons, unsigned dpad, int leftX, int leftY, int leftTrigger, int rightTrigger,
                           uint64_t now, unsigned family);
void port_input_pad_reset(void);
/* 1 while a pad button bound to Attack is held, on whatever button controller.cfg puts it. */
int port_input_pad_attack_held(void);

/* An SDL backend opened its window (1): the sdlkey / sdlpad script commands are available. */
void port_input_backend(int open);

/* adaptive_controls activity: C2R_INPUT_TOUCH (a real finger, never the mouse), C2R_INPUT_KEYBOARD, C2R_INPUT_CONTROLLER. */
void port_input_activity(int path);

/* c2r_input_actions from port-mods.c: the keyboard schema a mod publishes (keyboard_shortcuts). */
int port_input_actions(const char *device, const C2rInputAction *actions, size_t count);

/* Replay script commands (main.c run_script): hostkey NAME [ctrl], hostkeydown NAME, hostkeyup NAME,
   pad BUTTON [TICKS], padheld BUTTON 0|1, padaxis X Y, touchactivity, inputstate, inputshot NAME; with an SDL
   window (--sdl-script) also sdlkey KEYCODE [ctrl] and sdlpad SDL_GAMEPAD_BUTTON [TICKS], which go through the
   SDL backend's own event path. Returns 1 when handled. */
int port_input_script(const char *line);

/* DrawUI's GetDpadFuncVal, renamed in DrawUI's unit only by the port build (tools/src/port-build.ts): the original
   value, with the movement pad bits cleared while adaptive_controls hides the pad (filter "hud_mask"). */
int C2R_GetDpadFuncValHud(int menu);
#endif
