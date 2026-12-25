/* Reconstructed from the original game. Not covered by the MIT license: see port/recovered/README.md. */
#ifndef CHROISEN_TEXT_PAINT_H
#define CHROISEN_TEXT_PAINT_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "text-style.h"
enum { WINE_TEXT_PAINT_COMMANDS = 256, WINE_TEXT_PAINT_CACHE = 30 };
typedef struct {
    uint32_t color;
    float text_size;
    bool text_size_set, anti_alias, shadow_set;
    float shadow_radius, shadow_dx, shadow_dy;
    uint32_t shadow_color;
} WineTextPaint;
typedef struct {
    bool occupied;
    int32_t kind, length, global_color;
    uint32_t width, height, capacity;
} WineTextPaintSlot;
typedef struct {
    bool paint_created;
    WineTextPaint paint;
    int32_t global_color, length, last_pos;
    WineTextStyleResult parser;
    bool parser_set;
    WineTextPaintSlot slots[WINE_TEXT_PAINT_CACHE];
} WineTextPaintState;
typedef enum {
    WINE_TEXT_PAINT_NEW, WINE_TEXT_PAINT_ALIGN_LEFT, WINE_TEXT_PAINT_ANTIALIAS,
    WINE_TEXT_PAINT_SIZE, WINE_TEXT_PAINT_MEASURE, WINE_TEXT_PAINT_BITMAP,
    WINE_TEXT_PAINT_BUFFER, WINE_TEXT_PAINT_CANVAS, WINE_TEXT_PAINT_CLEAR,
    WINE_TEXT_PAINT_COLOR, WINE_TEXT_PAINT_ARGB, WINE_TEXT_PAINT_SHADOW,
    WINE_TEXT_PAINT_DRAW, WINE_TEXT_PAINT_COPY, WINE_TEXT_PAINT_POSITION,
    WINE_TEXT_PAINT_ARRAY
} WineTextPaintOp;
typedef struct {
    WineTextPaintOp op;
    size_t offset, count;
    float values[4];
    int32_t integers[4];
    WineTextPaint paint;
} WineTextPaintCommand;
typedef struct {
    WineTextPaintCommand commands[WINE_TEXT_PAINT_COMMANDS];
    uint32_t count, slot, width, height, capacity;
    WineTextPaintState after;
} WineTextPaintPlan;
typedef struct {
    const uint8_t *bytes;
    size_t length;
    int32_t caller_color, kind, alignment, x, background;
} WineTextPaintArgs;
typedef bool (*WineTextPaintMeasure)(void *context, const uint8_t *bytes,
    size_t length, size_t offset, size_t count, const WineTextPaint *paint,
    float *width);
typedef enum {
    WINE_TEXT_PAINT_OK, WINE_TEXT_PAINT_INVALID_ARGUMENT,
    WINE_TEXT_PAINT_PARSER_REFUSED, WINE_TEXT_PAINT_METRIC_REFUSED,
    WINE_TEXT_PAINT_ALLOCATION_REFUSED, WINE_TEXT_PAINT_PLAN_OVERFLOW
} WineTextPaintStatus;
void wine_text_paint_init(WineTextPaintState *state);
/* Decoded UTF8 bytes, explicit length, including NUL. Segment decoding and
   float32 platform measurement belong to the supplied metric service. Success
   stages all commands/state in plan; caller commits plan.after after replay. */
WineTextPaintStatus wine_text_paint_plan(const WineTextPaintState *state,
    const WineTextPaintArgs *args, WineTextPaintMeasure measure,
    void *context, WineTextPaintPlan *plan);
#endif
