#include "../include/image.h"
#include "../include/file-state.h"
#include "../include/file.h"
extern int getNormalColor(int color);
extern void TextDraw_OL(int x, int y, int text, int primary, int secondary, int zero, int extra, int tail);


extern int FileOpen(const char *path, int mode);
extern void FileClose(void);
extern void WMI_Decode(unsigned char *point, int size, unsigned char *image, unsigned char *at4, unsigned char *at8, unsigned char *at10);

/* ImageLoad 0x451b8, 64 bytes */
void ImageLoad(Image24 *image, const char *path) {
    if (FileOpen(path, 1) > 0) {
        WMI_Decode(FilePoint.data, FileSize, (void *)&image->pixels, (void *)&image->palette, (void *)&image->unsignedWidth,
                   (void *)&image->unsignedHeight);
        FileClose();
    }
}
