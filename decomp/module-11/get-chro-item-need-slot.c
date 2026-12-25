#include "../include/file.h"
#include "../include/chro-item.h"

int GetChroItemNeedSlot(unsigned kind, int selected) {
    int count;
    int offset;
    int i;
    int match = 0;
    unsigned char *data;
    ChroItemFile *file;
    if (FileOpenItemKind(34) == 0) {
        return -1;
    }
    data = FilePoint.data;
    file = (ChroItemFile *)FilePoint.data;
    count = (file->entries[0].offsetLow + file->entries[0].offsetHigh * 256) >> 2;
    offset = count * 4 + 1;
    for (i = 0; i < count; i++) {
        ChroItemRow *row;
        int slots;
        if (i != 0) {
            ChroItemEntry *entry = file->entries + i;
            unsigned char *length = &(entry - 1)->length;
            offset += *length;
        }
        row = (ChroItemRow *)(data + offset);
        if (kind == row->tab) {
            if (selected == match) {
                /* A nonzero quantity contributes one slot. */
                slots = row->ingredients[0].countLow + row->ingredients[0].countHigh * 256;
                if (slots != 0) {
                    slots = 1;
                    if (row->ingredients[0].kind == 32) {
                        slots = row->ingredients[0].number != 76;
                    }
                }
                if (row->ingredients[1].countLow + row->ingredients[1].countHigh * 256 != 0 &&
                    (row->ingredients[1].kind != 32 || row->ingredients[1].number != 76)) {
                    slots++;
                }
                if (row->ingredients[2].countLow + row->ingredients[2].countHigh * 256 != 0 &&
                    (row->ingredients[2].kind != 32 || row->ingredients[2].number != 76)) {
                    slots++;
                }
                if (row->ingredients[3].countLow + row->ingredients[3].countHigh * 256 != 0 &&
                    (row->ingredients[3].kind != 32 || row->ingredients[3].number != 76)) {
                    slots++;
                }
                if (row->ingredients[4].countLow + row->ingredients[4].countHigh * 256 != 0 &&
                    (row->ingredients[4].kind != 32 || row->ingredients[4].number != 76)) {
                    slots++;
                }
                FileClose();
                return slots;
            }
            match++;
        }
    }
    /* The original leaves the file open when no row matches. */
    return 65535;
}
