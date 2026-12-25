#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#endif

/* HasSaveData 0x20d04. Bit i is set when savei.dat opens.
   The 20-byte name is what makes GCC emit the stack guard. */

#ifndef C2R_PORT
extern int sprintf(char *dst, const char *fmt, ...);
#endif
extern int GetMaxSaveDataSlot(void);
extern intptr_t MC_fsOpen(char *path, int mode, int extra);
extern void MC_fsClose(intptr_t file);
extern int IsCorrectFilePointer(intptr_t file);
extern int WINE_POWER(int base, int exponent);

/* HasSaveData 0x20d04, 108 bytes */
int HasSaveData(void) {
    char name[20];
    int slot;
    int found = 0;
    slot = found;
    while (slot < GetMaxSaveDataSlot()) {
        intptr_t file;
        sprintf(name, "save%d.dat", slot);
        file = MC_fsOpen(name, 1, 1);
        if (IsCorrectFilePointer(file) == 1) {
            MC_fsClose(file);
            found += WINE_POWER(2, slot);
        }
        slot++;
    }
    return found;
}
