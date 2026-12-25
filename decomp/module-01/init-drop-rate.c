#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file.h"
#include "../include/file-state.h"
#include "../include/drop-tables.h"
/* InitDropRate (0x1c208), called by InitGame: loads the three drop tables. */

enum { DROP_FILE_HEADER_SIZE = 3 };

extern _Bool FileOpen(const char *path, int mode);
extern int FileClose(void);
#ifndef C2R_PORT
extern void *memcpy(void *destination, const void *source, unsigned length);
#endif


/* InitDropRate 0x1c208, 232 bytes */
/* Each file is read with one byte cursor that starts after the 3-byte header.
 * The equipment and item files store their rows in the in-memory layout. The
 * material file holds DROP_GROUPS (chance, unused) pairs, then (first item,
 * count) pairs up to the end of the file; MATERIAL_KINDS is not checked. */
void InitDropRate(void)
{
    int index;
    int offset;
    int count;

    FileOpen("data/ndrop1.dat", 1);
    offset = DROP_FILE_HEADER_SIZE;
    for (index = 0; index < DROP_GROUPS; index++) {
        NDrop1[index].chance = FilePoint.data[offset];
        memcpy(NDrop1[index].weights, &FilePoint.data[offset + 1], sizeof(NDrop1[index].weights));
        offset += sizeof(EquipmentDropRow);
    }
    FileClose();

    FileOpen("data/ndrop2.dat", 1);
    offset = DROP_FILE_HEADER_SIZE;
    for (index = 0; index < DROP_GROUPS; index++) {
        NDrop2[index].chance = FilePoint.data[offset];
        memcpy(NDrop2[index].weights, &FilePoint.data[offset + 1], sizeof(NDrop2[index].weights));
        offset += sizeof(ItemDropRow);
    }
    FileClose();

    FileOpen("data/mdrop.dat", 1);
    offset = DROP_FILE_HEADER_SIZE;
    for (index = 0; index < DROP_GROUPS; index++) {
        MDrop.chance[index] = FilePoint.data[offset];
        offset += 2;
    }
    count = (FileSize - offset) / 2;
    for (index = 0; index < count; index++) {
        MDrop.firstItem[index] = FilePoint.data[offset];
        MDrop.count[index] = FilePoint.data[offset + 1];
        offset += 2;
    }
    FileClose();
}
