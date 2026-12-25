#include "../include/image-layout.h"
#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/file-state.h"
#include "../include/primitive.h"
#include "../include/file.h"




typedef long long longlong;


extern Image24 I_Icon[30];
extern intptr_t InData;
struct ChroRow {
  unsigned char unk_0000[14];
  unsigned short icon;
  unsigned char tail[252];
};
extern struct ChroRow *pChroItem;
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

/* LoadChroShopItemIcon 0x4dc38, 272 bytes */
void LoadChroShopItemIcon(int count)

{
  uintptr_t iconBlock;
  intptr_t iconDest;
  unsigned char *iconTable;
  uintptr_t *inDataHandle;
  int row;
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
  row = 0;
  for (; row < count; ) {
    if (pChroItem[row].icon <= 0x44c) {
      iconTable = (unsigned char *)getDPtr(*inDataHandle);
      memcpy(&imageSize,(void *)(iconTable + (UInt)pChroItem[row].icon * 8),4);
      iconTable = (unsigned char *)getDPtr(*inDataHandle);
      memcpy(&imageOffset,(void *)(iconTable + (UInt)pChroItem[row].icon * 8 + 4),4);
      if (0 < imageSize) {
        unsigned address = imageOffset;
        address += (unsigned)FilePos;
        WMI_Decode(FilePoint.data + (int)address,imageSize,iconDest - IMAGE24_PALETTE,iconDest,iconDest - IMAGE24_PALETTE + IMAGE24_WIDTH,iconDest - IMAGE24_PALETTE + IMAGE24_HEIGHT);
      }
    }
    iconDest = iconDest + IMAGE24_SIZE;
    row = row + 1;
  }
  MC_knlFree(*inDataHandle);
  FileClose();
  return;
}

