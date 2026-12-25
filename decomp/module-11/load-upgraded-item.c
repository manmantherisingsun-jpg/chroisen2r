#include "../include/file.h"
#include "../include/item.h"
#include "../include/item-file.h"


extern int FileOpenItemKind(unsigned char kind);
extern void SetItemDataSeparate(struct Item *destination, const void *source, int mode);
/* Preserve the current item's upgrade metadata after decoding a new base item. */
static void CopyItemOptions(struct Item *destination, const struct Item *source) {
    destination->prefix = source->prefix;
    destination->prefixValue = source->prefixValue;
    destination->options[0] = source->options[0];
    destination->options[1] = source->options[1];
    destination->options[2] = source->options[2];
    destination->values[0] = source->values[0];
    destination->values[1] = source->values[1];
    destination->values[2] = source->values[2];
    destination->strengthen = source->strengthen;
}
/* LoadUpgradedItem 0x52f0c, 320 bytes */
void LoadUpgradedItem(struct Item *current, struct Item *lower, struct Item *upper) {
    if (FileOpenItemKind(current->kind)) {
        int count = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
        int index;
        int previous = 0;
        int offset = count * 4 + 1;
        int next = 10000;
        upper->kind = 0;
        lower->kind = 0;
        for (index = 0; index < count; index++) {
            ItemFileRecord *row;
            unsigned kind;
            int level;
            unsigned grade;
            if (index != 0) offset += FilePoint.data[index * 4 - 1];
            row = (ItemFileRecord *)(FilePoint.data + offset);
            kind = row->kind;
            level = row->level[0] + row->level[1] * 256;
            grade = row->grade;
            if (kind == current->kind && grade == current->grade + 1 &&
                next > level && level > current->level) {
                SetItemDataSeparate(upper, row, 2);
                CopyItemOptions(upper, current);
                next = level;
            }
            if (kind == current->kind && grade == current->grade + 1 &&
                previous < level && level < current->level) {
                SetItemDataSeparate(lower, row, 2);
                CopyItemOptions(lower, current);
                previous = level;
            }
        }
    }
}
