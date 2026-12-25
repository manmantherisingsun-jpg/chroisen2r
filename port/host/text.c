/* Native.DrawText / GetStrLen / GetStrWidth for the matched source. Host code.
   The drawing commands are planned by the code recovered from the original's Java side (port/recovered/text-paint.c,
   text-style.c, text-width.c); glyphs come from FreeType with the APK's SeoulNamsanL.ttf. FreeType metrics
   and the Gaussian approximation of Skia's shadow are host choices, not proven Android output. */
#include "text.h"
#include "text-paint.h"
#include "text-width.h"
#include <ft2build.h>
#include FT_FREETYPE_H
#include <iconv.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

static FT_Library library;
static FT_Face face;
static iconv_t euckr = (iconv_t)-1;
static WineTextPaintState paint;
static int lastLength;

int text_open(const unsigned char *font, long size) {
    if (FT_Init_FreeType(&library) || FT_New_Memory_Face(library, font, size, 0, &face)) return 0;
    euckr = iconv_open("UTF-32LE", "EUC-KR");
    wine_text_paint_init(&paint);
    return euckr != (iconv_t)-1;
}

static const unsigned short ksx1001Row1[94] = {
    0x3000,0x3001,0x3002,0x00b7,0x2025,0x2026,0x00a8,0x3003,0x00ad,0x2015,0x2225,0xff3c,0x223c,0x2018,0x2019,0x201c,
    0x201d,0x3014,0x3015,0x3008,0x3009,0x300a,0x300b,0x300c,0x300d,0x300e,0x300f,0x3010,0x3011,0x00b1,0x00d7,0x00f7,
    0x2260,0x2264,0x2265,0x221e,0x2234,0x00b0,0x2032,0x2033,0x2103,0x212b,0xffe0,0xffe1,0xffe5,0x2642,0x2640,0x2220,
    0x22a5,0x2312,0x2202,0x2207,0x2261,0x2252,0x00a7,0x203b,0x2606,0x2605,0x25cb,0x25cf,0x25ce,0x25c7,0x25c6,0x25a1,
    0x25a0,0x25b3,0x25b2,0x25bd,0x25bc,0x2192,0x2190,0x2191,0x2193,0x2194,0x3013,0x226a,0x226b,0x221a,0x223d,0x221d,
    0x2235,0x222b,0x222c,0x2208,0x220b,0x2286,0x2287,0x2282,0x2283,0x222a,0x2229,0x2227,0x2228,0xffe2};

/* One EUC-KR (legacy) or UTF-8 character; unsupported input becomes U+FFFD. */
static unsigned next_char(const unsigned char **cursor, const unsigned char *end, int utf8) {
    unsigned first = *(*cursor)++, count, code, minimum, i;
    if (first < 128) return first;
    if (!utf8) {
        if (first >= 0xa1 && first <= 0xfe && *cursor < end && **cursor >= 0xa1 && **cursor <= 0xfe) {
            unsigned second = *(*cursor)++;
            char input[2], output[4], *in = input, *out = output;
            size_t inSize = 2, outSize = 4;
            if (first == 0xa1) return ksx1001Row1[second - 0xa1];
            input[0] = (char)first; input[1] = (char)second;
            iconv(euckr, NULL, NULL, NULL, NULL);
            if (iconv(euckr, &in, &inSize, &out, &outSize) == (size_t)-1 || inSize || outSize) return 0xfffd;
            return (unsigned char)output[0] | (unsigned char)output[1] << 8 | (unsigned char)output[2] << 16;
        }
        return 0xfffd;
    }
    if (first >= 0xc2 && first <= 0xdf) { count = 1; code = first & 31u; minimum = 0x80; }
    else if (first >= 0xe0 && first <= 0xef) { count = 2; code = first & 15u; minimum = 0x800; }
    else if (first >= 0xf0 && first <= 0xf4) { count = 3; code = first & 7u; minimum = 0x10000; }
    else return 0xfffd;
    for (i = 0; i < count; i++) {
        if (*cursor >= end || (**cursor & 0xc0) != 0x80) return 0xfffd;
        code = code << 6 | (*(*cursor)++ & 63u);
    }
    return code >= minimum && code <= 0x10ffff ? code : 0xfffd;
}

/* The Java side decodes the native bytes, then works on String.getBytes() (UTF-8) offsets. */
static char *decode(const unsigned char *bytes, int size, size_t *length) {
    const unsigned char *p = bytes, *end = bytes + size;
    char *r = malloc((size_t)size * 4 + 1);
    size_t n = 0;
    while (p < end && *p) {
        unsigned c = next_char(&p, end, 0);
        if (c < 0x80) r[n++] = (char)c;
        else if (c < 0x800) { r[n++] = (char)(0xc0 | c >> 6); r[n++] = (char)(0x80 | (c & 63)); }
        else { r[n++] = (char)(0xe0 | c >> 12); r[n++] = (char)(0x80 | (c >> 6 & 63)); r[n++] = (char)(0x80 | (c & 63)); }
    }
    r[n] = 0;
    *length = n;
    return r;
}

static unsigned currentSize;
static int set_size(float size) {
    if (size < 1 || size > 255) return 0;
    if (currentSize == (unsigned)size) return 1;
    if (FT_Set_Pixel_Sizes(face, 0, (unsigned)size)) return 0;
    currentSize = (unsigned)size;
    return 1;
}

/* Glyph advance (FreeType units / 64) per pixel size and BMP code point, memoised: the game measures the
   same strings every frame (GetStrWidth ~65 calls per tick in menus). */
static float advanceCache[3][65536];
static unsigned char advanceKnown[3][65536 / 8];
static float advance(unsigned code) {
    int slot = currentSize == 20 ? 0 : currentSize == 17 ? 1 : currentSize == 14 ? 2 : -1;
    float a = 0;
    if (slot >= 0 && code < 65536 && advanceKnown[slot][code >> 3] >> (code & 7) & 1) return advanceCache[slot][code];
    if (!FT_Load_Char(face, code, FT_LOAD_DEFAULT)) a = face->glyph->advance.x / 64.0f;
    if (slot >= 0 && code < 65536) {
        advanceCache[slot][code] = a;
        advanceKnown[slot][code >> 3] |= (unsigned char)(1u << (code & 7));
    }
    return a;
}

static bool measure(void *context, const uint8_t *bytes, size_t length, size_t offset, size_t count,
                    const WineTextPaint *p, float *width) {
    const unsigned char *cursor = bytes + offset, *end = cursor + count;
    float total = 0;
    (void)context;
    if (offset > length || count > length - offset || !p->text_size_set || !set_size(p->text_size)) return false;
    while (cursor < end) {
        if (!*cursor) { cursor++; continue; }
        total += advance(next_char(&cursor, end, 1));
    }
    *width = total;
    return true;
}

/* Source-over of a premultiplied colour with coverage a (0..255) onto RGBA pixel d. */
static void blend(unsigned char *d, unsigned argb, unsigned a) {
    unsigned ca = (argb >> 24) * a / 255, inv = 255 - ca;
    d[0] = (unsigned char)(((argb >> 16) & 255) * ca / 255 + d[0] * inv / 255);
    d[1] = (unsigned char)(((argb >> 8) & 255) * ca / 255 + d[1] * inv / 255);
    d[2] = (unsigned char)((argb & 255) * ca / 255 + d[2] * inv / 255);
    d[3] = (unsigned char)(ca + d[3] * inv / 255);
}

/* Coverage mask of one text span at (x, baseline), size w x 24 (padding pad around). */
static void span_mask(float *mask, int stride, int height, int pad, const char *text, size_t count, int x, int baseline) {
    const unsigned char *cursor = (const unsigned char *)text, *end = cursor + count;
    int advance = x;
    while (cursor < end) {
        unsigned code = next_char(&cursor, end, 1), row, col;
        FT_Bitmap *bm;
        if (FT_Load_Char(face, code, FT_LOAD_RENDER)) continue;
        bm = &face->glyph->bitmap;
        if (bm->pixel_mode == FT_PIXEL_MODE_GRAY)
            for (row = 0; row < bm->rows; row++)
                for (col = 0; col < bm->width; col++) {
                    int px = advance + face->glyph->bitmap_left + (int)col + pad;
                    int py = baseline - face->glyph->bitmap_top + (int)row + pad;
                    float c = bm->buffer[row * (unsigned)abs(bm->pitch) + col], *m;
                    if (px < 0 || px >= stride || py < 0 || py >= height) continue;
                    m = mask + py * stride + px;
                    *m = c + *m * (255 - c) / 255;
                }
        advance += (int)(face->glyph->advance.x >> 6);
    }
}

static void draw_command(unsigned char *rgba, int width, const char *text, const WineTextPaintCommand *c) {
    static const float normalKernel[9] = {0.0003760004f, 0.0076698774f, 0.0661023832f, 0.2406990269f, 0.3703054241f,
                                          0.2406990269f, 0.0661023832f, 0.0076698774f, 0.0003760004f};
    static const float boldKernel[11] = {0.0003599525f, 0.0040138907f, 0.0261907549f, 0.0999983050f,
                                         0.2234083558f, 0.2920574821f, 0.2234083558f, 0.0999983050f,
                                         0.0261907549f, 0.0040138907f, 0.0003599525f};
    const WineTextPaint *p = &c->paint;
    int x = (int)c->values[0], baseline = (int)c->values[1], pad = 8, stride = width + 2 * pad, height = 24 + 2 * pad;
    float *mask = calloc((size_t)stride * height, sizeof *mask), *tmp = calloc((size_t)stride * height, sizeof *tmp);
    int i, j, k;
    if (!mask || !tmp || !set_size(p->text_size)) { free(mask); free(tmp); return; }
    span_mask(mask, stride, height, pad, text + c->offset, c->count, x, baseline);
    if (p->shadow_set && (p->shadow_radius == 1.0f || p->shadow_radius == 1.5f)) {
        const float *kernel = p->shadow_radius == 1.0f ? normalKernel : boldKernel;
        int r = p->shadow_radius == 1.0f ? 4 : 5, dx = (int)p->shadow_dx, dy = (int)p->shadow_dy;
        for (j = 0; j < height; j++)
            for (i = 0; i < stride; i++) {
                float s = 0;
                for (k = -r; k <= r; k++) if (i + k >= 0 && i + k < stride) s += mask[j * stride + i + k] * kernel[k + r];
                tmp[j * stride + i] = s;
            }
        for (j = 0; j < 24; j++)
            for (i = 0; i < width; i++) {
                int mx = i - dx + pad, my = j - dy + pad;
                float s = 0;
                if (mx < 0 || mx >= stride) continue;
                for (k = -r; k <= r; k++) if (my + k >= 0 && my + k < height) s += tmp[(my + k) * stride + mx] * kernel[k + r];
                if (s >= 0.5f) blend(rgba + (j * width + i) * 4, p->shadow_color, (unsigned)(s + 0.5f) > 255 ? 255 : (unsigned)(s + 0.5f));
            }
    }
    for (j = 0; j < 24; j++)
        for (i = 0; i < width; i++) {
            float m = mask[(j + pad) * stride + i + pad];
            if (m >= 0.5f) blend(rgba + (j * width + i) * 4, p->color, (unsigned)(m + 0.5f));
        }
    free(mask);
    free(tmp);
}

/* Rendered bitmaps, keyed by everything the DRAW commands read (text, bitmap width, each command's span,
   position and paint). The planner still runs every call, so cache state and GetStrLen stay exact. */
enum { RENDER_CACHE = 512 };
static struct { unsigned hash; unsigned char *key, *rgba; size_t keySize; int capacity; } renders[RENDER_CACHE];
static size_t render_key(unsigned char *out, const char *text, size_t n, const WineTextPaintPlan *plan) {
    size_t used = 0, i;
    memcpy(out, &plan->width, sizeof plan->width);
    used += sizeof plan->width;
    memcpy(out + used, text, n);
    used += n;
    for (i = 0; i < plan->count; i++) {
        const WineTextPaintCommand *c = &plan->commands[i];
        if (c->op != WINE_TEXT_PAINT_DRAW) continue;
        memcpy(out + used, &c->offset, sizeof c->offset); used += sizeof c->offset;
        memcpy(out + used, &c->count, sizeof c->count); used += sizeof c->count;
        memcpy(out + used, c->values, 2 * sizeof c->values[0]); used += 2 * sizeof c->values[0];
        memcpy(out + used, &c->paint.color, sizeof c->paint.color); used += sizeof c->paint.color;
        memcpy(out + used, &c->paint.text_size, sizeof c->paint.text_size); used += sizeof c->paint.text_size;
        out[used++] = c->paint.shadow_set;
        memcpy(out + used, &c->paint.shadow_radius, sizeof(float)); used += sizeof(float);
        memcpy(out + used, &c->paint.shadow_dx, sizeof(float)); used += sizeof(float);
        memcpy(out + used, &c->paint.shadow_dy, sizeof(float)); used += sizeof(float);
        memcpy(out + used, &c->paint.shadow_color, sizeof c->paint.shadow_color); used += sizeof c->paint.shadow_color;
    }
    return used;
}

unsigned char *text_draw(const unsigned char *bytes, int size, int x, int color, int background, int alignment,
                         int kind, int maxWidth, int *length) {
    size_t n, i;
    char *text;
    WineTextPaintArgs args;
    static WineTextPaintPlan plan;
    unsigned char *rgba;
    *length = 0;
    if (!face || size <= 0) return NULL;
    text = decode(bytes, size, &n);
    args.bytes = (const uint8_t *)text; args.length = n; args.caller_color = color; args.kind = kind;
    args.alignment = alignment; args.x = x; args.background = background;
    if (wine_text_paint_plan(&paint, &args, measure, NULL, &plan) != WINE_TEXT_PAINT_OK) { free(text); return NULL; }
    paint = plan.after;
    lastLength = paint.length;
    /* WINEsetString copies the whole array into textBmp (m_ScreenBufferWidth * 96 bytes) and
       TextDrawFont blits GetStrLen + 20 columns at a stride of length / 96. A line FreeType measures wider
       than the buffer (Android's font fits it) would overrun the heap, so clip the bitmap to the buffer and
       keep the blit inside it. The planner state (paint) stays as planned. */
    if (maxWidth > 20 && plan.width > (uint32_t)maxWidth) {
        plan.width = (uint32_t)maxWidth;
        plan.capacity = (uint32_t)maxWidth * 96u;
        if (lastLength > maxWidth - 20) lastLength = maxWidth - 20;
    }
    {
        unsigned char *key = malloc(n + 64 + plan.count * 48);
        size_t keySize = render_key(key, text, n, &plan), k;
        unsigned hash = 2166136261u;
        int slot;
        for (k = 0; k < keySize; k++) hash = (hash ^ key[k]) * 16777619u;
        slot = (int)(hash % RENDER_CACHE);
        rgba = malloc(plan.capacity ? plan.capacity : 1);
        if (renders[slot].key && renders[slot].hash == hash && renders[slot].keySize == keySize &&
            renders[slot].capacity == (int)plan.capacity && !memcmp(renders[slot].key, key, keySize)) {
            memcpy(rgba, renders[slot].rgba, plan.capacity);
            free(key);
        } else {
            memset(rgba, 0, plan.capacity ? plan.capacity : 1);
            for (i = 0; i < plan.count; i++)
                if (plan.commands[i].op == WINE_TEXT_PAINT_DRAW) draw_command(rgba, (int)plan.width, text, &plan.commands[i]);
            free(renders[slot].key);
            free(renders[slot].rgba);
            renders[slot].key = key;
            renders[slot].keySize = keySize;
            renders[slot].hash = hash;
            renders[slot].capacity = (int)plan.capacity;
            renders[slot].rgba = malloc(plan.capacity ? plan.capacity : 1);
            memcpy(renders[slot].rgba, rgba, plan.capacity);
        }
    }
    free(text);
    *length = (int)plan.capacity;
    return rgba;
}

int text_strlen(void) {
    int value = lastLength;
    lastLength = 0;
    paint.length = 0;
    return value;
}

int text_width(const unsigned char *bytes, int size, int kind, int flag) {
    unsigned px = kind == 2 ? 20 : kind == 3 ? 17 : 14, i;
    size_t n;
    char *text;
    WineTextWidthResult parsed;
    int total = 0;
    if (!face || size <= 0 || !set_size((float)px)) return 0;
    text = decode(bytes, size, &n);
    if (wine_text_width_parse((const uint8_t *)text, n, flag, &parsed) != WINE_TEXT_WIDTH_OK) { free(text); return 0; }
    for (i = 0; i < (parsed.fallback ? 1u : parsed.count); i++) {
        size_t offset = 0, span = n;
        const unsigned char *cursor, *end;
        float sum = 0;
        if (!parsed.fallback && !wine_text_width_range(&parsed, i, n, &offset, &span)) break;
        cursor = (const unsigned char *)text + offset;
        end = cursor + span;
        /* GetStrWidth truncates after each advance, unlike DrawText's float total. */
        while (cursor < end) {
            sum += advance(next_char(&cursor, end, 1));
            sum = (float)(int)sum;
        }
        total += (int)sum;
    }
    free(text);
    return total;
}

/* the in-game menu's text (port/app/app-native.c) at the window's resolution. The same planner as
   text_draw picks the colour, size and shadow, on a fresh planner state, so the game's own text state, cache and
   GetStrLen are untouched. Glyphs and the shadow are drawn at scale times the game's size (14 / 20 px), with float
   advances, so menu text stays sharp at any window size instead of being enlarged from the 480-high canvas.
   Input is the menu's UTF-8. Returns a malloc'd premultiplied RGBA bitmap (*w x *h, the scaled 24-row text bitmap)
   and the 1x width GetStrLen would report in *length; NULL when nothing is drawn. */
static int menu_plan(const char *utf8, int color, int kind, WineTextPaintPlan *plan) {
    WineTextPaintState fresh;
    WineTextPaintArgs args;
    if (!face || !utf8 || !*utf8) return 0;
    wine_text_paint_init(&fresh);
    args.bytes = (const uint8_t *)utf8; args.length = strlen(utf8); args.caller_color = color; args.kind = kind;
    args.alignment = 0; args.x = 0; args.background = 10;
    currentSize = 0; /* the measure below sets the game size again */
    return wine_text_paint_plan(&fresh, &args, measure, NULL, plan) == WINE_TEXT_PAINT_OK;
}

/* Measured like the planner's DrawText width (float sum of the memoised advances), without planning: the menu
   measures every line prefix while word-wrapping, each frame. */
int text_menu_width(const char *utf8, int kind) {
    const unsigned char *cursor = (const unsigned char *)utf8, *end;
    float total = 0;
    if (!face || !utf8 || !set_size(kind == 2 ? 20.0f : kind == 3 ? 17.0f : 14.0f)) return 0;
    end = cursor + strlen(utf8);
    while (cursor < end) total += advance(next_char(&cursor, end, 1));
    return (int)total;
}

/* Coverage of one span at scale: FreeType at the scaled size (26.6), light hinting, float pen. */
static void menu_span(float *mask, int stride, int height, const char *text, size_t count, float x, float baseline,
                      float size) {
    const unsigned char *cursor = (const unsigned char *)text, *end = cursor + count;
    float pen = x;
    if (FT_Set_Char_Size(face, 0, (FT_F26Dot6)(size * 64.0f + 0.5f), 72, 72)) return;
    currentSize = 0;
    while (cursor < end) {
        unsigned code = next_char(&cursor, end, 1), row, col;
        FT_Bitmap *bm;
        if (!code || FT_Load_Char(face, code, FT_LOAD_RENDER | FT_LOAD_TARGET_LIGHT)) continue;
        bm = &face->glyph->bitmap;
        if (bm->pixel_mode == FT_PIXEL_MODE_GRAY)
            for (row = 0; row < bm->rows; row++)
                for (col = 0; col < bm->width; col++) {
                    int px = (int)(pen + 0.5f) + face->glyph->bitmap_left + (int)col;
                    int py = (int)(baseline + 0.5f) - face->glyph->bitmap_top + (int)row;
                    float c = bm->buffer[row * (unsigned)abs(bm->pitch) + col], *m;
                    if (px < 0 || px >= stride || py < 0 || py >= height) continue;
                    m = mask + py * stride + px;
                    *m = c + *m * (255 - c) / 255;
                }
        pen += face->glyph->linearHoriAdvance / 65536.0f;
    }
}

unsigned char *text_menu_draw(const char *utf8, int color, int kind, float scale, int *w, int *h, int *length) {
    static WineTextPaintPlan plan;
    unsigned char *rgba;
    float *mask, *tmp, kernel[64];
    int width, height, pad, stride, rows, i, j, k;
    *w = *h = *length = 0;
    if (scale < 1.0f) scale = 1.0f;
    if (!menu_plan(utf8, color, kind, &plan) || !plan.width) return NULL;
    pad = (int)(8 * scale + 1);
    width = (int)(plan.width * scale + 0.999f), height = (int)(24 * scale + 0.999f);
    stride = width + 2 * pad, rows = height + 2 * pad;
    rgba = calloc((size_t)width * height, 4);
    mask = malloc((size_t)stride * rows * sizeof *mask), tmp = malloc((size_t)stride * rows * sizeof *tmp);
    if (!rgba || !mask || !tmp) { free(rgba); free(mask); free(tmp); return NULL; }
    for (unsigned c = 0; c < plan.count; c++) {
        const WineTextPaintCommand *command = &plan.commands[c];
        const WineTextPaint *p = &command->paint;
        if (command->op != WINE_TEXT_PAINT_DRAW) continue;
        memset(mask, 0, (size_t)stride * rows * sizeof *mask);
        menu_span(mask, stride, rows, utf8 + command->offset, command->count, command->values[0] * scale + pad,
                  command->values[1] * scale + pad, p->text_size * scale);
        if (p->shadow_set && p->shadow_radius > 0) {
            /* text_draw's kernels are Gaussians of sigma ~1.08 (radius 1) and ~1.37 (radius 1.5); scaled here. */
            float sigma = (p->shadow_radius > 1.25f ? 1.366f : 1.077f) * scale, sum = 0;
            int r = (int)(3 * sigma + 0.5f), dx = (int)(p->shadow_dx * scale + 0.5f), dy = (int)(p->shadow_dy * scale + 0.5f);
            if (r > 31) r = 31;
            for (k = -r; k <= r; k++) sum += kernel[k + r] = expf(-(float)(k * k) / (2 * sigma * sigma));
            for (k = 0; k <= 2 * r; k++) kernel[k] /= sum;
            for (j = 0; j < rows; j++)
                for (i = 0; i < stride; i++) {
                    float s = 0;
                    for (k = -r; k <= r; k++) if (i + k >= 0 && i + k < stride) s += mask[j * stride + i + k] * kernel[k + r];
                    tmp[j * stride + i] = s;
                }
            for (j = 0; j < height; j++)
                for (i = 0; i < width; i++) {
                    int mx = i - dx + pad, my = j - dy + pad;
                    float s = 0;
                    if (mx < 0 || mx >= stride) continue;
                    for (k = -r; k <= r; k++) if (my + k >= 0 && my + k < rows) s += tmp[(my + k) * stride + mx] * kernel[k + r];
                    if (s >= 0.5f) blend(rgba + (j * width + i) * 4, p->shadow_color, (unsigned)(s + 0.5f) > 255 ? 255 : (unsigned)(s + 0.5f));
                }
        }
        for (j = 0; j < height; j++)
            for (i = 0; i < width; i++) {
                float m = mask[(j + pad) * stride + i + pad];
                if (m >= 0.5f) blend(rgba + (j * width + i) * 4, p->color, (unsigned)(m + 0.5f));
            }
    }
    free(mask);
    free(tmp);
    *w = width, *h = height, *length = plan.after.length;
    return rgba;
}
