/* Reconstructed from the original game. Not covered by the MIT license: see port/recovered/README.md. */
#ifndef CHROISEN_TEXT_WIDTH_H
#define CHROISEN_TEXT_WIDTH_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { WINE_TEXT_WIDTH_CAPACITY = 17, WINE_TEXT_WIDTH_SENTINEL = 999 };
typedef enum {
    WINE_TEXT_WIDTH_OK,
    WINE_TEXT_WIDTH_INVALID_ARGUMENT,
    WINE_TEXT_WIDTH_SEGMENT_OVERFLOW,
    WINE_TEXT_WIDTH_INVALID_RANGE
} WineTextWidthStatus;
typedef struct {
    int32_t start[WINE_TEXT_WIDTH_CAPACITY];
    int32_t end[WINE_TEXT_WIDTH_CAPACITY];
    uint32_t count;
    bool fallback;
} WineTextWidthResult;

/* Input is the decoded Java string re-encoded by default getBytes(). Empty
   strings bypass parsing in the original. Failure leaves result unchanged. */
WineTextWidthStatus wine_text_width_parse(const uint8_t *bytes, size_t length,
    int32_t flag, WineTextWidthResult *result);
bool wine_text_width_range(const WineTextWidthResult *result, uint32_t index,
    size_t length, size_t *offset, size_t *count);

#endif
