#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item-banks.h"
/* Extra inventory file IO:
   LoadExInvenData 0x55fb0, SaveExInvenData 0x56020.
   ExinvenData is the 0x86c4-byte bag buffer. The length stays a literal so
   GCC keeps the pool word instead of a size calculation. */

extern intptr_t MC_fsOpen(const char *path, int mode, int extra);
extern void MC_fsClose(intptr_t file);
extern void MC_fsRead(intptr_t file, void *dst, unsigned size);
extern void MC_fsWrite(intptr_t file, const void *src, unsigned size);
extern int IsCorrectFilePointer(intptr_t file);
#ifndef C2R_PORT
extern void *memset(void *dst, int value, unsigned size);
#endif


/* LoadExInvenData 0x55fb0, 112 bytes */
void LoadExInvenData(void) {
#ifdef C2R_PORT
    extern int port_game_storage(int);
    if (port_game_storage(0)) return;
#endif
    intptr_t file = MC_fsOpen("exinven.dat", 1, 1);
    int present = IsCorrectFilePointer(file);
    if (present == 0) {
        memset(ExinvenData.records, present, 0x86c4);
        file = MC_fsOpen("exinven.dat", 8, 1);
        MC_fsWrite(file, ExinvenData.records, 0x86c4);
        MC_fsClose(file);
        file = MC_fsOpen("exinven.dat", 1, 1);
    }
    MC_fsRead(file, ExinvenData.records, 0x86c4);
    MC_fsClose(file);
}

/* SaveExInvenData 0x56020, 48 bytes */
void SaveExInvenData(void) {
#ifdef C2R_PORT
    extern int port_game_storage(int);
    if (port_game_storage(1)) return;
#endif
    intptr_t file = MC_fsOpen("exinven.dat", 8, 1);
    MC_fsWrite(file, ExinvenData.records, 0x86c4);
    MC_fsClose(file);
}
