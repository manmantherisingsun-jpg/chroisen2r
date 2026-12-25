#include "../include/wine-drawing.h"
#include "../include/dungeon.h"
#include "../include/map-move.h"
#include "../include/geometry.h"
#include "../include/image.h"



extern Image24 I_Default[];


extern unsigned char Ani8[];
extern int  frame;
extern int IsMapBlock(int), GetDungeonRoomClear(int,int);




/* DrawMapMovePoint 0x64e3c, 888 bytes */
void DrawMapMovePoint(int index) {
    int x = (gMapMove.records[index].x*2+gMapMove.records[index].width)*10;
    int y = (gMapMove.records[index].y*2+gMapMove.records[index].height)*10;
    if (y < 45) y = 45;
    if (IsMapBlock(index) || (MyDungeon.active == 1 && !GetDungeonRoomClear(MyDungeon.roomX,MyDungeon.roomY))) {
        int drawX = x-16-RelPos.values[0];
        int drawY = y-10-RelPos.values[1];
        ScreenImage *screen = getOffScreen();
        WINE_DrawImage24Fastest(&I_Default24[46],drawX,drawY,screen);
        drawX = x-10-RelPos.values[0];
        drawY = y-RelPos.values[1]-40;
        screen = getOffScreen();
        WINE_DrawImageColor(&I_Default[5],drawX,drawY,21,27,0,0,0,255,32,32,32,16,0xf81f,screen);
        drawX = x-28-RelPos.values[0];
        drawY = y-28-RelPos.values[1]-20;
        screen = getOffScreen();
        WINE_DrawImageColor(&I_Default[4],drawX,drawY,24,14,0,0,4,255,32,32,32,16,0xf81f,screen);
        drawX = x+4-RelPos.values[0];
        drawY = y-28-RelPos.values[1]-20;
        screen = getOffScreen();
        WINE_DrawImageColor(&I_Default[4],drawX,drawY,24,14,0,0,0,255,32,32,32,16,0xf81f,screen);
    } else {
        int drawX = x-16-RelPos.values[0];
        int drawY = y-10-RelPos.values[1];
        int width = I_Default24[46].width;
        int height = I_Default24[46].height;
        int opacity = (64-Ani8[frame%8])*4;
        ScreenImage *screen = getOffScreen();
        WINE_DrawImage24alpha(&I_Default24[46],drawX,drawY,width,height,0,0,0,32,opacity,screen);
        drawX = x-28-RelPos.values[0];
        drawY = y-28-RelPos.values[1]-(Ani8[(frame+1)%8]>>1)-8;
        screen = getOffScreen();
        WINE_DrawImageFaster(&I_Default[4],drawX,drawY,24,14,0,0,1,0xf81f,screen);
        drawX = x+4-RelPos.values[0];
        drawY = y-28-RelPos.values[1]-(Ani8[(frame+1)%8]>>1)-8;
        screen = getOffScreen();
        WINE_DrawImageFaster(&I_Default[4],drawX,drawY,24,14,0,0,0,0xf81f,screen);
        int currentFrame = frame;
        int flip;
        if (currentFrame & 1) {
            flip = 0;
            WINE_DrawImageFaster(&I_Default[5],x-10-RelPos.values[0],y-20-RelPos.values[1]-(Ani8[currentFrame%8]>>1)-8,21,27,(currentFrame/2%2)*21,0,flip,0xf81f,getOffScreen());
        } else {
            flip = 1;
            WINE_DrawImageFaster(&I_Default[5],x-10-RelPos.values[0],y-20-RelPos.values[1]-(Ani8[currentFrame%8]>>1)-8,21,27,(currentFrame/2%2)*21,0,flip,0xf81f,getOffScreen());
        }
    }
}
