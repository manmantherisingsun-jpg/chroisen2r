/* FreeMainUI calls FreeStrenthenImage, which lives in another unit so the call stays external. */
#include "../include/image.h"
extern Image24 I_MainUI[10], I_MainUI24[139];
extern void ImageFree(Image24 *slot);
extern void FreeStrenthenImage(void);

/* FreeMainUI 0x29d50, 64 bytes */
void FreeMainUI(void) {
    int index = 0;
    do {
        ImageFree(&I_MainUI[index]);
        index++;
    } while (index != 10);
    index = 0;
    do {
        ImageFree(&I_MainUI24[index]);
        index++;
    } while (index != 139);
    FreeStrenthenImage();
}
