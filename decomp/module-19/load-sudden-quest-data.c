#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file.h"
/* LoadSuddenQuestData (0x80a8c): copies up to 30 four-byte rows of data/suddensq.dat
 * (a 3-byte header whose bytes 1..2 hold the row count) into SuddenQuestData. */
typedef struct { unsigned char fields[4]; } SuddenQuestRow;
extern SuddenQuestRow SuddenQuestData[30];

extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned);
#endif
void LoadSuddenQuestData(void) {
    unsigned char *data;
    int count;
    int i;
    memset(SuddenQuestData, 0, sizeof(SuddenQuestData));
    FileOpen("data/suddensq.dat", 1);
    data = FilePoint.data;
    count = data[1] + data[2] * 256;
    for (i = 0; i < (count > 30 ? 30 : count); i++) {
        unsigned char *record = data + 3 + i * 4;
        SuddenQuestData[i].fields[0] = record[0];
        SuddenQuestData[i].fields[1] = record[1];
        SuddenQuestData[i].fields[2] = record[2];
        SuddenQuestData[i].fields[3] = record[3];
    }
    FileClose();
}
