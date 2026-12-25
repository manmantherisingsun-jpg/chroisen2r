#include "../include/image.h"
/* Motion grid with its cell table read as interleaved x,y bytes, as retail indexes it
 * ([data, cell * 2] and [data + cell * 2, 1]; a PartPosition * view shares one cell pointer). */
typedef struct PartGrid {
    unsigned char unk_0[2];
    unsigned char width;
    unsigned char height;
    signed char *data;
} PartGrid;
extern unsigned char Blend[];
extern void WINE_DrawImageEffect_indexedScale2x(),WINE_DrawImageColor_indexedScale2x();
extern void WINE_DrawImageEffect_indexed(),WINE_DrawImageColor_indexed();
/* DrawParts -- transform a motion-grid part, then draw its indexed image. */
void DrawParts(PartGrid *grid,int frame,int sheet,int part,int x,int y,int pivot,
               unsigned flip,int blend,int alpha,int effect,int color,int brightness,
               int red,int green,int blue,int doubleSize,int scale2x,void *screen)
{
    PartImage *image;
    int dx = -pivot,dy = -pivot;
    if (frame) {
        switch (flip) {
        case 0:
            dx = grid->data[(frame * grid->width + part) * 2] - pivot;
            dy = grid->data[(frame * grid->width + part) * 2 + 1] - pivot;
            break;
        case 1:
            dx = grid->data[part * 2 + 1] - grid->data[(frame * grid->width + part) * 2 + 1] - I_Parts[sheet].heights[part] + pivot;
            dy = grid->data[(frame * grid->width + part) * 2] - pivot;
            break;
        case 2:
            dx = grid->data[part * 2] - grid->data[(frame * grid->width + part) * 2] - I_Parts[sheet].widths[part] + pivot;
            dy = grid->data[part * 2 + 1] - grid->data[(frame * grid->width + part) * 2 + 1] - I_Parts[sheet].heights[part] + pivot;
            break;
        case 3:
            dx = grid->data[(frame * grid->width + part) * 2 + 1] - pivot;
            dy = grid->data[part * 2] - grid->data[(frame * grid->width + part) * 2] - I_Parts[sheet].widths[part] + pivot;
            break;
        case 4:
            dx = grid->data[part * 2] - grid->data[(frame * grid->width + part) * 2] - I_Parts[sheet].widths[part] + pivot;
            dy = grid->data[(frame * grid->width + part) * 2 + 1] - pivot;
            break;
        case 5:
            dx = grid->data[part * 2 + 1] - grid->data[(frame * grid->width + part) * 2 + 1] - I_Parts[sheet].heights[part] + pivot;
            dy = grid->data[part * 2] - grid->data[(frame * grid->width + part) * 2] - I_Parts[sheet].widths[part] + pivot;
            break;
        case 6:
            dx = grid->data[(frame * grid->width + part) * 2] - pivot;
            dy = grid->data[part * 2 + 1] - grid->data[(frame * grid->width + part) * 2 + 1] - I_Parts[sheet].heights[part] + pivot;
            break;
        case 7:
            dx = grid->data[(frame * grid->width + part) * 2 + 1] - pivot;
            dy = grid->data[(frame * grid->width + part) * 2] - pivot;
            break;
        default:
            dx = 0;
            dy = 0;
            break;
        }
    }
    image = &I_Parts[sheet];
    if ((unsigned char)image->partCount <= part) return;
    if (scale2x) {
        if (doubleSize == 1) {
            if (!blend && !alpha) {
                WINE_DrawImageColor_indexedScale2x(image,part,x + dx * 4,y + dy * 4,image->widths[part],image->heights[part],0,0,flip,color,brightness + red,brightness + green,brightness + blue,effect,63519,screen);
            } else if (!blend && alpha) {
                WINE_DrawImageColor_indexedScale2x(image,part,x + dx * 4,y + dy * 4,image->widths[part],image->heights[part],0,0,flip,color,brightness + red,brightness + green,brightness + blue,alpha,63519,screen);
            } else {
                WINE_DrawImageEffect_indexedScale2x(image,part,x + dx * 4,y + dy * 4,image->widths[part],image->heights[part],0,0,flip,Blend + blend * 1024,brightness,effect,63519,screen);
            }
        } else {
            if (!blend && !alpha) {
                WINE_DrawImageColor_indexedScale2x(image,part,x + dx * 2,y + dy * 2,image->widths[part],image->heights[part],0,0,flip,color,brightness + red,brightness + green,brightness + blue,effect,63519,screen);
            } else if (!blend && alpha) {
                WINE_DrawImageColor_indexedScale2x(image,part,x + dx * 2,y + dy * 2,image->widths[part],image->heights[part],0,0,flip,color,brightness + red,brightness + green,brightness + blue,alpha,63519,screen);
            } else {
                WINE_DrawImageEffect_indexedScale2x(image,part,x + dx * 2,y + dy * 2,image->widths[part],image->heights[part],0,0,flip,Blend + blend * 1024,brightness,effect,63519,screen);
            }
        }
    } else if (doubleSize == 1) {
        if (!blend && !alpha) {
            WINE_DrawImageColor_indexed(image,part,x + dx * 2,y + dy * 2,image->widths[part],image->heights[part],0,0,flip,color,brightness + red,brightness + green,brightness + blue,effect,63519,screen);
        } else if (!blend && alpha) {
            WINE_DrawImageColor_indexed(image,part,x + dx * 2,y + dy * 2,image->widths[part],image->heights[part],0,0,flip,color,brightness + red,brightness + green,brightness + blue,alpha,63519,screen);
        } else {
            WINE_DrawImageEffect_indexed(image,part,x + dx * 2,y + dy * 2,image->widths[part],image->heights[part],0,0,flip,Blend + blend * 1024,brightness,effect,63519,screen);
        }
    } else {
        if (!blend && !alpha) {
            WINE_DrawImageColor_indexed(image,part,x + dx,y + dy,image->widths[part],image->heights[part],0,0,flip,color,brightness + red,brightness + green,brightness + blue,effect,63519,screen);
        } else if (!blend && alpha) {
            WINE_DrawImageColor_indexed(image,part,x + dx,y + dy,image->widths[part],image->heights[part],0,0,flip,color,brightness + red,brightness + green,brightness + blue,alpha,63519,screen);
        } else {
            WINE_DrawImageEffect_indexed(image,part,x + dx,y + dy,image->widths[part],image->heights[part],0,0,flip,Blend + blend * 1024,brightness,effect,63519,screen);
        }
    }
}
