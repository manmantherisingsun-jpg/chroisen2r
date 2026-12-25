/* Reconstructed from the original game. Not covered by the MIT license: see port/recovered/README.md. */
#ifndef CHROISEN_TEXT_STYLE_H
#define CHROISEN_TEXT_STYLE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { WINE_TEXT_STYLE_CAPACITY = 17, WINE_TEXT_STYLE_SENTINEL = 999 };

typedef enum {
    WINE_TEXT_STYLE_OK,
    WINE_TEXT_STYLE_INVALID_ARGUMENT,
    WINE_TEXT_STYLE_SEGMENT_OVERFLOW,
    WINE_TEXT_STYLE_INVALID_RANGE
} WineTextStyleStatus;

typedef struct {
    int32_t start[WINE_TEXT_STYLE_CAPACITY];
    int32_t end[WINE_TEXT_STYLE_CAPACITY];
    int32_t color[WINE_TEXT_STYLE_CAPACITY];
    int32_t bold[WINE_TEXT_STYLE_CAPACITY];
    uint32_t count;
    int32_t global_color;
    bool fallback;
    bool fallback_bold;
} WineTextStyleResult;

/* Bytes are Native.DrawText's decoded string re-encoded by String.getBytes().
   Empty input bypasses the original parser; callers must handle it separately.
   Failed host bounds checks leave result unchanged. */
WineTextStyleStatus wine_text_style_parse(const uint8_t *bytes, size_t length,
    int32_t caller_color, int32_t initial_global_color, WineTextStyleResult *result);

/* The original treats nonpositive ranges as empty and end 999 as byte length. */
bool wine_text_style_range(const WineTextStyleResult *result, uint32_t index,
    size_t length, size_t *offset, size_t *count);

#endif
