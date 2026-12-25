#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/allocation-pointer-api.h"
#include "../include/event.h"
#include "../include/event-state.h"


extern unsigned char DialogLine;

#ifndef C2R_PORT
extern void *memset(void *dest, int value, unsigned size);
#endif

void DialogNewLine(void) {
    if (EventScriptLength > EventScriptPos + 1) {
        unsigned char next = DialogLine + 1;
        unsigned char slot;
        void *allocation;
        void *text;

        DialogLine = next;
        slot = next % 50;
        allocation = pDialog[slot].allocation;
        if (!allocation) {
            /* The allocation path uses the line number without the ring reduction. */
            Alloc(120, &pDialog[next]);
            text = pDialog[DialogLine].data;
            memset(text, 0, 120);
        } else {
            pDialog[slot].data = getDPtr(allocation);
            text = pDialog[DialogLine % 50].data;
            memset(text, 0, 120);
        }
        dialogpos = 0;
        DESet.record.textFastForward = 0;
    }
}
