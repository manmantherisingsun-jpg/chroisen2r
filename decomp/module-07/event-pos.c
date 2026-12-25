#include "../include/map.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
/* Coordinate marker interpretation from the v5 EventPos export. */


extern int GetScreenSizeX(void),GetScreenSizeY(void),GetHScreenSizeX(void),GetHScreenSizeY(void);
/* EventPos 0x40358, 364 bytes */
int EventPos(int value,int axis,int scaled) {
    if(!scaled) {
        if(!axis) {
            if((unsigned)(value-5001)<9999) return ((int)(cumap.width*20)>>1)+value-10000;
            if((unsigned)(value-15000)<10000) return cumap.width*20+value-20000;
            if((unsigned)(value-25000)<10000) return GetHScreenSizeX()+value-30000;
            if((unsigned)(value-35000)<10000) return GetScreenSizeX()+value-40000;
        } else {
            if((unsigned)(value-5001)<9999) return ((int)(cumap.height*20)>>1)+value-10000;
            if((unsigned)(value-15000)<10000) return cumap.height*20+value-20000;
            if((unsigned)(value-25000)<10000) return GetHScreenSizeY()+value-30000;
            if((unsigned)(value-35000)<10000) return GetScreenSizeY()+value-40000;
        }
        return value;
    } else {
        if(!axis) {
            if((unsigned)(value-5001)<9999) return ((int)(cumap.width*20)>>1)+value-10000;
            if((unsigned)(value-15000)<10000) return cumap.width*20+value-20000;
            if((unsigned)(value-25000)<10000) return ScreenSize.values[0]/2+value-30000;
            if((unsigned)(value-35000)<10000) return ScreenSize.values[0]+value-40000;
        } else {
            if((unsigned)(value-5001)<9999) return ((int)(cumap.height*20)>>1)+value-10000;
            if((unsigned)(value-15000)<10000) return cumap.height*20+value-20000;
            if((unsigned)(value-25000)<10000) return ScreenSize.values[1]/2+value-30000;
            if((unsigned)(value-35000)<10000) return ScreenSize.values[1]+value-40000;
        }
        return m_scale*value;
    }
}
