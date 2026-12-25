#include "../include/wine-drawing.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/entity.h"
#include "../include/frame-buffer.h"



extern int str_width(const char *,int);

extern void setAlpha(int value);
extern void TextDraw_F(const char *,int,int,int,int,int,int);
void DrawUnderBarText(int unused,int x,int y,int height,int entity,unsigned short color,int alpha,int current,int maximum,unsigned short font) {
    int width=str_width(TEMPchar.text,1);
    int left=x-(width+10)/2,right=x+(width+10)/2;
    int half=alpha/2;
    WINE_DrawLine(left,y,right,y,0,half,getOffScreen());
    int above=y-1;int top=y-height,inside=top+1;
    WINE_DrawLine(left-1,above,left-1,inside,0,half,getOffScreen());
    WINE_DrawLine(right+1,above,right+1,inside,0,half,getOffScreen());
    WINE_DrawLine(left,top,right,top,0,half,getOffScreen());
    WINE_FillRect(left,inside,current*(width+11)/maximum,height-1,color,alpha,getOffScreen());
    Entity *record=&gEntity.entities[entity];
    setAlpha(record->nameAlpha*51);
    TextDraw_F(TEMPchar.text,x+RelPos.values[0],y-13+RelPos.values[1],(unsigned char)font,9,1,1);
    setAlpha(255);
    str_width(TEMPchar.text,1);
}
