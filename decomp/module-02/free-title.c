/* FreeTitle calls FreeMainUI, defined in another unit. */
#include "../include/image.h"
extern Image24 I_Title[18], I_Title24[6];
extern void ImageFree(Image24 *slot);
extern void FreeMainUI(void);

/* FreeTitle 0x29d90, 64 bytes */
void FreeTitle(void) {
    int index = 0;
    do {
        ImageFree(&I_Title[index]);
        index++;
    } while (index != 18);
    index = 0;
    do {
        ImageFree(&I_Title24[index]);
        index++;
    } while (index != 6);
    FreeMainUI();
}
