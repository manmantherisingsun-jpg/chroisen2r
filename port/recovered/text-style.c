/* Reconstructed from the original game. Not covered by the MIT license: see port/recovered/README.md. */
/* DrawText byte-style segments and bounded range validation.
 * Original Java owner: Native.DrawText([BIIIII)[B; no standalone ELF address.
 */
#include "text-style.h"

#include <limits.h>
#include <string.h>

/* Byte tags are matched before advancing the parser cursor. */

static bool
token(const uint8_t *bytes, size_t length, size_t position, const char *tag, size_t tag_length) {
    return length - position >= tag_length && memcmp(bytes + position, tag, tag_length) == 0;
}

/* Sentinel-aware segment ranges used by the host renderer. */

bool wine_text_style_range(const WineTextStyleResult *result,
                           uint32_t index,
                           size_t length,
                           size_t *offset,
                           size_t *count) {
    if (!result || !offset || !count || index >= result->count ||
        index >= WINE_TEXT_STYLE_CAPACITY || length > INT32_MAX)
        return false;
    int64_t start = result->start[index];
    int64_t end =
        result->end[index] == WINE_TEXT_STYLE_SENTINEL ? (int64_t)length : result->end[index];
    if (start == WINE_TEXT_STYLE_SENTINEL || end <= start) {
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

/* Segment parsing publishes the staged result only after all ranges validate. */

WineTextStyleStatus wine_text_style_parse(const uint8_t *bytes,
                                          size_t length,
                                          int32_t caller_color,
                                          int32_t initial_global_color,
                                          WineTextStyleResult *result) {
    if (!bytes || !result || !length || length > INT32_MAX)
        return WINE_TEXT_STYLE_INVALID_ARGUMENT;
    WineTextStyleResult parsed = {0};
    parsed.start[0] = parsed.end[0] = parsed.color[0] = WINE_TEXT_STYLE_SENTINEL;
    parsed.global_color = initial_global_color;
    size_t position = 0, text_tail = 0;
    uint32_t segment_slot = 0;
    bool bold = false, segment_pending = false, has_prefix_tag = false;

    while (position < length) {
        if (bytes[position] == '|') {
            if (segment_slot >= WINE_TEXT_STYLE_CAPACITY)
                return WINE_TEXT_STYLE_SEGMENT_OVERFLOW;
            bool numeric_color = length - position >= 3 && bytes[position + 1] >= '0' &&
                                 bytes[position + 1] <= '9' && bytes[position + 2] >= '0' &&
                                 bytes[position + 2] <= '9';
            if (numeric_color) {
                int32_t color = (bytes[position + 1] - '0') * 10 + bytes[position + 2] - '0';
                if (!(position == 0 && segment_slot == 0)) {
                    if (segment_slot == 0 && !has_prefix_tag) {
                        parsed.start[segment_slot] = 0;
                        parsed.end[segment_slot] = (int32_t)position;
                        parsed.color[segment_slot] =
                            parsed.global_color == -1 ? caller_color : parsed.global_color;
                        if (bold)
                            parsed.bold[segment_slot] = 1;
                        ++segment_slot;
                    } else if (segment_pending) {
                        parsed.end[segment_slot] = (int32_t)position;
                        parsed.color[segment_slot] = caller_color;
                        ++segment_slot;
                    }
                    has_prefix_tag = false;
                }
                if (segment_slot >= WINE_TEXT_STYLE_CAPACITY)
                    return WINE_TEXT_STYLE_SEGMENT_OVERFLOW;
                parsed.start[segment_slot] = (int32_t)(position + 3);
                parsed.end[segment_slot] = WINE_TEXT_STYLE_SENTINEL;
                parsed.color[segment_slot] = color;
                if (bold)
                    parsed.bold[segment_slot] = 1;
                parsed.global_color = color;
                segment_pending = true;
                position += 3;
                text_tail = position;
                continue;
            }

            if (parsed.start[segment_slot] != WINE_TEXT_STYLE_SENTINEL &&
                parsed.end[segment_slot] == WINE_TEXT_STYLE_SENTINEL) {
                parsed.end[segment_slot] = (int32_t)position;
                ++segment_slot;
                if (position + 1 < length) {
                    if (segment_slot >= WINE_TEXT_STYLE_CAPACITY)
                        return WINE_TEXT_STYLE_SEGMENT_OVERFLOW;
                    parsed.start[segment_slot] = (int32_t)(position + 1);
                    parsed.end[segment_slot] = WINE_TEXT_STYLE_SENTINEL;
                    parsed.color[segment_slot] = caller_color;
                    if (bold)
                        parsed.bold[segment_slot] = 1;
                    segment_pending = true;
                } else
                    segment_pending = false;
            } else if (parsed.start[segment_slot] == WINE_TEXT_STYLE_SENTINEL &&
                       parsed.end[segment_slot] == WINE_TEXT_STYLE_SENTINEL) {
                if (segment_slot == 0) {
                    parsed.start[segment_slot] = 0;
                    parsed.end[segment_slot] = (int32_t)position;
                    parsed.color[segment_slot] =
                        parsed.global_color == -1 ? 9 : parsed.global_color;
                    if (bold)
                        parsed.bold[segment_slot] = 1;
                    ++segment_slot;
                    if (segment_slot >= WINE_TEXT_STYLE_CAPACITY)
                        return WINE_TEXT_STYLE_SEGMENT_OVERFLOW;
                    parsed.start[segment_slot] = (int32_t)(position + 1);
                    parsed.end[segment_slot] = WINE_TEXT_STYLE_SENTINEL;
                    parsed.color[segment_slot] = WINE_TEXT_STYLE_SENTINEL;
                    if (bold)
                        parsed.bold[segment_slot] = 1;
                    segment_pending = true;
                }
            } else if (parsed.start[segment_slot] != WINE_TEXT_STYLE_SENTINEL &&
                       parsed.end[segment_slot] != WINE_TEXT_STYLE_SENTINEL) {
                ++segment_slot;
                if (segment_slot >= WINE_TEXT_STYLE_CAPACITY)
                    return WINE_TEXT_STYLE_SEGMENT_OVERFLOW;
                parsed.start[segment_slot] = (int32_t)(position + 1);
                parsed.end[segment_slot] = WINE_TEXT_STYLE_SENTINEL;
                parsed.color[segment_slot] = caller_color;
                if (bold)
                    parsed.bold[segment_slot] = 1;
                segment_pending = true;
            }
            ++position;
            text_tail = position;
            parsed.global_color = -1;
            continue;
        }
        if (token(bytes, length, position, "<b>", 3) || token(bytes, length, position, "<r>", 3)) {
            if (bytes[position + 1] == 'b')
                bold = true;
            position += 3;
            text_tail = position;
            if (segment_slot == 0)
                has_prefix_tag = true;
            continue;
        }
        if (token(bytes, length, position, "</b>", 4) ||
            token(bytes, length, position, "</r>", 4)) {
            if (bytes[position + 2] == 'b')
                bold = false;
            position += 4;
            text_tail = position;
            continue;
        }
        ++position;
        has_prefix_tag = false;
    }
    if (text_tail != length) {
        if (segment_slot >= WINE_TEXT_STYLE_CAPACITY)
            return WINE_TEXT_STYLE_SEGMENT_OVERFLOW;
        parsed.start[segment_slot] = (int32_t)text_tail;
        parsed.end[segment_slot] = (int32_t)position;
        parsed.color[segment_slot] = parsed.global_color == -1 ? caller_color : parsed.global_color;
        if (bold)
            parsed.bold[segment_slot] = 1;
        ++segment_slot;
    }
    parsed.count = segment_slot;
    parsed.fallback = segment_slot == 0;
    parsed.fallback_bold = bold;
    for (uint32_t index = 0; index < segment_slot; ++index) {
        size_t offset, count;
        if (!wine_text_style_range(&parsed, index, length, &offset, &count))
            return WINE_TEXT_STYLE_INVALID_RANGE;
    }
    *result = parsed;
    return WINE_TEXT_STYLE_OK;
}
