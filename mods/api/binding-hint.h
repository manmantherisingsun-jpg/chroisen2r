/* Shared RGB565 binding plates; no game-font glyph dependency. */
#ifndef C2R_BINDING_HINT_H
#define C2R_BINDING_HINT_H
#include "chroisen2r_mod.h"
#include <stdio.h>
#include <string.h>
static inline void c2r_binding_pixel(C2rImage *screen, int x, int y, unsigned color, unsigned alpha) {
    if (x < 0 || y < 0 || x >= screen->width || y >= screen->height)
        return;
    uint16_t *target = &screen->pixels[(size_t)y * (size_t)screen->width + (size_t)x];
    unsigned old = *target;
    unsigned r = ((color >> 11) * alpha + (old >> 11) * (255 - alpha)) / 255;
    unsigned g = (((color >> 5) & 63) * alpha + ((old >> 5) & 63) * (255 - alpha)) / 255;
    unsigned b = ((color & 31) * alpha + (old & 31) * (255 - alpha)) / 255;
    *target = (uint16_t)(r << 11 | g << 5 | b);
}

/* Coverage sampling keeps vector edges smooth on RGB565 at desktop sizes. */
static inline void c2r_binding_shape(C2rImage *screen, int x, int y, int w, int h, int radius,
                  unsigned color, unsigned alpha, int disc) {
    for (int row = 0; row < h; row++)
        for (int col = 0; col < w; col++) {
            unsigned coverage = 0;
            for (int sy = 0; sy < 3; sy++)
                for (int sx = 0; sx < 3; sx++) {
                    int px = col * 6 + sx * 2 + 1;
                    int py = row * 6 + sy * 2 + 1;
                    int cx = disc ? w * 3 : px < radius * 6 ? radius * 6 : px > (w - radius) * 6 ? (w - radius) * 6 : px;
                    int cy = disc ? h * 3 : py < radius * 6 ? radius * 6 : py > (h - radius) * 6 ? (h - radius) * 6 : py;
                    int r = disc ? w * 3 : radius * 6;
                    if ((px - cx) * (px - cx) + (py - cy) * (py - cy) <= r * r)
                        coverage++;
                }
            c2r_binding_pixel(screen, x + col, y + row, color, alpha * coverage / 9);
        }
}

static inline void c2r_binding_line(C2rImage *screen, int x, int y, int dx, int dy, unsigned color, unsigned alpha) {
    int steps = (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy);
    for (int i = 0; i <= steps; i++) {
        int px = x + (steps ? dx * i / steps : 0), py = y + (steps ? dy * i / steps : 0);
        c2r_binding_shape(screen, px, py, 2, 2, 1, color, alpha, 1);
    }
}

/* Five-by-seven caps are independent of the language font and its missing symbols. */
static inline void c2r_binding_letters_fit(C2rImage *screen, const char *label, int x, int y, unsigned color, unsigned alpha, int width) {
    int natural = (int)strlen(label) * 6;
    if (width > natural) width = natural;
    if (width <= 0) return;
    static const uint8_t font[36][5] = {
        {126,17,17,17,126},{127,73,73,73,54},{62,65,65,65,34},{127,65,65,34,28},
        {127,73,73,73,65},{127,9,9,9,1},{62,65,73,73,122},{127,8,8,8,127},
        {65,65,127,65,65},{32,64,65,63,1},{127,8,20,34,65},{127,64,64,64,64},
        {127,2,12,2,127},{127,4,8,16,127},{62,65,65,65,62},{127,9,9,9,6},
        {62,65,81,33,94},{127,9,25,41,70},{70,73,73,73,49},{1,1,127,1,1},
        {63,64,64,64,63},{31,32,64,32,31},{63,64,56,64,63},{99,20,8,20,99},
        {7,8,112,8,7},{97,81,73,69,67},{62,81,73,69,62},{0,66,127,64,0},
        {98,81,73,73,70},{34,65,73,73,54},{24,20,18,127,16},{39,69,69,69,57},
        {60,74,73,73,48},{1,113,9,5,3},{54,73,73,73,54},{6,73,73,41,30}
    };
    static const char punctuation[] = "!\"#$%&'()*+,-./:;<=>?@[\\]^_`{|}~";
    static const uint8_t symbols[][5] = {
        {0,0,95,0,0},{0,7,0,7,0},{20,127,20,127,20},{36,42,127,42,18},
        {35,19,8,100,98},{54,73,85,34,80},{0,5,3,0,0},{0,28,34,65,0},
        {0,65,34,28,0},{20,8,62,8,20},{8,8,62,8,8},{0,80,48,0,0},
        {8,8,8,8,8},{0,96,96,0,0},{32,16,8,4,2},{0,54,54,0,0},
        {0,86,54,0,0},{8,20,34,65,0},{20,20,20,20,20},{0,65,34,20,8},
        {2,1,81,9,6},{50,73,121,65,62},{0,127,65,65,0},{2,4,8,16,32},
        {0,65,65,127,0},{4,2,1,2,4},{64,64,64,64,64},{0,1,2,4,0},
        {0,8,54,65,0},{0,0,127,0,0},{0,65,54,8,0},{8,4,8,16,8}
    };
    for (size_t i = 0; label[i]; i++) {
        unsigned char c = (unsigned char)label[i];
        if (c >= 'a' && c <= 'z') c -= 'a' - 'A';
        int index = c >= 'A' && c <= 'Z' ? c - 'A' : c >= '0' && c <= '9' ? c - '0' + 26 : -1;
        const char *symbol = strchr(punctuation, c);
        for (int col = 0; col < 5; col++)
            for (int row = 0; row < 7; row++) {
                int ink = index >= 0 ? (font[index][col] >> row) & 1 : symbol ?
                    (symbols[symbol - punctuation][col] >> row) & 1 : 0;
                if (ink) c2r_binding_pixel(screen, x + ((int)i * 6 + col) * width / natural, y + row, color, alpha);
            }
    }
}

static inline void c2r_binding_letters(C2rImage *screen, const char *label, int x, int y, unsigned color, unsigned alpha) {
    c2r_binding_letters_fit(screen, label, x, y, color, alpha, (int)strlen(label) * 6);
}

static inline int c2r_binding_available(const C2rBindingPrompt *bound, unsigned current) {
    const char *label = current == 3 ? bound->keyboard : bound->controller;
    return (current == 2 && bound->button >= 0) || (label[0] && strcmp(label, "--"));
}

static inline void c2r_binding_prompt_label(const C2rBindingPrompt *bound, unsigned current, unsigned glyphs, char label[64]) {
    int button = bound->button;
    const char *value = current == 3 ? bound->keyboard : bound->controller;
    if (current == 2 && bound->hold && !strncmp(value, "Hold ", 5)) value += 5;
    if (current == 2 && glyphs && button >= 4 && button <= 7) {
        static const char *names[][4] = {{"LB", "RB", "LT", "RT"}, {"L1", "R1", "L2", "R2"}, {"L", "R", "ZL", "ZR"}};
        value = names[glyphs <= 3 ? glyphs - 1 : 0][button - 4];
    }
    if (!strcmp(value, "Escape")) value = "ESC";
    if (!strcmp(value, "Return")) value = "ENTER";
    snprintf(label, 64, "%s", value);
}

static inline int c2r_binding_prompt_width(const C2rOverlay *overlay, const C2rBindingPrompt *bound, unsigned current, unsigned glyphs) {
    (void)overlay;
    if (!c2r_binding_available(bound, current)) return 16;
    if (current == 2 && glyphs && bound->button >= 0 && bound->button < 4) return 24;
    char label[64];
    c2r_binding_prompt_label(bound, current, glyphs, label);
    int width = (int)strlen(label) * 6 + 10;
    return width < 24 ? 24 : width;
}

static inline void c2r_binding_hint(C2rOverlay *overlay, const C2rBindingPrompt *bound, unsigned current, int x, int y, int limit, unsigned glyphs, unsigned opacity) {
    unsigned ink = 0xffff;
    int button = bound->button;
    if (current == 2 && button == 11) {
        c2r_binding_shape(&overlay->screen, x - 12, y - 10, 24, 22, 4, 0x1083, opacity, 0);
        if (glyphs == 2) {
            c2r_binding_shape(&overlay->screen, x - 7, y - 4, 9, 7, 1, ink, opacity, 0);
            c2r_binding_shape(&overlay->screen, x - 2, y - 1, 9, 7, 1, ink, opacity, 0);
        } else {
            c2r_binding_line(&overlay->screen, x - 6, y - 3, 12, 0, ink, opacity);
            c2r_binding_line(&overlay->screen, x - 6, y + 2, 12, 0, ink, opacity);
        }
    } else if (current == 2 && glyphs && button >= 0 && button < 4) {
        static const unsigned colors[] = {0x47e9, 0xf986, 0x3dff, 0xff27};
        c2r_binding_shape(&overlay->screen, x - 12, y - 11, 24, 24, 12, 0x1083, opacity, 1);
        if (glyphs == 2) {
            static const unsigned ps[] = {0x6dff, 0xfa6c, 0xf4bf, 0x4fd3};
            ink = ps[button];
            if (button == 0) {
                c2r_binding_line(&overlay->screen, x - 5, y - 5, 10, 10, ink, opacity);
                c2r_binding_line(&overlay->screen, x + 5, y - 5, -10, 10, ink, opacity);
            } else if (button == 1) {
                c2r_binding_shape(&overlay->screen, x - 6, y - 6, 14, 14, 7, ink, opacity, 1);
                c2r_binding_shape(&overlay->screen, x - 4, y - 4, 10, 10, 5, 0x1083, opacity, 1);
            } else if (button == 2) {
                c2r_binding_line(&overlay->screen, x - 5, y - 5, 10, 0, ink, opacity);
                c2r_binding_line(&overlay->screen, x - 5, y + 5, 10, 0, ink, opacity);
                c2r_binding_line(&overlay->screen, x - 5, y - 5, 0, 10, ink, opacity);
                c2r_binding_line(&overlay->screen, x + 5, y - 5, 0, 10, ink, opacity);
            } else {
                c2r_binding_line(&overlay->screen, x, y - 6, -6, 11, ink, opacity);
                c2r_binding_line(&overlay->screen, x, y - 6, 6, 11, ink, opacity);
                c2r_binding_line(&overlay->screen, x - 6, y + 5, 12, 0, ink, opacity);
            }
        } else {
            const char *faces[] = {"A", "B", "X", "Y"};
            const char *nintendo[] = {"B", "A", "Y", "X"};
            ink = glyphs == 3 ? 0xef7d : colors[button];
            c2r_binding_shape(&overlay->screen, x - 9, y - 9, 20, 20, 10, ink, opacity, 1);
            c2r_binding_letters(&overlay->screen, glyphs == 3 ? nintendo[button] : faces[button], x - 2, y - 3, 0x0841, opacity);
        }
    } else {
        char label[64];
        c2r_binding_prompt_label(bound, current, glyphs, label);
        if (!c2r_binding_available(bound, current)) {
            /* These original controls remain mouse/touch-only when unbound. */
            c2r_binding_shape(&overlay->screen, x - 7, y - 10, 16, 22, 7, 0x1083, opacity, 0);
            c2r_binding_line(&overlay->screen, x, y - 6, 0, 6, 0xffff, opacity);
        } else {
            int width = c2r_binding_prompt_width(overlay, bound, current, glyphs);
            if (width > limit) width = limit;
            if (width < 12) return;
            if (x < width / 2 + 1) x = width / 2 + 1;
            if (x + (width + 1) / 2 >= overlay->screen.width) x = overlay->screen.width - (width + 1) / 2 - 1;
            c2r_binding_shape(&overlay->screen, x - width / 2, y - 10, width, 22, button == 6 || button == 7 ? 7 : 4, 0xa534, opacity, 0);
            c2r_binding_shape(&overlay->screen, x - width / 2 + 1, y - 9, width - 2, 19, 4, 0x1083, opacity, 0);
            int text_width = (int)strlen(label) * 6;
            if (text_width > width - 10) text_width = width - 10;
            c2r_binding_letters_fit(&overlay->screen, label, x - width / 2 + (width - text_width) / 2, y - 3, ink, opacity, text_width);
        }
    }
    if (current == 2 && bound->hold)
        c2r_binding_line(&overlay->screen, x - 6, y + 13, 12, 0, 0xffff, opacity);
}


#endif
