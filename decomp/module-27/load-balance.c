#include "../include/port-integer.h"
#include "../include/balance.h"
/* LoadBalance (0x93998), called by combat balance initialization. */

extern intptr_t MC_fsOpen(const char *, int, int);
extern int IsCorrectFilePointer(intptr_t );
extern int MC_fsRead(intptr_t , void *, int);
extern void MC_fsClose(intptr_t );
extern _Bool FileOpen(const char *path, int mode);
extern int FileRead(void *, int);
extern void FileClose(void);
/* LoadBalance 0x93998, 176 bytes */
void LoadBalance(void) {
    intptr_t file = MC_fsOpen("BTable.dat", 1, 1);
    if (!IsCorrectFilePointer(file)) {
        FileOpen("data/BTable.dat", 1);
        FileRead(BAL_T.values, 120);
        FileRead(BAL_T.values + 30, 120);
        FileClose();
    } else {
        MC_fsRead(file, BAL_T.values, 120);
        MC_fsRead(file, BAL_T.values + 30, 120);
        MC_fsClose(file);
    }
    int index;
    for (index = 0; index < 30; index++) {
        if (BAL_T.values[index] < -9999) {
            BAL_T.values[index] = -10000;
        }
        if (BAL_T.values[index] > 9999) {
            BAL_T.values[index] = 10000;
        }
        if (BAL_T.values[index + 30] < -9999) {
            BAL_T.values[index + 30] = -10000;
        }
        if (BAL_T.values[index + 30] > 9999) {
            BAL_T.values[index + 30] = 10000;
        }
    }
}
