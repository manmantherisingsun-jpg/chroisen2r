#include "../include/image.h"
extern void MC_knlFree(void *block);

/* ImageFree 0x44ee0, 40 bytes */
void ImageFree(Image24 *image) {
    image->flags = 0;
    if (image->pixels) MC_knlFree(image->pixels);
    if (image->allocation) MC_knlFree(image->allocation);
    image->pixels = 0;
    image->allocation = 0;
    image->unsignedHeight = 0;
    image->unsignedWidth = 0;
}
