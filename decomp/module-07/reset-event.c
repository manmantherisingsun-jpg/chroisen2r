#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/event.h"
#include "../include/event-state.h"
#include "../include/file.h"

extern FileAllocation pDialog[50];

extern unsigned char DialogLine;
extern void Free(FileAllocation *buffer);
extern void Alloc(unsigned size, FileAllocation *buffer);
#ifndef C2R_PORT
extern void *memset(void *data, int value, unsigned size);
#endif
extern int GetScreenSizeY(void);
extern void InitEventDialog(int index);

/* resetEvent 0x3f65c, 128 bytes */
void resetEvent(int flag) {
    int index;

    for (index = 0; index < 50; index++) {
        if (pDialog[index].allocation) {
            Free(&pDialog[index]);
        }
    }
    DESet.record.unk_584 = 0;
    DialogLine = 0;
    Alloc(120, pDialog);
    memset(pDialog[0].data, 0, 120);
    dialogpos = 0;
    DESet.record.screenHeight = GetScreenSizeY();
    if (!flag) {
        int line;
        for (line = 0; line < 85; line++) {
            InitEventDialog(line);
        }
    }
}
