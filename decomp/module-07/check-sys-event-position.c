/*
 * CheckSysEventPosition: Thumb , 228 bytes.
 *
 * Scans the position-triggered system event table and fires the first row
 * whose tile rectangle contains the player. Kind 3 rows are position events;
 * mode 1 always matches, mode 0 is one-shot and consumed through the player's
 * 32-bit event flag word. The rectangle is exclusive at the far edges.
 */
#include "../include/map.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/event-globals.h"

/* Nine-byte sysev row; the trailing byte is not read by this scan. */
struct SysEventRow {
    unsigned char mode;
    unsigned char kind;
    unsigned char mapLow;
    unsigned char mapHigh;
    unsigned char x;
    unsigned char y;
    unsigned char width;
    unsigned char height;
    unsigned char unk_8;
};

enum {
    SYS_EVENT_ROW_BYTES = 9,
    SYS_EVENT_KIND_POSITION = 3,
    SYS_EVENT_MODE_ALWAYS = 1,
    SYS_EVENT_MODE_ONESHOT = 0,
    SYS_EVENT_TILE = 20,
    SYS_EVENT_FIRST_POSITION_ID = 350,
};

_Static_assert(sizeof(struct SysEventRow) == SYS_EVENT_ROW_BYTES, "sysev row stride");

/* The table allocation record and its loader live outside this unit. */
extern FileAllocation SysEvent;
extern int LoadEvent(int event);

void CheckSysEventPosition(void) {
    int index;
    for (index = 0; index < SysEventCount; index++) {
        struct SysEventRow *row = (struct SysEventRow *)SysEvent.data + index;
        unsigned char x, y, width, height;
        if (row->kind != SYS_EVENT_KIND_POSITION) {
            continue;
        }
        if (row->mode != SYS_EVENT_MODE_ALWAYS &&
            (row->mode != SYS_EVENT_MODE_ONESHOT || (Xion.record.eventFlags >> index & 1))) {
            continue;
        }
        x = row->x;
        y = row->y;
        width = row->width;
        height = row->height;
        if (row->mapLow + row->mapHigh * 256 != cumap.id) {
            continue;
        }
        if (x * SYS_EVENT_TILE >= gEntity.entities[0].x ||
            gEntity.entities[0].x >= (x + width) * SYS_EVENT_TILE ||
            y * SYS_EVENT_TILE >= gEntity.entities[0].y ||
            gEntity.entities[0].y >= (y + height) * SYS_EVENT_TILE) {
            continue;
        }
        Xion.record.eventFlags |= 1u << index;
        LoadEvent(index + SYS_EVENT_FIRST_POSITION_ID);
        return;
    }
}
