#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/image.h"
#include "../include/item-banks.h"
#include "../include/file-state.h"
#include "../include/file.h"
extern intptr_t InData;
extern _Bool FileOpen(const char *path, int mode);
extern void FileRead(void *,int), FileClose(void), ImageFree(Image24 *);
extern intptr_t MC_knlAlloc(int);
extern void MC_knlFree(intptr_t);
extern unsigned char *getDPtr(intptr_t);
extern void WMI_Decode(unsigned char *,int,unsigned short **,void **,short *,short *);
#ifndef C2R_PORT
extern void *memcpy(void *,const void *,unsigned);
#endif
/* LoadSelectItemIcon -- icon.dat has a count followed by (size, offset) word pairs. */
void LoadSelectItemIcon(int count)
{
    int entryCount;
    int size;
    int offset;
    int i;
    for (i = 0; i < 9; i++) {
        ImageFree(&I_SelectedIcon[i]);
    }
    FileOpen("image/icon.dat",1);
    FileRead(&entryCount,4);
    InData = MC_knlAlloc(entryCount * 8);
    FileRead(getDPtr(InData),entryCount * 8);
    for (i = 0; i < count; i++) {
        if (SelectItem.records[i].kind) {
            memcpy(&size,getDPtr(InData) + SelectItem.records[i].icon * 8,4);
            memcpy(&offset,getDPtr(InData) + SelectItem.records[i].icon * 8 + 4,4);
            if (size > 0) {
                WMI_Decode(FilePoint.data + (offset + FilePos),size,
                           &I_SelectedIcon[i].pixels,&I_SelectedIcon[i].allocation,
                           &I_SelectedIcon[i].width,&I_SelectedIcon[i].height);
            }
        }
    }
    MC_knlFree(InData);
    FileClose();
}
