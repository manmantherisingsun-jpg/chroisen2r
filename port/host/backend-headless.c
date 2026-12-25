/* headless backend (no window, no audio): the only backend of a build that found neither SDL3 nor
   SDL2 (C2R_HOST_SDL 0). Host code. */
#include "backend.h"
#if !C2R_HOST_SDL
int backend_open(int width, int height, const char *apk) { (void)width; (void)height; (void)apk; return 0; }
void backend_loop(int maxTicks) { while (maxTicks-- > 0) port_tick(); }
void backend_sound(const char *name, int a, int b) { (void)name; (void)a; (void)b; }
int backend_run(int count) { while (count-- > 0) port_tick(); return 1; }
void backend_inject(int event, int x, int y) { if (event == -1) port_back(); else port_event(event, x, y); }
void backend_shot_next(void) {}
void backend_close(void) {}
#endif
