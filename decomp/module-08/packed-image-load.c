#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file-state.h"
#include "../include/file.h"
#include "../include/image.h"
/* PackedImageLoad (0x45230), PackedAlphaImageLoad (0x452ec): image table readers.
 * Shared resource loaders call these with the maximum destination count. */
extern void *InData;


extern _Bool FileOpen(const char *path, int mode);
extern int FileRead(void *, unsigned);
extern void FileClose(void), MC_knlFree(void *);
#ifdef C2R_PORT
extern void *MC_knlAlloc(unsigned), *getDPtr(void *);
#else
extern void *MC_knlAlloc(unsigned), *getDPtr(void *), *memcpy(void *, const void *, unsigned);
#endif
extern int WMI_Decode(Byte *data, int unused, unsigned short **pixels, unsigned short **colors, unsigned short *width, unsigned short *height);
extern int WMI_AlphaDecode(Byte *data, int unused, void **pixels, unsigned short **colors, unsigned short *width, unsigned short *height);
#ifdef ALPHA_IMAGES
/* PackedAlphaImageLoad 0x452ec, 188 bytes */
void PackedAlphaImageLoad(void *destination, const char *path, int maximum) {
#else
/* PackedImageLoad 0x45230, 188 bytes */
void PackedImageLoad(void *destination, const char *path, int maximum) {
#endif
    int count;
    int size;
    int offset;
    int index;
    Image24 *image = destination;
    if (FileOpen(path, 1)) {
        FileRead(&count, 4);
        InData = MC_knlAlloc(count * 8);
        FileRead(getDPtr(InData), count * 8);
        for (index = 0; index < (count < maximum ? count : maximum);) {
            memcpy(&size, (unsigned char *)getDPtr(InData) + index * 8, 4);
            memcpy(&offset, (unsigned char *)getDPtr(InData) + index * 8 + 4, 4);
            if (size > 0) {
#ifdef ALPHA_IMAGES
                WMI_AlphaDecode(FilePoint.data + (offset + FilePos), size, (void *)&image->pixels,
#else
                WMI_Decode(FilePoint.data + (offset + FilePos), size, &image->pixels,
#endif
                           &image->palette, &image->unsignedWidth, &image->unsignedHeight);
            }
            index++;
            image++;
        }
        MC_knlFree(InData);
        FileClose();
    }
}
