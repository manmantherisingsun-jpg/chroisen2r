#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file-state.h"
#include "../include/file.h"
#include "../include/image.h"
#include "../include/item-icon-state.h"
#include "../include/item-tables.h"
#include "../include/player.h"
#include "../include/selected-items.h"
#include "../include/skill.h"

extern Image24 I_SHORTCUT[10];

extern _Bool FileOpen(const char *path, int mode);
extern int FileRead(void *, unsigned);
extern void FileClose(void), MC_knlFree(intptr_t);
extern intptr_t MC_knlAlloc(unsigned);
#ifdef C2R_PORT
extern void *getDPtr(intptr_t);
#else
extern void *getDPtr(intptr_t), *memcpy(void *, const void *, unsigned);
#endif
extern int WMI_Decode(unsigned char *, int, void *, void *, void *, void *);
extern int GetItemSlotNum(int kind, int number);

/* LoadShortCutImage 0x5aa78, 820 bytes: one shortcut slot, or all ten when slot >= 10. */
void LoadShortCutImage(int slot) {
    int entryCount;
    int size;
    int offset;
    int index;
    if (slot >= 10) {
        FileOpen("image/skilicon.dat", 1);
        FileRead(&entryCount, 4);
        InData = MC_knlAlloc(entryCount * 8);
        FileRead(getDPtr(InData), entryCount * 8);
        for (index = 0; index < 10; index++) {
            Image24 *image = &I_SHORTCUT[index];
            if (ShortCutInfoKind[index] == 1) {
                unsigned char number = ShortCutInfoNumber[index];
                int group = (unsigned char)(number / 50);
                if (group < 4) {
                    memcpy(&size, (unsigned char *)getDPtr(InData) + pSkill.groups[group][(unsigned char)(number % 50)].icon * 8, 4);
                    memcpy(&offset, (unsigned char *)getDPtr(InData) + pSkill.groups[group][(unsigned char)(number % 50)].icon * 8 + 4, 4);
                    if (size > 0) {
                        WMI_Decode(FilePoint.data + (offset + FilePos), size, &image->pixels,
                                   &image->palette, &image->width, &image->height);
                    }
                }
            }
        }
        MC_knlFree(InData);
        FileClose();
        FileOpen("image/icon.dat", 1);
        FileRead(&entryCount, 4);
        InData = MC_knlAlloc(entryCount * 8);
        FileRead(getDPtr(InData), entryCount * 8);
        for (index = 0; index < 10; index++) {
            Image24 *image = &I_SHORTCUT[index];
            int itemSlot;
            if (ShortCutInfoKind[index] == 2 && (itemSlot = GetItemSlotNum(32, ShortCutInfoNumber[index])) >= 0) {
                unsigned short icon = Xion.record.items[itemSlot].icon;
                memcpy(&size, (unsigned char *)getDPtr(InData) + icon * 8, 4);
                memcpy(&offset, (unsigned char *)getDPtr(InData) + icon * 8 + 4, 4);
                if (size > 0) {
                    WMI_Decode(FilePoint.data + (offset + FilePos), size, &image->pixels,
                               &image->palette, &image->width, &image->height);
                }
            }
        }
        MC_knlFree(InData);
        FileClose();
    } else {
        if (slot < 0)
            return;
        if (ShortCutInfoKind[slot] == 1) {
            unsigned char number = ShortCutInfoNumber[slot];
            int group = (unsigned char)(number / 50);
            FileOpen("image/skilicon.dat", 1);
            FileRead(&entryCount, 4);
            InData = MC_knlAlloc(entryCount * 8);
            FileRead(getDPtr(InData), entryCount * 8);
            memcpy(&size, (unsigned char *)getDPtr(InData) + pSkill.groups[group][(unsigned char)(number % 50)].icon * 8, 4);
            memcpy(&offset, (unsigned char *)getDPtr(InData) + pSkill.groups[group][(unsigned char)(number % 50)].icon * 8 + 4, 4);
            if (size > 0) {
                WMI_Decode(FilePoint.data + (offset + FilePos), size, &I_SHORTCUT[slot].pixels,
                           &I_SHORTCUT[slot].palette, &I_SHORTCUT[slot].width, &I_SHORTCUT[slot].height);
            }
            MC_knlFree(InData);
            FileClose();
        } else if (ShortCutInfoKind[slot] == 2) {
            FileOpen("image/icon.dat", 1);
            FileRead(&entryCount, 4);
            InData = MC_knlAlloc(entryCount * 8);
            FileRead(getDPtr(InData), entryCount * 8);
            memcpy(&size, (unsigned char *)getDPtr(InData) + pSelectedItem.items[0]->icon * 8, 4);
            memcpy(&offset, (unsigned char *)getDPtr(InData) + pSelectedItem.items[0]->icon * 8 + 4, 4);
            if (size > 0) {
                WMI_Decode(FilePoint.data + (offset + FilePos), size, &I_SHORTCUT[slot].pixels,
                           &I_SHORTCUT[slot].palette, &I_SHORTCUT[slot].width, &I_SHORTCUT[slot].height);
            }
            MC_knlFree(InData);
            FileClose();
        }
    }
}
