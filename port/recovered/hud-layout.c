/* Reconstructed from the original game. Not covered by the MIT license: see port/recovered/README.md. */
/* HUD option coordinate initialization and mirroring.
 * Original: TouchUIPosDefaultSet;
 * TouchUIPosL2R.
 */
#include "hud-layout.h"
#include <string.h>

static uint32_t mul(int32_t a, int32_t b) {
    return (uint32_t)a * (uint32_t)b;
}

static int32_t signed_word(uint32_t value) {
    int32_t result;
    memcpy(&result, &value, 4);
    return result;
}

static int32_t proportional(int32_t scale, int32_t factor, int32_t stretch, int32_t divisor) {
    return signed_word(mul(scale, factor) * (uint32_t)stretch) / divisor;
}

static uint16_t half(const uint8_t *p, unsigned slot) {
    p += slot * 2;
    return (uint16_t)(p[0] | (unsigned)p[1] << 8);
}

static void put(uint8_t *p, unsigned slot, uint32_t value) {
    p += slot * 2;
    p[0] = (uint8_t)value;
    p[1] = (uint8_t)(value >> 8);
}

static void copy(uint8_t *p, unsigned to, unsigned from) {
    put(p, to, half(p, from));
}

bool wine_hud_layout(WineHudLayoutOwner *owner, int32_t arrangement, int32_t enlarged) {
    if (!owner || !owner->options || !*owner->options || owner->options_size < 0x58 ||
        !owner->scale || !*owner->scale || !owner->screen_x || !owner->screen_y || !owner->half_x)
        return false;
    const int32_t *scale = *owner->scale;
    uint8_t *p = *owner->options;
    int32_t t = enlarged ? 12 : 10, u = enlarged ? 11 : 10, x, y, s;
    put(p, 12, (uint32_t)proportional(*scale, 52, t, 10));
    y = owner->screen_y(owner->context);
    s = *scale;
    put(p, 13, (uint32_t)y + (uint32_t)proportional(s, 52, t, -10));
    put(p, 14, mul(s, 40));
    y = owner->screen_y(owner->context);
    put(p, 15, (uint32_t)y + mul(*scale, -52));
    x = owner->screen_x(owner->context);
    s = *scale;
    put(p, 18, (uint32_t)x + mul(s, -17));
    put(p, 19, mul(s, 17));
    x = owner->screen_x(owner->context);
    s = *scale;
    put(p, 25, mul(s, 17));
    put(p, 24, (uint32_t)x + mul(s, -60));
    x = owner->screen_x(owner->context);
    s = *scale;
    put(p, 36, (uint32_t)x + mul(s, -102));
    put(p, 37, mul(s, 17));
    put(p, 30, mul(s, 17));
    put(p, 31, mul(s, 17));
    copy(p, 38, 12);
    copy(p, 39, 13);
    copy(p, 40, 16);
    copy(p, 41, 17);
    copy(p, 42, 18);
    copy(p, 43, 19);
    copy(p, 35, 19);
    copy(p, 34, 18);
    x = owner->screen_x(owner->context);
    put(p, 16, (uint32_t)x + (uint32_t)proportional(*scale, arrangement ? 30 : 35, t, -10));
    y = owner->screen_y(owner->context);
    put(p, 17, (uint32_t)y + (uint32_t)proportional(*scale, arrangement ? 30 : 35, t, -10));
    static const int32_t left_x[5] = {105, 99, 80, 53, 20};
    static const int32_t left_y[5] = {0, 39, 72, 94, 102};
    static const int32_t right_x[5] = {117, 85, 57, 36, 19};
    static const int32_t right_y[5] = {20, 46, 76, 109, 142};
    for (unsigned i = 0; i < 5; i++) {
        x = owner->screen_x(owner->context);
        put(p,
            i * 2,
            (uint32_t)x +
                (uint32_t)proportional(
                    *scale, arrangement ? right_x[i] : left_x[i], arrangement ? u : t, -10));
        y = owner->screen_y(owner->context);
        s = *scale;
        uint32_t value = (uint32_t)y;
        if (arrangement)
            value += (uint32_t)proportional(s, right_y[i], t, -10);
        else
            value += (uint32_t)proportional(s, left_y[i], u, -10) +
                     (uint32_t)proportional(s, 20, t, -10);
        put(p, i * 2 + 1, value);
    }
    x = owner->screen_x(owner->context);
    put(p, 22, (uint32_t)x + mul(*scale, arrangement ? -21 : -17));
    y = owner->screen_y(owner->context);
    s = *scale;
    if (!arrangement) {
        put(p, 28, mul(s, 17));
        put(p, 29, mul(s, 65));
        put(p, 32, mul(s, 140));
        put(p, 33, mul(s, 14));
        put(p,
            23,
            (uint32_t)y + (uint32_t)proportional(s, 102, u, -10) +
                (uint32_t)proportional(s, 55, t, -10));
        put(p, 20, 0);
        put(p, 21, 0);
        x = owner->half_x(owner->context);
        put(p, 26, (uint32_t)x + mul(*scale, -55));
        y = owner->screen_y(owner->context);
        s = *scale;
        put(p, 27, (uint32_t)y + mul(s, -90));
        put(p, 10, mul(s, 158));
        put(p, 11, (uint32_t)s);
    } else {
        put(p, 23, (uint32_t)y + mul(s, enlarged ? -91 : -181));
        x = owner->half_x(owner->context);
        put(p, 20, (uint32_t)x + mul(*scale, enlarged ? -70 : -64));
        y = owner->screen_y(owner->context);
        s = *scale;
        put(p, 28, mul(s, 21));
        put(p, 29, mul(s, 21));
        put(p, 21, (uint32_t)y + mul(s, -47));
        x = owner->screen_x(owner->context);
        s = *scale;
        put(p, 32, (uint32_t)x + mul(s, -140));
        put(p, 33, mul(s, 19));
        put(p, 26, 0);
        y = owner->screen_y(owner->context);
        put(p, 27, (uint32_t)y + mul(*scale, -196));
        x = owner->screen_x(owner->context);
        s = *scale;
        put(p, 11, (uint32_t)s);
        put(p, 10, (uint32_t)x + mul(s, -278));
    }
    copy(p, 40, 16);
    copy(p, 41, 17);
    return true;
}

bool wine_hud_mirror(WineHudLayoutOwner *owner) {
    if (!owner || !owner->options || owner->options_size < 0x58 || !owner->scale ||
        !owner->screen_x)
        return false;
    int32_t x = owner->screen_x(owner->context);
    uint8_t *p = *owner->options;
    if (!p)
        return false;
    put(p, 12, (uint32_t)x - half(p, 12));
    static const unsigned slots[] = {14, 16, 18, 0, 2, 4, 6, 8, 22, 24, 28, 36};
    for (unsigned i = 0; i < sizeof(slots) / sizeof(slots[0]); i++) {
        x = owner->screen_x(owner->context);
        put(p, slots[i], (uint32_t)x - half(p, slots[i]));
    }
    x = owner->screen_x(owner->context);
    const int32_t *scale = *owner->scale;
    if (!scale)
        return false;
    put(p, 20, (uint32_t)x + mul(*scale, -124) - half(p, 20));
    x = owner->screen_x(owner->context);
    put(p, 26, (uint32_t)x + mul(*scale, -100) - half(p, 26));
    x = owner->screen_x(owner->context);
    put(p, 10, (uint32_t)x + mul(*scale, -120) - half(p, 10));
    static const unsigned rest[] = {38, 40, 42, 32};
    for (unsigned i = 0; i < sizeof(rest) / sizeof(rest[0]); i++) {
        x = owner->screen_x(owner->context);
        put(p, rest[i], (uint32_t)x - half(p, rest[i]));
    }
    return true;
}
