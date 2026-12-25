/* presentation backends (SDL2 or SDL3 window/audio/input, or headless). Host code.
   C2R_HOST_SDL is 0 (headless only), 2 (backend-sdl.c) or 3 (backend-sdl3.c), set by tools/src/port-build.ts. */
#ifndef C2R_PORT_BACKEND_H
#define C2R_PORT_BACKEND_H
#ifndef C2R_HOST_SDL
#define C2R_HOST_SDL 0
#endif
/* Provided by main.c. */
void port_tick(void);
void port_event(int event, int x, int y);
int port_back(void);
const unsigned short *port_framebuffer(void);
int port_timer_delay(void);
/* The frame to show after the "present" mods (port/mods): 1 with a mod's image (pixels, size and its
   smoothing request), 0 to show port_framebuffer() as usual. target is the window's size in pixels. */
int port_present(const unsigned short **pixels, int *width, int *height, int *linear, int targetWidth, int targetHeight);
/* --sdl-shot FILE: the SDL backends save the renderer's last frame there (BMP) when --ticks ends the loop. */
extern const char *backend_shot_path;
/* --sdl-no-input: unattended runs; the window does not take focus and input events are counted, not used. */
extern int backend_no_input;
/* Window, key and sound settings, from --window/--fullscreen/--scale-mode/--bindings/--volume (host-settings.c). */
enum { SCALE_LETTERBOX, SCALE_INTEGER, SCALE_STRETCH };
enum { BIND_UP, BIND_DOWN, BIND_LEFT, BIND_RIGHT, BIND_ATTACK, BIND_BACK, BIND_ACTIONS };
enum { BIND_KEYS = 4 };
typedef struct {
    int windowW, windowH, fullscreen, scaleMode, linear, music, effects; /* volumes 0-100 */
    const char *bindings;                                                /* --bindings FILE or NULL */
} HostSettings;
extern HostSettings hostSettings;
/* main.c's argument loop: 1 when argv[*i] (and its value) was a settings flag, 0 when not one, -1 on a bad value. */
int host_settings_arg(int argc, char **argv, int *i);
/* Key names per action (SDL key names; empty = unused): the defaults, replaced per action by the file's lines.
   0 (with a message) when the file cannot be read or has a bad line. */
int host_bindings(const char *path, char names[BIND_ACTIONS][BIND_KEYS][32]);
/* Provided by the backend. */
/* width 0 = choose from the window (viewport.h); returns the canvas width, 0 when no window opened. */
int backend_open(int width, int height, const char *apk);
void backend_loop(int maxTicks);
/* --sdl-script: run `count` real-time ticks in the window (0 when the window was closed), queue a synthetic
   input event through SDL (23 press / 24 release / 25 drag at game coordinates, 2/3 keypad key down/up with
   the code in x, -1 the Back key), arm the readback for the next frame, and shut the window down. */
int backend_run(int count);
void backend_inject(int event, int x, int y);
void backend_shot_next(void);
void backend_close(void);
/* name NULL stops playback. */
void backend_sound(const char *name, int a, int b);
#endif
