#include "../include/image-layout.h"
#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/item.h"
#include "../include/item-tables.h"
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

/* LoadTargetItemIcon 0x4ae44, 264 bytes. Parameter is the player item array: icon halfword at +0xe. */
void LoadTargetItemIcon(Item *items,int count)

{
  uintptr_t iconBlock;
  Byte *itemIndexPtr;
  intptr_t iconDest;
  unsigned char *iconTable;
  uintptr_t *inDataHandle;
  int slot;
  int iconCount;
  int imageSize;
  int imageOffset;
  
  { int index; for(index = 0; index < 25; index++) ImageFree(&I_Icon[index]); }
  iconDest = (intptr_t)&I_Icon;
  iconDest = iconDest + IMAGE24_PALETTE;
  FileOpen("image/icon.dat",1);
  FileRead(&iconCount,4);
  iconBlock = MC_knlAlloc(iconCount << 3);
  inDataHandle = (uintptr_t *)&InData;
  *inDataHandle = iconBlock;
  iconBlock = getDPtr(*inDataHandle);
  FileRead(iconBlock,iconCount << 3);
  for (slot = 0; slot < count; slot = slot + 1, iconDest = iconDest + IMAGE24_SIZE) {
    itemIndexPtr = (Byte *)(slot + (intptr_t)&TargetItemNumber);
    if (*itemIndexPtr != 0xff) {
      iconTable = (unsigned char *)getDPtr(*inDataHandle);
      memcpy(&imageSize,
             (void *)(iconTable + (UInt)items[*itemIndexPtr].icon * 8),4);
      iconTable = (unsigned char *)getDPtr(*inDataHandle);
      memcpy(&imageOffset,(void *)(iconTable + (UInt)items[*itemIndexPtr].icon * 8
                                       + 4),4);
      if (0 < imageSize) {
        unsigned address = imageOffset;
        address += (unsigned)FilePos;
        WMI_Decode(FilePoint.data + (int)address,imageSize,iconDest - IMAGE24_PALETTE,iconDest,iconDest - IMAGE24_PALETTE + IMAGE24_WIDTH,iconDest - IMAGE24_PALETTE + IMAGE24_HEIGHT);
      }
    }
  }
  MC_knlFree(*inDataHandle);
  FileClose();
  return;
}

