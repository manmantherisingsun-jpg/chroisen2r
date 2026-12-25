#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#ifndef C2R_PORT
extern unsigned strlen(const char *);
#endif


/* DrawDigit24text 0x16672, 502 bytes */
int DrawDigit24text(Image24 *image, char *text, int x, int y, unsigned char advance,
 unsigned char divisor, unsigned char count, char mode) {
    int total;
    unsigned i;
    if (!count) {
        count = strlen(text);
        if (!count) count = 1;
    }
    total = count * advance;
    if (mode == 1) x += total >> 1;
    else if (!mode) x += total;
    i = 0;
    do {
        unsigned char next = (unsigned char)(i+1);
        int c = ((signed char *)text)[(unsigned char)(count-(unsigned char)i)-1];
        if ((unsigned)(c-48) < 10) {
            WINE_DrawImage24(image,x-advance*next,y,
              (unsigned short)(image->width/divisor),image->height,
              (unsigned short)((c-48)*image->width/divisor),0,0,32,getOffScreen());
        } else if (c == '%') {
            if (divisor > 10) WINE_DrawImage24(image,x-advance*next,y,
              (unsigned short)(image->width/divisor),image->height,
              (unsigned short)(10*image->width/divisor),0,0,32,getOffScreen());
        } else if (c == '/') {
            if (divisor > 10) WINE_DrawImage24(image,x-advance*next,y,
              (unsigned short)(image->width/divisor),image->height,
              (unsigned short)(11*image->width/divisor),0,0,32,getOffScreen());
        } else if (c == '.' && divisor > 10) {
            WINE_DrawImage24(image,x-advance*next,y,
              (unsigned short)(image->width/divisor),image->height,
              (unsigned short)(12*image->width/divisor),0,0,32,getOffScreen());
        }
        i++;
    } while (count != (unsigned char)i);
    return total;
}
