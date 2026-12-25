/* Reconstructed from the original game. Not covered by the MIT license: see port/recovered/README.md. */
/* Transactional span parsing for the original Java text-width grammar.
 * Original owners: WINEgetStrWidth (0x12f80).
 * Borrowed services: Java decoding/metrics remain host-owned; no borrowed native service.
 */
#include "text-width.h"

#include <limits.h>
#include <string.h>

/* Host range projection treats sentinel ends as the input length and empty spans as zero bytes. */
bool wine_text_width_range(const WineTextWidthResult *result,
                           uint32_t index,
                           size_t length,
                           size_t *offset,
                           size_t *count) {
    if (!result || !offset || !count || index >= result->count ||
        index >= WINE_TEXT_WIDTH_CAPACITY || length > INT32_MAX)
        return false;
    int64_t start = result->start[index];
    int64_t end =
        result->end[index] == WINE_TEXT_WIDTH_SENTINEL ? (int64_t)length : result->end[index];
    if (start == WINE_TEXT_WIDTH_SENTINEL || end <= start) {
        *offset = 0;
        *count = 0;
        return true;
    }
    if (start < 0 || end > (int64_t)length)
        return false;
    *offset = (size_t)start;
    *count = (size_t)(end - start);
    return true;
}

/* Java Native.GetStrWidth([BII)I has no ELF address; WINEgetStrWidth (0x12f80) is its JNI caller.
   Parsing stages the result so invalid input cannot publish a partial span table. */
WineTextWidthStatus wine_text_width_parse(const uint8_t *bytes,
                                          size_t length,
                                          int32_t flag,
                                          WineTextWidthResult *result) {
    if (!bytes || !result || !length || length > INT32_MAX)
        return WINE_TEXT_WIDTH_INVALID_ARGUMENT;
    WineTextWidthResult parsed = {0};
    if (flag != 0) {
        parsed.end[0] = (int32_t)length;
        parsed.count = 1;
        *result = parsed;
        return WINE_TEXT_WIDTH_OK;
    }
    parsed.start[0] = parsed.end[0] = WINE_TEXT_WIDTH_SENTINEL;
    size_t position = 0, tail = 0;
    uint32_t slot = 0;
    bool pending = false;
    while (position < length) {
        if (bytes[position] == '|') {
            if (slot >= WINE_TEXT_WIDTH_CAPACITY)
                return WINE_TEXT_WIDTH_SEGMENT_OVERFLOW;
            bool numeric = length - position >= 3 && bytes[position + 1] >= '0' &&
                           bytes[position + 1] <= '9' && bytes[position + 2] >= '0' &&
                           bytes[position + 2] <= '9';
            if (numeric) {
                if (!(position == 0 && slot == 0)) {
                    if (slot == 0) {
                        parsed.start[slot] = 0;
                        parsed.end[slot] = (int32_t)position;
                        ++slot;
                    } else if (pending) {
                        parsed.end[slot] = (int32_t)position;
                        ++slot;
                    }
                }
                if (slot >= WINE_TEXT_WIDTH_CAPACITY)
                    return WINE_TEXT_WIDTH_SEGMENT_OVERFLOW;
                parsed.start[slot] = (int32_t)(position + 3);
                parsed.end[slot] = WINE_TEXT_WIDTH_SENTINEL;
                pending = true;
                position += 3;
                tail = position;
                continue;
            }
            if (parsed.start[slot] != WINE_TEXT_WIDTH_SENTINEL &&
                parsed.end[slot] == WINE_TEXT_WIDTH_SENTINEL) {
                parsed.end[slot] = (int32_t)position;
                ++slot;
                if (position + 1 < length) {
                    if (slot >= WINE_TEXT_WIDTH_CAPACITY)
                        return WINE_TEXT_WIDTH_SEGMENT_OVERFLOW;
                    parsed.start[slot] = (int32_t)(position + 1);
                    parsed.end[slot] = WINE_TEXT_WIDTH_SENTINEL;
                    pending = true;
                } else
                    pending = false;
            } else if (parsed.start[slot] == WINE_TEXT_WIDTH_SENTINEL &&
                       parsed.end[slot] == WINE_TEXT_WIDTH_SENTINEL) {
                if (slot == 0) {
                    parsed.start[slot] = 0;
                    parsed.end[slot] = (int32_t)position;
                    ++slot;
                    if (slot >= WINE_TEXT_WIDTH_CAPACITY)
                        return WINE_TEXT_WIDTH_SEGMENT_OVERFLOW;
                    parsed.start[slot] = (int32_t)(position + 1);
                    parsed.end[slot] = WINE_TEXT_WIDTH_SENTINEL;
                    pending = true;
                }
            } else if (parsed.start[slot] != WINE_TEXT_WIDTH_SENTINEL &&
                       parsed.end[slot] != WINE_TEXT_WIDTH_SENTINEL) {
                ++slot;
                if (slot >= WINE_TEXT_WIDTH_CAPACITY)
                    return WINE_TEXT_WIDTH_SEGMENT_OVERFLOW;
                parsed.start[slot] = (int32_t)(position + 1);
                parsed.end[slot] = WINE_TEXT_WIDTH_SENTINEL;
                pending = true;
            }
            ++position;
            tail = position;
            continue;
        }
        /* Unlike DrawText, tag recognition never changes the tail start. */
        if (length - position >= 3 && bytes[position] == '<' &&
            (bytes[position + 1] == 'b' || bytes[position + 1] == 'r') &&
            bytes[position + 2] == '>')
            position += 3;
        else if (length - position >= 4 && bytes[position] == '<' && bytes[position + 1] == '/' &&
                 (bytes[position + 2] == 'b' || bytes[position + 2] == 'r') &&
                 bytes[position + 3] == '>')
            position += 4;
        else
            ++position;
    }
    if (tail != length) {
        if (slot >= WINE_TEXT_WIDTH_CAPACITY)
            return WINE_TEXT_WIDTH_SEGMENT_OVERFLOW;
        parsed.start[slot] = (int32_t)tail;
        parsed.end[slot] = (int32_t)position;
        ++slot;
    }
    parsed.count = slot;
    parsed.fallback = slot == 0;
    for (uint32_t index = 0; index < slot; ++index) {
        size_t offset, count;
        if (!wine_text_width_range(&parsed, index, length, &offset, &count))
            return WINE_TEXT_WIDTH_INVALID_RANGE;
    }
    *result = parsed;
    return WINE_TEXT_WIDTH_OK;
}
