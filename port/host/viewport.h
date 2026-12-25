/* the game canvas width, chosen once at start. Host code.

   The original took its canvas from Java (startCletN(..., W << 16 | H, 0) -> m_ScreenBufferWidth/Height) and
   draws at any width. Like 0.1.32, the port keeps the 480-pixel height and follows the screen aspect:
   port_viewport_width rounds, makes the width even and never a multiple of three (the original 150%
   scaler reads one sample past the row), and clamps it to 640..1280 (4:3 up to 8:3; wider screens letterbox).
   The rule is applied to the window (desktop) or the full-screen surface (Android) at start.
   Headless runs, scripts, the test API and replays stay at 800 unless --width says otherwise. */
#ifndef C2R_PORT_VIEWPORT_H
#define C2R_PORT_VIEWPORT_H

enum { PORT_HEIGHT = 480, PORT_DEFAULT_WIDTH = 800, PORT_MIN_WIDTH = 640, PORT_MAX_WIDTH = 1280 };
/* --width N accepts the range 0.1.32 used on Android (from the real display metrics: 480..2048, even, never a
   multiple of 3); ExactActivity passes that width. */
enum { PORT_ARG_MIN_WIDTH = 480, PORT_ARG_MAX_WIDTH = 2048 };

/* The canvas width for a window of this size, at the fixed 480 height; 0 for an unknown window size. */
static inline int port_viewport_width(int windowWidth, int windowHeight) {
    int width;
    if (windowWidth <= 0 || windowHeight <= 0) return 0;
    width = (int)(((long long)PORT_HEIGHT * windowWidth * 2 + windowHeight) / (2LL * windowHeight));
    width = (width + 1) & ~1;
    if (width % 3 == 0) width += 2;
    if (width < PORT_MIN_WIDTH) width = PORT_MIN_WIDTH;
    if (width > PORT_MAX_WIDTH) width = PORT_MAX_WIDTH;
    return width;
}

/* A width the rules can produce (for --width N). */
static inline int port_viewport_valid(int width) {
    return width >= PORT_ARG_MIN_WIDTH && width <= PORT_ARG_MAX_WIDTH && !(width & 1) && width % 3;
}

/* The canvas width of this run (port/host/main.c). */
int port_width(void);

/* port/app/app-migrate.c: re-anchor the right-side HUD controls in SAVES/option.dat from the width it was laid out
   for (SAVES/option-width.dat, else 800) to WIDTH, and record WIDTH in option-width.dat. Nothing is written when both
   are 800 and no sidecar exists. Returns the old width. */
int app_hud_width(const char *saves, int width);

#endif
