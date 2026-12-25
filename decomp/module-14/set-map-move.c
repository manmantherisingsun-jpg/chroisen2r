#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/map.h"
#include "../include/map-move.h"
#include "../include/file.h"





/* File rows are packed; the runtime array keeps the native halfword alignment. */
_Static_assert(sizeof(MapMoveRecord) == 15, "packed map transition stride");
_Static_assert(sizeof(MapMove) == 16, "runtime map transition stride");
_Static_assert(sizeof(MapMoveFile) == 3, "map transition file header");
extern int gMapMoveCount;



extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned), *memset(void *, int, unsigned);
#endif
/* SetMapMove 0x64b2c, 160 bytes */
void SetMapMove(void) {
    MapMoveRecord *records;
    MapMoveFile *file;
    MapMove *moves;
    int count;
    MapMove row;
    int index;
    gMapMoveCount = 0;
    FileOpen("data/mapmove.dat", 1);
    file = (MapMoveFile *)FilePoint.data;
    count = file->countLow + file->countHigh * 256;
    records = file->records;
    /* The original clears packed bytes but stores records with an aligned stride. */
    memset(gMapMove.records, 0, 150);
    moves = gMapMove.records;
    for (index = 0; index < count; index++) {
        memcpy(&row, &records[index], 15);
        if (row.map == cumap.id) {
            int current = gMapMoveCount;
            memcpy(&moves[current], &row, 15);
            gMapMoveCount = current + 1;
        }
    }
    FileClose();
}
