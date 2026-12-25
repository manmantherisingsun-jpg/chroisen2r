/* Reconstructed from the original game. Not covered by the MIT license: see port/recovered/README.md. */
/* Bounded DrawText command planning and deferred paint/cache state.
 * Original Java owner: Native.DrawText([BIIIII)[B; no standalone ELF address.
 */
#include "text-paint.h"
#include <limits.h>
#include <math.h>
#include <string.h>

/* Command builder and defined numeric conversion. */

typedef struct {
    WineTextPaintPlan plan;
    WineTextPaintStatus status;
    WineTextPaintMeasure measure;
    void *context;
    const WineTextPaintArgs *args;
} Builder;

/* Interpret packed paint color or coordinate bits as signed 32-bit values. */
static int32_t signed_bits(uint32_t bits) {
    return bits <= INT32_MAX ? (int32_t)bits : (int32_t)((int64_t)bits - INT64_C(4294967296));
}

/* Convert finite paint metrics to Java-style integer bounds before truncating the fractional part. */
static int32_t to_int(float value) {
    if (value >= 2147483648.0f)
        return INT32_MAX;
    if (value <= -2147483648.0f)
        return INT32_MIN;
    return (int32_t)value;
}

/* Append a text paint command with the current paint snapshot; latch overflow instead of exceeding the fixed plan. */
static WineTextPaintCommand *emit(Builder *builder, WineTextPaintOp op) {
    if (builder->plan.count == WINE_TEXT_PAINT_COMMANDS) {
        builder->status = WINE_TEXT_PAINT_PLAN_OVERFLOW;
        return NULL;
    }
    WineTextPaintCommand *command = &builder->plan.commands[builder->plan.count++];
    command->op = op;
    command->paint = builder->plan.after.paint;
    return command;
}

/* Append one integer-valued paint command if the plan still has capacity. */
static void integer_command(Builder *builder, WineTextPaintOp op, int32_t bits) {
    WineTextPaintCommand *command = emit(builder, op);
    if (command)
        command->integers[0] = bits;
}

/* Update deferred text size and append its paint command. */
static void size_command(Builder *builder, float value) {
    builder->plan.after.paint.text_size = value;
    builder->plan.after.paint.text_size_set = true;
    WineTextPaintCommand *command = emit(builder, WINE_TEXT_PAINT_SIZE);
    if (command)
        command->values[0] = value;
}

/* Update deferred paint color and append the signed color command. */
static void color_command(Builder *builder, uint32_t value) {
    builder->plan.after.paint.color = value;
    integer_command(builder, WINE_TEXT_PAINT_COLOR, signed_bits(value));
}

/* Original palette selection and packed-color expansion. */

static void foreground(Builder *builder, int32_t color) {
    static const uint32_t palette[22] = {
        UINT32_C(0xffeabd7f), UINT32_C(0xffffffff), UINT32_C(0xff4af7ff), UINT32_C(0xfffff569),
        UINT32_C(0xfff7941d), UINT32_C(0xff9cff08), UINT32_C(0xffc887fa), UINT32_C(0xffff5500),
        UINT32_C(0xfff5989d), UINT32_C(0xff000000), UINT32_C(0xffff00ff), UINT32_C(0xff92278f),
        UINT32_C(0xfffbaf5d), UINT32_C(0xff15eca6), UINT32_C(0xff662d91), UINT32_C(0xfffef200),
        UINT32_C(0xffa8a8a8), UINT32_C(0xff382810), UINT32_C(0xff786478), UINT32_C(0xffc8f898),
        UINT32_C(0xffc8c8c8), UINT32_C(0xff0000ff)};
    if (color >= 0 && color < 22) {
        color_command(builder, palette[color]);
        return;
    }
    uint32_t bits = (uint32_t)color;
    int32_t channels[4] = {255,
                           (int32_t)((bits & 0xf800u) >> 8) + 4,
                           (int32_t)((bits & 0x7e0u) >> 3) + 2,
                           (int32_t)((bits & 31u) << 3) + 4};
    builder->plan.after.paint.color = UINT32_C(0xff000000) | ((uint32_t)channels[1] << 16) |
                                      ((uint32_t)channels[2] << 8) | (uint32_t)channels[3];
    WineTextPaintCommand *command = emit(builder, WINE_TEXT_PAINT_ARGB);
    if (command)
        memcpy(command->integers, channels, sizeof(channels));
}

/* Paint snapshots, drawing and supplied metric calls. */

static void shadow(Builder *builder, float radius, uint32_t color) {
    WineTextPaint *paint = &builder->plan.after.paint;
    paint->shadow_set = true;
    paint->shadow_radius = radius;
    paint->shadow_dx = paint->shadow_dy = 1.0f;
    paint->shadow_color = color;
    WineTextPaintCommand *command = emit(builder, WINE_TEXT_PAINT_SHADOW);
    if (command) {
        command->values[0] = radius;
        command->values[1] = command->values[2] = 1.0f;
        command->integers[0] = signed_bits(color);
    }
}

/* Append one bounded text-span draw request at the supplied coordinates. */
static void draw(Builder *builder, size_t offset, size_t count, int32_t x, int32_t y) {
    WineTextPaintCommand *command = emit(builder, WINE_TEXT_PAINT_DRAW);
    if (command) {
        command->offset = offset;
        command->count = count;
        command->values[0] = (float)x;
        command->values[1] = (float)y;
    }
}

/* Ask the supplied metric owner for a text width; reject refused or nonfinite results before recording the command. */
static bool measure(Builder *builder, size_t offset, size_t count, int32_t *value) {
    float width = 0;
    if (!builder->measure(builder->context,
                          builder->args->bytes,
                          builder->args->length,
                          offset,
                          count,
                          &builder->plan.after.paint,
                          &width) ||
        !isfinite(width)) {
        builder->status = WINE_TEXT_PAINT_METRIC_REFUSED;
        return false;
    }
    WineTextPaintCommand *command = emit(builder, WINE_TEXT_PAINT_MEASURE);
    if (!command)
        return false;
    command->offset = offset;
    command->count = count;
    command->values[0] = width;
    *value = to_int(width);
    return true;
}

/* Plan the four black outline draws around a text span in the original order. */
static void outlines(Builder *builder, size_t offset, size_t count, int32_t x, int32_t y) {
    color_command(builder, UINT32_C(0xff000000));
    draw(builder, offset, count, signed_bits((uint32_t)x + 1), y);
    draw(builder, offset, count, x, y + 1);
    draw(builder, offset, count, signed_bits((uint32_t)x - 1), y);
    draw(builder, offset, count, x, y - 1);
}

/* Constructor state and transactional plan publication. */

void wine_text_paint_init(WineTextPaintState *state) {
    if (!state)
        return;
    memset(state, 0, sizeof(*state));
    state->global_color = -1;
}

/* Plan Native.DrawText([BIIIII)[B commands and resulting cache state; Java owner, with no standalone ELF address. */
WineTextPaintStatus wine_text_paint_plan(const WineTextPaintState *state,
                                         const WineTextPaintArgs *args,
                                         WineTextPaintMeasure metric,
                                         void *context,
                                         WineTextPaintPlan *plan) {
    if (!state || !args || !metric || !plan || (!args->bytes && args->length) ||
        args->length > INT32_MAX || state->last_pos < 0 || state->last_pos > 30)
        return WINE_TEXT_PAINT_INVALID_ARGUMENT;
    Builder builder;
    memset(&builder, 0, sizeof(builder));
    builder.plan.after = *state;
    builder.args = args;
    builder.measure = metric;
    builder.context = context;
    uint32_t slot = 30;
    for (uint32_t i = 0; i < 30; ++i)
        if (!state->slots[i].occupied) {
            slot = i;
            break;
        }
    if (slot == 30)
        slot = state->last_pos == 30 ? 0 : (uint32_t)state->last_pos;
    builder.plan.slot = slot;
    if (!state->paint_created) {
        memset(&builder.plan.after.paint, 0, sizeof(builder.plan.after.paint));
        builder.plan.after.paint.color = UINT32_C(0xff000000);
        builder.plan.after.paint_created = true;
        emit(&builder, WINE_TEXT_PAINT_NEW);
        emit(&builder, WINE_TEXT_PAINT_ALIGN_LEFT);
        builder.plan.after.paint.anti_alias = true;
        integer_command(&builder, WINE_TEXT_PAINT_ANTIALIAS, 1);
        size_command(&builder, 20.0f);
    }
    float text_size = args->kind == 2 ? 20.0f : args->kind == 3 ? 17.0f : 14.0f;
    int32_t baseline = args->kind == 2 ? 19 : 20;
    if (builder.plan.after.paint.text_size != text_size)
        size_command(&builder, text_size);
    int32_t raw_width;
    if (!measure(&builder, 0, args->length, &raw_width))
        return builder.status;
    uint32_t bitmap_width = (uint32_t)raw_width + 20u;
    if (!bitmap_width || bitmap_width > INT32_MAX || bitmap_width > INT32_MAX / 96u)
        return WINE_TEXT_PAINT_ALLOCATION_REFUSED;
    builder.plan.width = bitmap_width;
    builder.plan.height = 24;
    builder.plan.capacity = bitmap_width * 96;
    WineTextPaintCommand *command = emit(&builder, WINE_TEXT_PAINT_BITMAP);
    if (command) {
        command->integers[0] = (int32_t)bitmap_width;
        command->integers[1] = 24;
    }
    integer_command(&builder, WINE_TEXT_PAINT_BUFFER, (int32_t)builder.plan.capacity);
    command = emit(&builder, WINE_TEXT_PAINT_CANVAS);
    if (command) {
        command->integers[0] = (int32_t)bitmap_width;
        command->integers[1] = 24;
    }
    integer_command(&builder, WINE_TEXT_PAINT_CLEAR, 0);
    builder.plan.after.last_pos = (int32_t)slot + 1;
    if (args->length) {
        WineTextStyleResult parsed;
        if (wine_text_style_parse(
                args->bytes, args->length, args->caller_color, state->global_color, &parsed) !=
            WINE_TEXT_STYLE_OK)
            return WINE_TEXT_PAINT_PARSER_REFUSED;
        builder.plan.after.parser = parsed;
        builder.plan.after.parser_set = true;
        builder.plan.after.global_color = parsed.global_color;
        if (!parsed.count) {
            int32_t width;
            if (!measure(&builder, 0, args->length, &width))
                return builder.status;
            builder.plan.after.length = width;
            if (args->kind == 1)
                outlines(&builder, 0, args->length, 0, baseline);
            foreground(&builder, args->caller_color);
            if (args->kind != 1) {
                if (parsed.fallback_bold)
                    color_command(&builder, UINT32_C(0xffff0000));
                shadow(&builder, parsed.fallback_bold ? 1.5f : 1.0f, UINT32_C(0xff000000));
            }
            draw(&builder,
                 0,
                 args->length,
                 0,
                 baseline + (args->kind != 1 && parsed.fallback_bold ? 1 : 0));
        } else {
            size_t offsets[17], counts[17];
            int32_t widths[17];
            uint32_t total = 0;
            for (uint32_t i = 0; i < parsed.count; ++i) {
                if (!wine_text_style_range(&parsed, i, args->length, &offsets[i], &counts[i]))
                    return WINE_TEXT_PAINT_PARSER_REFUSED;
                if (!measure(&builder, offsets[i], counts[i], &widths[i]))
                    return builder.status;
                total += (uint32_t)widths[i];
            }
            uint32_t x = 0;
            for (uint32_t i = 0; i < parsed.count; ++i) {
                if (args->kind == 1)
                    outlines(&builder, offsets[i], counts[i], signed_bits(x), baseline);
                foreground(&builder, parsed.color[i]);
                if (args->kind != 1)
                    shadow(&builder, parsed.bold[i] == 1 ? 1.5f : 1.0f, UINT32_C(0xc0000000));
                draw(&builder,
                     offsets[i],
                     counts[i],
                     signed_bits(x),
                     baseline + (args->kind != 1 && parsed.bold[i] == 1 ? 1 : 0));
                x += (uint32_t)widths[i];
            }
            builder.plan.after.length = signed_bits(total);
        }
    }
    /* DrawText caches the retained length even for empty input; clearing it
       here would change later cache consumers. Publish only a complete plan. */
    WineTextPaintSlot *cached = &builder.plan.after.slots[slot];
    *cached = (WineTextPaintSlot){true,
                                  args->kind,
                                  builder.plan.after.length,
                                  builder.plan.after.global_color,
                                  builder.plan.width,
                                  builder.plan.height,
                                  builder.plan.capacity};
    integer_command(&builder, WINE_TEXT_PAINT_COPY, (int32_t)builder.plan.capacity);
    integer_command(&builder, WINE_TEXT_PAINT_POSITION, 0);
    integer_command(&builder, WINE_TEXT_PAINT_ARRAY, (int32_t)builder.plan.capacity);
    if (builder.status != WINE_TEXT_PAINT_OK)
        return builder.status;
    *plan = builder.plan;
    return WINE_TEXT_PAINT_OK;
}
