#include "../include/image-layout.h"
#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/skill.h"
#include "../include/file-state.h"
#include "../include/primitive.h"
#include "../include/file.h"




typedef long long longlong;


extern Image24 I_Icon[30];
extern intptr_t InData;



extern int FileClose();
extern int FileOpen();
extern int FileRead();
extern int ImageFree();
extern intptr_t MC_knlAlloc();
extern int MC_knlFree();
extern int WMI_Decode();
extern intptr_t getDPtr();
#ifndef C2R_PORT
extern void *memcpy();
#endif

/* LoadSkillIcon 0x4ab5c, 268 bytes */
void LoadSkillIcon(int category) {
    int count;
    int bytes, offset;
    intptr_t image;
    int index;
    intptr_t data;
    for(index=0; index<25; index++) ImageFree(&I_Icon[index]);
    image=(intptr_t)I_Icon+IMAGE24_PALETTE;
    FileOpen("image/skilicon.dat",1);
    FileRead(&count,4);
    index=0;
    InData=MC_knlAlloc((count)*8);
    FileRead(getDPtr(InData),(count)*8);
    for (; index<gSkillCount[category]; index++, image+=IMAGE24_SIZE) {
        data=getDPtr(InData);
        int kind = category;
        memcpy(&bytes,(void *)(data+pSkill.groups[kind][index].icon*8),4);
        data=getDPtr(InData);
        int entryOffset=pSkill.groups[kind][index].icon*8+4;
        memcpy(&offset,(void *)((unsigned char *)data+entryOffset),4);
        if(bytes>0) {
            unsigned address=offset;
            address+=FilePos;
            WMI_Decode(FilePoint.data+(int)address,bytes,image-IMAGE24_PALETTE,image,image-IMAGE24_PALETTE+IMAGE24_WIDTH,image-IMAGE24_PALETTE+IMAGE24_HEIGHT);
        }
    }
    MC_knlFree(InData);
    FileClose();
}
