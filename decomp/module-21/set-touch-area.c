/* TouchArea is a four-short inclusive rectangle; drag records have a 12-byte stride.
   Both arrays are sized from the symbol table (TouchArea 400 B, TouchAreaDrag 600 B). */
typedef struct TouchDrag {
    short active;
    short unk_2;
    short unk_4;
    short unk_6;
    short unk_8;
    short unk_a;
} TouchDrag;
extern TouchDrag TouchAreaDrag[50];
extern short TouchArea[50][4];
extern unsigned char TouchAreaCount;
/* SetTouchArea -- expand a hit rectangle and divide overlapping earlier areas. */
void SetTouchArea(short x,short y,short width,short height,int margin,int index)
{
    int i;
    short top,bottom,left,right,newTop,newBottom,newLeft,newRight;
    int oldWidth,newWidth,overlapWidth,overlapHeight;
    short edge,low,split;
    int minWidth,minHeight,newHeight;
    int unionWidth, unionHeight; /* extent of the union of the two rectangles on each axis */
    TouchAreaDrag[index].active = 0;
    TouchArea[index][0] = x - margin;
    TouchArea[index][1] = y - margin;
    TouchArea[index][2] = x + margin + width - 1;
    TouchArea[index][3] = margin + y + height - 1;
    TouchAreaCount = index;
    for (i = 0; i < index; i++) {
        newBottom = TouchArea[index][3];
        top = TouchArea[i][1];
        if (newBottom >= top) {
            newTop = TouchArea[index][1];
            bottom = TouchArea[i][3];
            if (newTop <= bottom) {
                newRight = TouchArea[index][2];
                left = TouchArea[i][0];
                if (newRight >= left) {
                    newLeft = TouchArea[index][0];
                    right = TouchArea[i][2];
                    if (newLeft <= right) {
                        newWidth = newRight - newLeft;
                        oldWidth = right - left;
                        newHeight = newBottom - newTop;
                        edge = right < newRight ? newRight : right;
                        low = newLeft < left ? newLeft : left;
                        unionWidth = edge - low;
                        overlapWidth = newWidth + oldWidth - unionWidth;
                        edge = bottom < newBottom ? newBottom : bottom;
                        low = newTop < top ? newTop : top;
                        unionHeight = edge - low;
                        /* Retail adds the new height twice (an old-height term would be expected). */
                        overlapHeight = newHeight + newHeight - unionHeight;
                        /* Retail takes a second minimum of minWidth and newWidth where a height
                           minimum would be expected, and cross-multiplies the overlap ratios. */
                        minWidth = oldWidth < newWidth ? oldWidth : newWidth;
                        minHeight = minWidth < newWidth ? minWidth : newWidth;
                        if (overlapWidth * minHeight > overlapHeight * minWidth ||
                            (overlapWidth * minHeight == overlapHeight * minWidth && overlapWidth > overlapHeight)) {
                            if (newBottom <= bottom) {
                                split = (newBottom + top) / 2;
                                TouchArea[index][3] = split;
                                TouchArea[i][1] = split + 1;
                            } else {
                                split = (bottom + newTop) / 2;
                                TouchArea[i][3] = split;
                                TouchArea[index][1] = split + 1;
                            }
                        } else if (newRight <= right) {
                            split = (newRight + left) / 2;
                            TouchArea[index][2] = split;
                            TouchArea[i][0] = split + 1;
                        } else {
                            split = (right + newLeft) / 2;
                            TouchArea[i][2] = split;
                            TouchArea[index][0] = split + 1;
                        }
                    }
                }
            }
        }
    }
}
