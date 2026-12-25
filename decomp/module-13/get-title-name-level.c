#include "../include/player.h"
#include "../include/menu-globals.h"
struct Title {
    unsigned char kind;
    unsigned char unk_1;
    unsigned short threshold;
    unsigned char unk_4[4];
};



extern struct Title *ptitleval;



/* getTitleNameLevel 0x5f530, 80 bytes */
int getTitleNameLevel(unsigned title) {
    int limit = TitleCount;
    int index = 0;
    int level = 0;
    struct Title *row = ptitleval;

    while (index < limit) {
        if (row->kind == title) {
            unsigned threshold = row->threshold;
            unsigned progress = Xion.record.titleCounts[title];
            if (threshold > progress) {
                break;
            }
            level++;
        }
        index++;
        row++;
    }
    return level;
}
