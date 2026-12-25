/* Image free loops below . An index walk lets -Os hoist the end pointer. */
#include "../include/image.h"
extern Image24 I_TouchUI[51], I_Icon[30], I_EnemyTown24[8], I_Default[54], I_Default24[100],
    I_Dungeon24[10], I_Dungeon[3], I_Strenthen[5], I_Strenthen24[5];
extern void ImageFree(Image24 *slot);

/* FreeTouchUI 0x29c54, 32 bytes */
void FreeTouchUI(void) {
    int index = 0;
    do {
        ImageFree(&I_TouchUI[index]);
        index++;
    } while (index != 51);
}

/* FreeIcon 0x2a6c8, 32 bytes */
void FreeIcon(void) {
    int index = 0;
    do {
        ImageFree(&I_Icon[index]);
        index++;
    } while (index != 30);
}

/* FreeDefault 0x298dc, 60 bytes */
void FreeDefault(void) {
    int index = 0;
    do {
        ImageFree(&I_Default[index]);
        index++;
    } while (index != 54);
    index = 0;
    do {
        ImageFree(&I_Default24[index]);
        index++;
    } while (index != 100);
}

/* FreeDungeonUI 0x2a9ec, 64 bytes */
void FreeDungeonUI(void) {
    int index = 0;
    do {
        ImageFree(&I_Dungeon24[index]);
        index++;
    } while (index != 10);
    ImageFree(&I_Dungeon[0]);
    ImageFree(&I_Dungeon[1]);
    ImageFree(&I_Dungeon[2]);
}

/* FreeStrenthenImage 0x29d18, 56 bytes */
void FreeStrenthenImage(void) {
    int index = 0;
    do {
        ImageFree(&I_Strenthen[index]);
        index++;
    } while (index != 5);
    index = 0;
    do {
        ImageFree(&I_Strenthen24[index]);
        index++;
    } while (index != 5);
}
