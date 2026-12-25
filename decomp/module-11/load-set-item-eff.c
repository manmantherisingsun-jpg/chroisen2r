#include "../include/port-integer.h"
#include "../include/file-state.h"
#include "../include/file.h"
#include "../include/item-globals.h"
/* LoadSetItemEff (0x4f018), called by item data loading. */
extern int FileOpen(const char *, int);
extern void FileClose(void);

extern unsigned char *pSetItem[];
extern void Alloc(int, void *);
/* LoadSetItemEff 0x4f018, 104 bytes */
void LoadSetItemEff(void) {
    int index;
    FileOpen("data/setitem.dat", 1);
    SetItemCount = FilePoint.data[1];
    Alloc(FileSize - 3, pSetItem);
    for (index = 0; index < FileSize - 3; index++) {
        uintptr_t address = (uintptr_t)FilePoint.data;
        address += index;
        pSetItem[0][index] = *((unsigned char *)address + 3);
    }
    FileClose();
}
