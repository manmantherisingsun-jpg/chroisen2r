/* game-styled drawing for the in-game menu (port/app/app-overlay.c), as 0.1.32 drew its Mods / Saves / News
   pages: with the game's own UI boxes (I_Default24 8 normal, 32 selected, 10 frame), its blur and its font, not with
   SDL rectangles and the debug font. Host code; nothing here runs while the menu is closed.

   The menu is drawn at the window's resolution. Drawing it into the game's 480-high RGB565 canvas and stretching
   that with nearest filtering by 2.25 (1080-high phone or monitor) or 1.5 (720) gave uneven pixel rows,
   jagged boxes and blocky text. Callers still lay out in canvas units (480 high); every call is recorded, and
   app_native_present replays the list into a buffer of the window's pixel size for the canvas area:
     - background: the paused game frame, blurred by the game (DrawBlurAll) once, smoothly enlarged;
     - boxes: the game's default_ui nine-slice images, enlarged with sharp-bilinear sampling (crisp edges, no
       uneven pixels), tiled like DrawUIBox24 / DrawUIBox24alpha;
     - text: the game font through the same text planner (colour, size, shadow) rendered by FreeType at the scaled
       size (port/host/text.c text_menu_draw), cached per string;
     - chevrons and arrows: anti-aliased shapes.
   A frame whose recorded list equals the previous one is not redrawn or uploaded again.
   The game is paused under the menu, so the frame it drew last is kept (app_native_begin) and closing the menu
   puts it back (app_native_end). Hit areas registered while drawing answer the pointer (app_native_hit). */
#include "app-native.h"
#if C2R_HOST_SDL == 3 || defined(__ANDROID__) /* Android's SDL2 host too (app-sdl.h) */
#include "app-sdl.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#ifndef C2R_PORT
#define C2R_PORT 1
#endif
#include "../../decomp/include/port-integer.h"
#include "../../decomp/include/image.h"
#include "../../decomp/include/frame-buffer.h"
#include "../../decomp/include/geometry.h"
#include "../host/text.h"

extern Image24 I_Default24[100];
extern void DrawBlurAll(void);
extern int getNormalColor4(int);
extern void setAlpha(int);
extern GraphicContext graphicContext;

enum { BOX_NORMAL = 8, BOX_FRAME = 10, BOX_SELECTED = 32, MAX_AREAS = 64 };
enum { CMD_FILL, CMD_BOX, CMD_TEXT, CMD_ARROW, CMD_CHEVRON, MAX_CMDS = 768, POOL = 48 * 1024, TEXT_CACHE = 160 };

typedef struct {
    int type, x, y, w, h, a, b, c;
    unsigned color;
} Cmd;

static unsigned short *saved;
static int savedW, savedH;
static struct { int x, y, w, h, id; } areas[MAX_AREAS];
static int nareas;
/* This frame's recorded calls (strings in pool) and the hash of the last frame that was drawn. */
static Cmd cmds[MAX_CMDS];
static int ncmds, poolUsed;
static char pool[POOL];
static unsigned long long drawnHash;
/* The output: base = enlarged blurred game frame, hi = base + this frame's menu, at outW x outH. */
static Uint32 *base, *hi;
static int outW, outH, baseReady, canvasW;
static float scale = 1;
static SDL_Texture *texture;
static int textureW, textureH;
/* Rendered strings: key (text, colour, font, scale) -> premultiplied RGBA. */
static struct {
    unsigned hash;
    char *text;
    int color, font, w, h, length, used;
    float scale;
    unsigned char *rgba;
} cache[TEXT_CACHE];
static int cacheClock;

static ScreenImage *screen(void) {
    ScreenImage *s = getOffScreen();
    return s && s->pixels ? s : NULL;
}

void app_native_begin(void) {
    ScreenImage *s = screen();
    if (!s) return;
    free(saved);
    savedW = s->width, savedH = s->height;
    saved = malloc((size_t)savedW * savedH * 2);
    if (saved) memcpy(saved, s->pixels, (size_t)savedW * savedH * 2);
    baseReady = 0, drawnHash = 0;
}

void app_native_end(void) {
    ScreenImage *s = screen();
    if (s && saved && s->width == savedW && s->height == savedH)
        memcpy(s->pixels, saved, (size_t)savedW * savedH * 2);
    free(saved);
    saved = NULL;
    nareas = 0;
    baseReady = 0, drawnHash = 0;
}

int app_native_width(void) {
    ScreenImage *s = screen();
    return s ? s->width : 800;
}

/* Starts a menu frame (the game's blur is applied once, in app_native_present). */
int app_native_frame(int blur) {
    (void)blur;
    nareas = 0, ncmds = 0, poolUsed = 0;
    return screen() != NULL;
}

static Cmd *record(int type) {
    Cmd *c;
    if (ncmds >= MAX_CMDS) return NULL;
    c = &cmds[ncmds++];
    memset(c, 0, sizeof *c);
    c->type = type;
    return c;
}

/* ---- replay at the output resolution ---- */

static Uint32 rgb565(unsigned c) {
    unsigned r = (c >> 11) & 31, g = (c >> 5) & 63, b = c & 31;
    return 0xff000000u | (r << 3 | r >> 2) << 16 | (g << 2 | g >> 4) << 8 | (b << 3 | b >> 2);
}

/* Source-over of colour rgb (0xRRGGBB) with coverage a (0..255) onto opaque pixel d. */
static void put(Uint32 *d, Uint32 rgb, unsigned a) {
    unsigned inv = 255 - a, v = *d;
    unsigned r = (((rgb >> 16) & 255) * a + ((v >> 16) & 255) * inv + 127) / 255;
    unsigned g = (((rgb >> 8) & 255) * a + ((v >> 8) & 255) * inv + 127) / 255;
    unsigned b = ((rgb & 255) * a + (v & 255) * inv + 127) / 255;
    *d = 0xff000000u | r << 16 | g << 8 | b;
}

static int px(float v) { return (int)floorf(v * scale + 0.5f); }

static void fill_hi(int x, int y, int w, int h, unsigned color565, int alpha) {
    int x0 = px((float)x), y0 = px((float)y), x1 = px((float)(x + w)), y1 = px((float)(y + h));
    Uint32 rgb = rgb565(color565);
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > outW) x1 = outW;
    if (y1 > outH) y1 = outH;
    for (int row = y0; row < y1; row++)
        for (int col = x0; col < x1; col++)
            if (alpha >= 255) hi[row * outW + col] = rgb;
            else put(&hi[row * outW + col], rgb, (unsigned)alpha);
}

/* Nine-slice texel of a box: box texel t (0..size-1) -> image texel, as DrawUIBox24 places them: 10-texel corners
   and edges, the middle repeats the image's texels 10..19. */
static int slice(int t, int size, int image) {
    if (t < 0) t = 0;
    if (t >= size) t = size - 1;
    if (t < 10) return t;
    if (t >= size - 10) return image - (size - t);
    return 10 + (t - 10) % 10;
}

/* The box image enlarged with sharp-bilinear sampling: texels stay square and crisp and only the seam between two
   texels is blended, so a non-integer scale gives no uneven rows. */
static void box_hi(int index, int x, int y, int w, int h, int alpha) {
    Image24 *image = &I_Default24[index];
    const unsigned char *source = (const unsigned char *)image->pixels, *mask;
    int iw = image->width, ih = image->height;
    int x0 = px((float)x), y0 = px((float)y), x1 = px((float)(x + w)), y1 = px((float)(y + h));
    static int *colA, *colB, *rowA, *rowB, capacity;
    static float *colF, *rowF;
    if (!source || !image->palette || iw < 20 || ih < 20 || w <= 19 || h <= 19) return;
    mask = source + iw * ih; /* WINE_DrawImage24: palette indices, then one alpha byte per texel */
    if (x1 - x0 > capacity || y1 - y0 > capacity) {
        int n = (x1 - x0 > y1 - y0 ? x1 - x0 : y1 - y0) + 64;
        free(colA), free(colB), free(rowA), free(rowB), free(colF), free(rowF);
        colA = malloc(n * sizeof *colA), colB = malloc(n * sizeof *colB), rowA = malloc(n * sizeof *rowA);
        rowB = malloc(n * sizeof *rowB), colF = malloc(n * sizeof *colF), rowF = malloc(n * sizeof *rowF);
        capacity = colA && colB && rowA && rowB && colF && rowF ? n : 0;
        if (!capacity) return;
    }
    for (int i = 0; i < x1 - x0; i++) {
        float t = (x0 + i + 0.5f) / scale - x - 0.5f, f = t - floorf(t);
        int a = (int)floorf(t);
        f = (f - 0.5f) * scale + 0.5f;
        colF[i] = f < 0 ? 0 : f > 1 ? 1 : f;
        colA[i] = slice(a, w, iw), colB[i] = slice(a + 1, w, iw);
    }
    for (int j = 0; j < y1 - y0; j++) {
        float t = (y0 + j + 0.5f) / scale - y - 0.5f, f = t - floorf(t);
        int a = (int)floorf(t);
        f = (f - 0.5f) * scale + 0.5f;
        rowF[j] = f < 0 ? 0 : f > 1 ? 1 : f;
        rowA[j] = slice(a, h, ih), rowB[j] = slice(a + 1, h, ih);
    }
    for (int j = 0; j < y1 - y0; j++) {
        int row = y0 + j;
        if (row < 0 || row >= outH) continue;
        for (int i = 0; i < x1 - x0; i++) {
            int col = x0 + i, taps[4];
            float weights[4], r = 0, g = 0, b = 0, a = 0;
            if (col < 0 || col >= outW) continue;
            taps[0] = rowA[j] * iw + colA[i], taps[1] = rowA[j] * iw + colB[i];
            taps[2] = rowB[j] * iw + colA[i], taps[3] = rowB[j] * iw + colB[i];
            weights[0] = (1 - colF[i]) * (1 - rowF[j]), weights[1] = colF[i] * (1 - rowF[j]);
            weights[2] = (1 - colF[i]) * rowF[j], weights[3] = colF[i] * rowF[j];
            for (int k = 0; k < 4; k++) {
                Uint32 c = rgb565(image->palette[source[taps[k]]]);
                float wa = weights[k] * mask[taps[k]];
                r += wa * ((c >> 16) & 255), g += wa * ((c >> 8) & 255), b += wa * (c & 255), a += wa;
            }
            if (a < 0.5f) continue;
            put(&hi[row * outW + col],
                (Uint32)(r / a + 0.5f) << 16 | (Uint32)(g / a + 0.5f) << 8 | (Uint32)(b / a + 0.5f),
                (unsigned)(a * alpha / 255 + 0.5f));
        }
    }
}

/* Anti-aliased shapes, 4x4 samples per pixel. Arrow: 0.1.32's filled settings arrow, 9 wide from x - 4, 17 high
   around y, pointing right or left. Chevron: the "›" stroke centred on x, y. */
static int inside_arrow(float u, float v, int right) {
    float d = right ? u : 9 - u;
    return d >= 0 && d <= 9 && fabsf(v) <= 8.5f * (1 - d / 9.0f);
}

static float segment(float u, float v, float ax, float ay, float bx, float by) {
    float dx = bx - ax, dy = by - ay, t = ((u - ax) * dx + (v - ay) * dy) / (dx * dx + dy * dy);
    t = t < 0 ? 0 : t > 1 ? 1 : t;
    return hypotf(u - ax - t * dx, v - ay - t * dy);
}

static void shape_hi(int type, int x, int y, int right, unsigned color565) {
    float left = type == CMD_ARROW ? x - 4.0f : x - 6.0f, top = y - 10.0f;
    int x0 = px(left), y0 = px(top), x1 = px(left + 12), y1 = px(top + 20);
    Uint32 rgb = rgb565(color565);
    for (int row = y0 < 0 ? 0 : y0; row < y1 && row < outH; row++)
        for (int col = x0 < 0 ? 0 : x0; col < x1 && col < outW; col++) {
            int hits = 0;
            for (int sy = 0; sy < 4; sy++)
                for (int sx = 0; sx < 4; sx++) {
                    float u = (col + (sx + 0.5f) / 4) / scale, v = (row + (sy + 0.5f) / 4) / scale;
                    if (type == CMD_ARROW) hits += inside_arrow(u - (x - 4.0f), v - y - 0.5f, right);
                    else hits += segment(u, v, x - 3.0f, y - 7.0f, x + 4.0f, y + 0.5f) <= 1.6f ||
                                 segment(u, v, x + 4.0f, y + 0.5f, x - 3.0f, y + 8.0f) <= 1.6f;
                }
            if (hits) put(&hi[row * outW + col], rgb, (unsigned)(hits * 255 / 16));
        }
}

static unsigned hash_text(const char *s, unsigned h) {
    while (*s) h = (h ^ (unsigned char)*s++) * 16777619u;
    return h;
}

/* The cache slot of s rendered at the current scale, or -1. */
static int text_entry(const char *s, int color, int font) {
    unsigned h = hash_text(s, 2166136261u ^ (unsigned)color * 31u ^ (unsigned)font);
    int slot = (int)(h % TEXT_CACHE), victim = slot;
    for (int probe = 0; probe < 8; probe++) {
        int i = (slot + probe) % TEXT_CACHE;
        if (cache[i].text && cache[i].hash == h && cache[i].color == color && cache[i].font == font &&
            cache[i].scale == scale && !strcmp(cache[i].text, s)) {
            cache[i].used = ++cacheClock;
            return cache[i].rgba ? i : -1;
        }
        if (!cache[i].text) {
            victim = i;
            break;
        }
        if (cache[i].used < cache[victim].used) victim = i;
    }
    free(cache[victim].text), free(cache[victim].rgba);
    cache[victim].text = strdup(s);
    cache[victim].hash = h, cache[victim].color = color, cache[victim].font = font, cache[victim].scale = scale;
    cache[victim].used = ++cacheClock;
    cache[victim].rgba = text_menu_draw(s, getNormalColor4(color), font, scale, &cache[victim].w, &cache[victim].h,
                                        &cache[victim].length);
    return cache[victim].text && cache[victim].rgba ? victim : -1;
}

/* TextDrawFont's placement: the 24-row bitmap at x + 1, y; centred (align 1) or right-aligned (2) by GetStrLen. */
static void text_hi(const char *s, int x, int y, int color, int font, int align) {
    int i = text_entry(s, color, font), left, top;
    float shift;
    if (i < 0) return;
    shift = align == 1 ? (float)(cache[i].length / 2) : align == 2 ? (float)cache[i].length : 0;
    left = px(x + 1 - shift), top = px((float)y);
    for (int row = 0; row < cache[i].h; row++) {
        const unsigned char *p = cache[i].rgba + (size_t)row * cache[i].w * 4;
        if (top + row < 0 || top + row >= outH) continue;
        for (int col = 0; col < cache[i].w; col++, p += 4) {
            Uint32 *d, v;
            unsigned inv;
            if (!p[3] || left + col < 0 || left + col >= outW) continue;
            d = &hi[(top + row) * outW + left + col], v = *d, inv = 255u - p[3];
            *d = 0xff000000u | (p[0] + ((v >> 16) & 255) * inv / 255) << 16 |
                 (p[1] + ((v >> 8) & 255) * inv / 255) << 8 | (p[2] + (v & 255) * inv / 255);
        }
    }
}

/* The paused frame blurred by the game (as its own menus do), enlarged bilinearly into base: it is blurred, so
   smooth is right. The canvas is put back afterwards. */
static void build_base(ScreenImage *s) {
    static unsigned short *blurred;
    int w = s->width, h = s->height, kept = graphicContext.values[8];
    unsigned short *grown = realloc(blurred, (size_t)w * h * 2);
    if (!grown) return;
    blurred = grown;
    if (saved && w == savedW && h == savedH) memcpy(s->pixels, saved, (size_t)w * h * 2);
    setAlpha(255); /* the paused frame may end with a fade alpha */
    DrawBlurAll();
    setAlpha(kept);
    memcpy(blurred, s->pixels, (size_t)w * h * 2);
    if (saved && w == savedW && h == savedH) memcpy(s->pixels, saved, (size_t)w * h * 2);
    for (int row = 0; row < outH; row++) {
        float v = (row + 0.5f) * h / outH - 0.5f, fy;
        int y0 = (int)floorf(v), y1;
        fy = v - y0;
        y1 = y0 + 1 >= h ? h - 1 : y0 + 1, y0 = y0 < 0 ? 0 : y0;
        for (int col = 0; col < outW; col++) {
            float u = (col + 0.5f) * w / outW - 0.5f, fx, out[3] = {0, 0, 0}, k[4];
            int x0 = (int)floorf(u), x1;
            Uint32 c[4];
            fx = u - x0;
            x1 = x0 + 1 >= w ? w - 1 : x0 + 1, x0 = x0 < 0 ? 0 : x0;
            c[0] = rgb565(blurred[y0 * w + x0]), c[1] = rgb565(blurred[y0 * w + x1]);
            c[2] = rgb565(blurred[y1 * w + x0]), c[3] = rgb565(blurred[y1 * w + x1]);
            k[0] = (1 - fx) * (1 - fy), k[1] = fx * (1 - fy), k[2] = (1 - fx) * fy, k[3] = fx * fy;
            for (int i = 0; i < 4; i++)
                out[0] += k[i] * ((c[i] >> 16) & 255), out[1] += k[i] * ((c[i] >> 8) & 255), out[2] += k[i] * (c[i] & 255);
            base[row * outW + col] =
                0xff000000u | (Uint32)(out[0] + 0.5f) << 16 | (Uint32)(out[1] + 0.5f) << 8 | (Uint32)(out[2] + 0.5f);
        }
    }
    baseReady = 1;
}

/* The canvas area's height in output pixels (the logical presentation: letterbox, integer or stretch). */
static int output_height(SDL_Renderer *r, int ch) {
#if C2R_HOST_SDL == 3
    SDL_FRect rect;
    if (SDL_GetRenderLogicalPresentationRect(r, &rect) && rect.h >= 1) return (int)(rect.h + 0.5f);
#else
    float sx = 0, sy = 0;
    SDL_RenderGetScale(r, &sx, &sy);
    if (sy > 0) return (int)(ch * sy + 0.5f);
#endif
    return ch;
}

static unsigned long long frame_hash(void) {
    unsigned long long h = 1469598103934665603ull;
    const unsigned char *p = (const unsigned char *)cmds;
    for (size_t i = 0; i < (size_t)ncmds * sizeof *cmds; i++) h = (h ^ p[i]) * 1099511628211ull;
    for (int i = 0; i < poolUsed; i++) h = (h ^ (unsigned char)pool[i]) * 1099511628211ull;
    return h ^ ((unsigned long long)outW << 32 | (unsigned)outH);
}

/* Replays the frame at the output resolution (only when it changed) and draws it over the canvas area. */
void app_native_present(void *renderer) {
    SDL_Renderer *r = renderer;
    ScreenImage *s = screen();
    int w, h;
    unsigned long long hash;
    if (!s) return;
    /* One canvas unit = scale output pixels: sizes follow the window. At least 1, at most 4 (memory). */
    scale = (float)output_height(r, s->height) / s->height;
    if (scale < 1) scale = 1;
    if (scale > 4) scale = 4;
    w = (int)(s->width * scale + 0.5f), h = (int)(s->height * scale + 0.5f);
    if (w != outW || h != outH || s->width != canvasW || !base || !hi) {
        free(base), free(hi);
        base = malloc((size_t)w * h * 4), hi = malloc((size_t)w * h * 4);
        outW = base && hi ? w : 0, outH = base && hi ? h : 0, canvasW = s->width;
        baseReady = 0, drawnHash = 0;
        if (!outW) return;
    }
    if (!baseReady) build_base(s), drawnHash = 0;
    if (!texture || textureW != outW || textureH != outH) {
        if (texture) SDL_DestroyTexture(texture);
        texture = SDL_CreateTexture(r, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, outW, outH);
        textureW = outW, textureH = outH, drawnHash = 0;
        if (!texture) return;
        SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_LINEAR); /* 1:1 normally; smooth if the sizes differ */
    }
    hash = frame_hash();
    if (hash != drawnHash) {
        memcpy(hi, base, (size_t)outW * outH * 4);
        for (int i = 0; i < ncmds; i++) {
            const Cmd *c = &cmds[i];
            if (c->type == CMD_FILL) fill_hi(c->x, c->y, c->w, c->h, c->color, c->a);
            else if (c->type == CMD_BOX) box_hi(c->b, c->x, c->y, c->w, c->h, c->a);
            else if (c->type == CMD_TEXT) text_hi(pool + c->c, c->x, c->y, (int)c->color, c->a, c->b);
            else shape_hi(c->type, c->x, c->y, c->a, c->color);
        }
        SDL_UpdateTexture(texture, NULL, hi, outW * 4);
        drawnHash = hash;
    }
    SDL_RenderTexture(r, texture, NULL, NULL);
}

/* ---- recording (canvas units, 480 high) ---- */

/* A text colour code for an RGB888 colour of app-saves.c: warm tones -> title, dim -> grey, else white. */
unsigned app_native_rgb(unsigned rgb) {
    unsigned r = rgb >> 16, g = (rgb >> 8) & 255, b = rgb & 255;
    if (r > 0xf0 && b < 0x90) return NATIVE_TITLE;
    if (r < 0xa0 && g < 0xa0) return NATIVE_GREY;
    return NATIVE_WHITE;
}

/* A translucent (alpha 0..255) or solid fill. */
void app_native_fill(int x, int y, int w, int h, unsigned color565, int alpha) {
    Cmd *c = record(CMD_FILL);
    if (c) c->x = x, c->y = y, c->w = w, c->h = h, c->color = color565, c->a = alpha;
}

static void box(int index, int x, int y, int w, int h, int alpha) {
    Cmd *c = record(CMD_BOX);
    if (c) c->x = x, c->y = y, c->w = w, c->h = h, c->b = index, c->a = alpha;
}

/* The game's menu panel as 0.1.32 drew it: default_ui[10] at alpha 225, over a dark fill. */
void app_native_panel(int x, int y, int w, int h) {
    app_native_fill(x + 6, y + 6, w - 12, h - 12, 0x10a3, 255);
    box(BOX_FRAME, x, y, w, h, 225);
}

void app_native_box(int x, int y, int w, int h, int selected) {
    box(selected ? BOX_SELECTED : BOX_NORMAL, x, y, w, h, 255);
}

/* The game's text with its own colour codes (getNormalColor4: 1 white, 3 value, 5 on, 7 title; larger values are
   RGB565), its shadow, and TextDrawFont's placement (align 0 left, 1 centre, 2 right). */
void app_native_text(const char *s, int x, int y, unsigned color, int font, int align) {
    size_t n;
    Cmd *c;
    if (!s || !*s) return;
    n = strlen(s) + 1;
    if (poolUsed + (int)n > POOL || !(c = record(CMD_TEXT))) return;
    memcpy(pool + poolUsed, s, n);
    c->x = x, c->y = y, c->color = color, c->a = font, c->b = align, c->c = poolUsed;
    poolUsed += (int)n;
}

void app_native_arrow(int x, int y, int right, unsigned color565) {
    Cmd *c = record(CMD_ARROW);
    if (c) c->x = x, c->y = y, c->a = right, c->color = color565;
}

void app_native_chevron(int x, int y, unsigned color565) {
    Cmd *c = record(CMD_CHEVRON);
    if (c) c->x = x, c->y = y, c->color = color565;
}

int app_native_text_width(const char *s, int font) { return s && *s ? text_menu_width(s, font) : 0; }

/* Copies s into out, shortened with "..." until it fits width. */
void app_native_fit(const char *s, int font, int width, char *out, size_t size) {
    size_t n;
    snprintf(out, size, "%s", s ? s : "");
    if (width <= 0) {
        out[0] = 0;
        return;
    }
    n = strlen(out);
    if (app_native_text_width(out, font) <= width) return;
    while (n > 0) {
        n--;
        while (n > 0 && ((unsigned char)out[n] & 0xc0) == 0x80) n--;
        while (n > 0 && out[n - 1] == ' ') n--;
        if (n + 4 > size) continue;
        memcpy(out + n, "...", 4);
        if (app_native_text_width(out, font) <= width) return;
    }
    out[0] = 0;
}

/* The next word-wrapped line of source that fits width; returns where the following line starts. */
const char *app_native_line(const char *source, int font, int width, char *line, size_t size) {
    size_t used = 0, space = 0;
    const char *at = source;
    while (*at && *at != '\n') {
        size_t bytes = 1;
        while (at[bytes] && ((unsigned char)at[bytes] & 0xc0) == 0x80) bytes++;
        if (used + bytes >= size) break;
        memcpy(line + used, at, bytes);
        line[used + bytes] = 0;
        if (used && app_native_text_width(line, font) > width) break;
        if (*at == ' ') space = used + bytes;
        used += bytes;
        at += bytes;
    }
    if (*at && *at != '\n' && space) used = space, at = source + space;
    line[used] = 0;
    return *at == '\n' ? at + 1 : at;
}

/* A labelled game button: default_ui box, large white label centred. */
void app_native_button(const char *label, int x, int y, int w, int h, int selected, int enabled, int id) {
    app_native_box(x, y, w, h, selected);
    app_native_text(label, x + w / 2, y + (h - 20) / 2, enabled ? NATIVE_WHITE : NATIVE_GREY, NATIVE_FONT_LARGE, 1);
    if (id >= 0) app_native_area(x, y, w, h, id);
}

void app_native_area(int x, int y, int w, int h, int id) {
    if (nareas < MAX_AREAS) areas[nareas].x = x, areas[nareas].y = y, areas[nareas].w = w, areas[nareas].h = h,
                             areas[nareas++].id = id;
}

/* The id of the last-registered area under (x, y) (drawn on top), or -1. */
int app_native_hit(int x, int y) {
    for (int i = nareas - 1; i >= 0; i--)
        if (x >= areas[i].x && x < areas[i].x + areas[i].w && y >= areas[i].y && y < areas[i].y + areas[i].h)
            return areas[i].id;
    return -1;
}
#endif
