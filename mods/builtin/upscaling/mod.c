/* Upscaling mod: filters the finished frame through the generic "present" event.
   Sharp: integer nearest prescale, then a linear fit to the displayed canvas.
   Scale2x/Scale3x: the classic AdvMAME pixel-art edge smoothing
   (EPX family); "Scale2x smooth" adds the host's linear stretch on top. The game frame itself is untouched. */
#define C2R_BUILTIN_ID upscaling
#include "../../api/chroisen2r_mod.h"
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static C2rModApi api;

enum { SHARP, SCALE2X, SCALE3X, SCALE2X_SMOOTH };

/* Read a frame pixel with edge clamping for the neighborhood scalers. */
static uint16_t px(const C2rPresent *p, int x, int y) {
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x >= p->width) x = p->width - 1;
    if (y >= p->height) y = p->height - 1;
    return p->pixels[(size_t)y * (size_t)p->pitch_pixels + (size_t)x];
}

/* Check scaled frame dimensions and output capacity before any upscaling writes. */
static int output_fits(const C2rPresent *p, int k) {
    if (p->width > INT_MAX / k || p->height > INT_MAX / k) return 0;
    size_t w = (size_t)p->width * (size_t)k, h = (size_t)p->height * (size_t)k;
    return w <= p->out_capacity / h;
}

/* Replicate complete frame pixels at an integer scale within the supplied output buffer. */
static int nearest(C2rPresent *p, int k) {
    if (!output_fits(p, k)) return 0;
    int w = p->width * k, h = p->height * k;
    for (int y = 0; y < p->height; y++) {
        const uint16_t *row = p->pixels + (size_t)y * (size_t)p->pitch_pixels;
        uint16_t *out = p->out + (size_t)y * k * (size_t)w;
        for (int x = 0; x < p->width; x++)
            for (int i = 0; i < k; i++) out[x * k + i] = row[x];
        for (int r = 1; r < k; r++)
            memcpy(out + (size_t)r * (size_t)w, out, (size_t)w * sizeof(*out));
    }
    p->out_width = w;
    p->out_height = h;
    return 1;
}

/* Expand the finished frame with Scale2x edge rules, preserving the source pixels. */
static int scale2x(C2rPresent *p) {
    if (!output_fits(p, 2)) return 0;
    int w = p->width * 2, h = p->height * 2;
    for (int y = 0; y < p->height; y++)
        for (int x = 0; x < p->width; x++) {
            uint16_t b = px(p, x, y - 1), d = px(p, x - 1, y), e = px(p, x, y), f = px(p, x + 1, y), hh = px(p, x, y + 1);
            uint16_t e0 = e, e1 = e, e2 = e, e3 = e;
            if (b != hh && d != f) {
                if (d == b) e0 = d;
                if (b == f) e1 = f;
                if (d == hh) e2 = d;
                if (hh == f) e3 = f;
            }
            uint16_t *o = p->out + (size_t)(y * 2) * (size_t)w + (size_t)(x * 2);
            o[0] = e0; o[1] = e1; o[w] = e2; o[w + 1] = e3;
        }
    p->out_width = w;
    p->out_height = h;
    return 1;
}

/* Expand the finished frame with Scale3x neighborhood rules, preserving the source pixels. */
static int scale3x(C2rPresent *p) {
    if (!output_fits(p, 3)) return 0;
    int w = p->width * 3, h = p->height * 3;
    for (int y = 0; y < p->height; y++)
        for (int x = 0; x < p->width; x++) {
            uint16_t a = px(p, x - 1, y - 1), b = px(p, x, y - 1), c = px(p, x + 1, y - 1);
            uint16_t d = px(p, x - 1, y), e = px(p, x, y), f = px(p, x + 1, y);
            uint16_t g = px(p, x - 1, y + 1), hh = px(p, x, y + 1), i = px(p, x + 1, y + 1);
            uint16_t r[9] = {e, e, e, e, e, e, e, e, e};
            if (b != hh && d != f) {
                r[0] = d == b ? d : e;
                r[1] = (d == b && e != c) || (b == f && e != a) ? b : e;
                r[2] = b == f ? f : e;
                r[3] = (d == b && e != g) || (d == hh && e != a) ? d : e;
                r[5] = (b == f && e != i) || (hh == f && e != c) ? f : e;
                r[6] = d == hh ? d : e;
                r[7] = (d == hh && e != i) || (hh == f && e != g) ? hh : e;
                r[8] = hh == f ? f : e;
            }
            uint16_t *o = p->out + (size_t)(y * 3) * (size_t)w + (size_t)(x * 3);
            for (int row = 0; row < 3; row++)
                for (int col = 0; col < 3; col++) o[(size_t)row * (size_t)w + (size_t)col] = r[row * 3 + col];
        }
    p->out_width = w;
    p->out_height = h;
    return 1;
}

/* Choose the enabled frame filter and update output metadata only after successful scaling. Handles
   "present". */
static void present(void *payload, void *user) {
    (void)user;
    C2rPresent *p = payload;
    if (!p || !p->pixels || !p->out || p->width <= 0 || p->height <= 0 ||
        p->pitch_pixels < p->width || p->target_width <= 0 || p->target_height <= 0 ||
        !api.c2r_enabled(api.mod_id)) return;
    int written = 0, linear = 0, nearest_scale = 0;
    switch (api.c2r_setting(api.mod_id, "filter")) {
    case SCALE2X:
        written = scale2x(p);
        break;
    case SCALE3X:
        written = scale3x(p);
        break;
    case SCALE2X_SMOOTH:
        linear = 1;
        written = scale2x(p);
        break;
    default: {
        /* Letterboxing fits both axes. At 1x or below Sharp has no extra samples to recover;
           keep the original presentation. Ceil avoids magnifying the prescaled pixels. */
        if (p->target_width <= p->width || p->target_height <= p->height) return;
        int kx = p->target_width / p->width + (p->target_width % p->width != 0);
        int ky = p->target_height / p->height + (p->target_height % p->height != 0);
        int k = kx < ky ? kx : ky;
        if (k > 4) k = 4;
        while (k > 1 && !output_fits(p, k)) k--;
        if (k <= 1) return;
        linear = 1;
        if (api.version >= 3 && p->can_prescale) {
            nearest_scale = k;
            p->out_width = p->width * k;
            p->out_height = p->height * k;
            written = 1;
        } else written = nearest(p, k);
        break;
    }
    }
    /* A declined frame must leave another present handler's metadata intact. */
    if (written) {
        p->linear = linear;
        if (api.version >= 3) p->nearest_scale = nearest_scale;
    }
}

/* Register finished-frame filtering, accepting older API versions with guarded newer fields. */
int chroisen2r_mod_init(const C2rModApi *host) {
    /* The host treats 0 as success. */
    if (!host || host->version < 1) return -1;
    api = *host;
    api.c2r_on("present", present, NULL);
    return 0;
}
