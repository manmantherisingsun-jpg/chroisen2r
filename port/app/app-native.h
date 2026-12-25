/* game-styled drawing for the in-game menu (see app-native.c). Colours are RGB565. */
#ifndef C2R_PORT_APP_NATIVE_H
#define C2R_PORT_APP_NATIVE_H
#include <stddef.h>
#include <stdio.h>
void app_native_begin(void);
void app_native_end(void);
int app_native_width(void);
int app_native_frame(int blur);
void app_native_present(void *renderer);
unsigned app_native_rgb(unsigned rgb);
void app_native_fill(int x, int y, int w, int h, unsigned color565, int alpha);
void app_native_panel(int x, int y, int w, int h);
void app_native_box(int x, int y, int w, int h, int selected);
void app_native_text(const char *s, int x, int y, unsigned color, int font, int align);
int app_native_text_width(const char *s, int font);
void app_native_fit(const char *s, int font, int width, char *out, size_t size);
const char *app_native_line(const char *source, int font, int width, char *line, size_t size);
void app_native_button(const char *label, int x, int y, int w, int h, int selected, int enabled, int id);
void app_native_area(int x, int y, int w, int h, int id);
/* anti-aliased 0.1.32 settings arrow (9 wide from x - 4, around y) and the "›" chevron centred on x, y. */
void app_native_arrow(int x, int y, int right, unsigned color565);
void app_native_chevron(int x, int y, unsigned color565);
int app_native_hit(int x, int y);
enum { NATIVE_FONT_SMALL = 0, NATIVE_FONT_LARGE = 2 };
/* Text colour codes (the game's getNormalColor4). */
enum { NATIVE_WHITE = 1, NATIVE_VALUE = 3, NATIVE_ON = 5, NATIVE_TITLE = 7, NATIVE_GREY = 0x7bef };
#endif
