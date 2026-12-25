#include "../include/image-layout.h"
#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/file-state.h"
#include "../include/graphics-state.h"
#include "../include/geometry.h"
#include "../include/file.h"
#include "../include/text.h"
#include "../include/player.h"
#include "../include/graphics-globals.h"
#include "../include/menu-globals.h"
extern unsigned char I_AliceBuffItem[],AliceItem[] __attribute__((aligned(2)));


extern unsigned char *ptitleval;

extern uintptr_t InData;

#ifndef C2R_PORT
extern void *memcpy(void *,const void *,unsigned);
extern char *strcpy(char *,const char *);
extern int sprintf(char *,const char *,...);
#endif
extern _Bool FileOpen(const char *path, int mode);
extern void TextDraw_F(char *,int,int,int,int,int,int), ImageFree(void *), FileRead(void *,int), FileClose(void);
extern void *MC_knlAlloc(int),*getDPtr(uintptr_t);
extern void FormalMessage2(const char *text, int unused, int color);
extern int WMI_Decode(Byte *data, int unused, unsigned short **pixels, unsigned short **colors, unsigned short *width, unsigned short *height);
extern void MC_knlFree(void *), GetTitleNameStr(char *,int);
extern int GetTouchArea(int,int),GetMenuStateDepth(void),GetMenuStateVal(int);
extern void SetMenuStateVal(int,int),KeyMainMenuInven(int),SetpSelectedItem(void *),LoadItemIcon(void *,int,int);
void DrawTime(int elapsed,int x,int y,int align) {
    if(elapsed>604800) {
        if(subframe%6>2) return;
        strcpy(TEMPchar.text,ppStr.text+0x95e70);
    } else {
        int remaining=604800-elapsed;
        sprintf(TEMPchar.text,"%d%s %d%s %d%s",remaining/86400,ppStr.text+0x96258,
                remaining/3600%24,ppStr1.text+0x96258,remaining/60%60,ppStr2.text+0x96258);
    }
    TextDraw_F(TEMPchar.text,x+RelPos.values[0],y+RelPos.values[1],1,9,m_scale,align);
}
void LoadAliceItemIcon(void) {
    struct FlagTail { unsigned char pad[255], active; };
    intptr_t image=(intptr_t)I_AliceBuffItem;
    int itemOffset;
    union { intptr_t plain; volatile intptr_t stored; } itemBase;
    int bytes,offset,count;
    ImageFree((void *)(image));ImageFree((void *)(image+IMAGE24_SIZE));ImageFree((void *)(image+2*IMAGE24_SIZE));ImageFree((void *)(image+3*IMAGE24_SIZE));
    image+=IMAGE24_PALETTE;
    FileOpen("image/icon.dat",1);FileRead(&count,4);
    InData=(uintptr_t)MC_knlAlloc(count*8);
    FileRead(getDPtr(InData),count*8);
    /* Preserve the stack-backed byte offset instead of an item-pointer induction. */
    itemBase.plain=(intptr_t)AliceItem;
    itemOffset=0;
    do {
        intptr_t item=itemOffset+itemBase.stored;
        if(((struct FlagTail *)(item+5))->active && *(unsigned short *)(item+14)<=1100) {
            memcpy(&bytes,(unsigned char *)getDPtr(InData)+*(unsigned short *)(item+14)*8,4);
            memcpy(&offset,(unsigned char *)getDPtr(InData)+*(unsigned short *)(item+14)*8+4,4);
            if(bytes>0) WMI_Decode(FilePoint.data + (int)((unsigned)offset + FilePos),bytes,(void *)(image-IMAGE24_PALETTE),(void *)image,(void *)(image-IMAGE24_PALETTE+IMAGE24_WIDTH),(void *)(image-IMAGE24_PALETTE+IMAGE24_HEIGHT));
        }
        image+=IMAGE24_SIZE;itemOffset+=276;
    }while(itemOffset!=1104);
    MC_knlFree((void *)InData);FileClose();
}
void CheckTitleName(unsigned kind,unsigned variant,int amount) {
    char name[256];
    int slot;
    for(slot=0;slot<TitleCount;slot++) {
        unsigned char *row=ptitleval+slot*8;
        if(row[4]==kind && (variant==~0u || row[5]==variant)) {
            *(short *)(Xion.bytes+(row[0]+0x4384)*2)+=amount;break;
        }
    }
    for(slot=0;slot<TitleCount;slot++) {
        unsigned char *row=ptitleval+slot*8;
        if(row[4]==kind && (variant==~0u || row[5]==variant)) {
            unsigned value=*(unsigned short *)(Xion.bytes+(row[0]+0x4384)*2);
            if(*(unsigned short *)(row+2)<=value && (int)(value-amount)<*(unsigned short *)(row+2)) {
                GetTitleNameStr(name,slot);
                sprintf(TEMPchar.text,"%s %s",name,ppStr.text+0x75ad0);
                FormalMessage2(TEMPchar.text,0,6);
            }
        }
    }
}
void TouchMainMenuInven(int x,int y) {
    int area=GetTouchArea(x,y),depth=GetMenuStateDepth();
    if((unsigned)(depth-1)>3) return;
    unsigned page=area-6;
    int mode,offset;
    switch(depth) {
    case 1:
        if(page>4) {
            if((unsigned)(area-11)>24) return;
            KeyMainMenuInven(-5);KeyMainMenuInven(-5);goto select_item;
        }
        mode=5;offset=0x87f8+page;
        if(!Xion.bytes[offset+5]) return;
        break;
    case 2:
        if(page>4) {
            if((unsigned)(area-11)<25) {KeyMainMenuInven(-5);goto select_item;}
            if(area==36) KeyMainMenuInven(35);
            return;
        }
        offset=0x87f8+page;
        if(!Xion.bytes[offset+5]) return;
        goto select_page;
    case 3:
        if(page>4) {
            if((unsigned)(area-11)>24) return;
            if(GetMenuStateVal(3)!=area-11) goto select_item;
            KeyMainMenuInven(-5);return;
        }
        mode=16;offset=0x87f8+page;
        if(!Xion.bytes[offset+5]) return;
        break;
    case 4:
        SetMenuStateVal(page,4);KeyMainMenuInven(-5);return;
    default:return;
    }
    KeyMainMenuInven(-mode);
select_page:
    SetMenuStateVal(page,2);LoadItemIcon(Xion.bytes+48,Xion.bytes[offset+5],page*25);return;
select_item:
    SetMenuStateVal(area-11,3);
    int p=GetMenuStateVal(2),slot=GetMenuStateVal(3);
    SetpSelectedItem(Xion.bytes+48+(p*25+slot)*276);
}
