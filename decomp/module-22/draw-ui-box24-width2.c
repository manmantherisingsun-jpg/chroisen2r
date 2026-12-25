#include "../include/wine-drawing.h"
#include "../include/graphics-globals.h"
#include "../include/frame-buffer.h"


/* DrawUIBox24Width2 0x87280, 264 bytes */
void DrawUIBox24Width2(Image24 *image,int x,int y,int width,int source) {
    int scale=m_scale;
    int tile=20*scale;
    int middle=width-40*scale;
    int rows=middle/tile;
    int rest=(middle+120*scale-40*scale)%tile;
    WINE_DrawImage24(image,x,y,tile,image->height,0,0,0,32,getOffScreen());
    int i;
    for(i=1;i<=rows;i++)
        WINE_DrawImage24(image,x+i*tile,y,tile,image->height,source,0,0,32,getOffScreen());
    if(rest) WINE_DrawImage24(image,x+i*tile,y,rest,image->height,source,0,0,32,getOffScreen());
    WINE_DrawImage24(image,x+i*tile+rest,y,tile,image->height,image->width-tile,0,0,32,getOffScreen());
}
