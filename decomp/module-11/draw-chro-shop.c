#include "../include/wine-drawing.h"
#include "../include/font-globals.h"
#include "../include/menu-state.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/item-globals.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/item-icon-state.h"
#include "../include/network-packet.h"

/* Shop row as LoadChroShop fills it (268-byte stride). */
struct ChroShopItem {
    unsigned int unk_0;
    unsigned short unk_4; /* stack count; 0 hides the cell in the limited tab */
    unsigned short unk_6;
    unsigned short unk_8;
    unsigned short unk_a;
    unsigned short unk_c;
    unsigned short unk_e;
    unsigned char unk_10[10];
    char name[40];
    char description[200];
};

struct ChroShopAllocation {
    struct ChroShopItem *data;
    void *allocation;
    int size;
};

extern struct ChroShopAllocation pChroItem;

#define SHOP_COLUMNS 6
#define SHOP_CELLS 18
#define SHOP_TEXT_LENGTH 255

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateVal(int), GetMenuStateDepth(void), GetUnityAdsPoint(void);
extern int GetValDECODE(unsigned, unsigned);
extern void DrawChroShopTap(int selected), DrawChroShopItemDescript(int, int, int);
extern void DrawDigit24(Image24 *, int, int, int, int, int, int, int);
extern void DrawItemIcon(Image24 *, int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void NetRequest(int, int, int);
extern void SetTouchArea(int, int, int, int, int, unsigned char);
extern void TextDrawBold(unsigned char *, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);



/* DrawChroShop -- : chro shop grid, selection cursor, price and help text. */
void DrawChroShop(void)

{
  int x;
  int y;
  int count;
  int allTab;
  int row;
  int col;
  int index;
  int result;

  x = GetHScreenSizeX() - m_scale * 0x78;
  y = GetHScreenSizeY() - m_scale * 0x78;
  count = LoadItemCount;
  WINE_DrawImage24Fastest(&I_Default24[88],m_scale * 0xf,m_scale * 3,getOffScreen());
  WINE_DrawImage24Fastest(&I_Chroshop24[5],m_scale * 0x19,m_scale * 0xb,getOffScreen());
  DrawUIBox24(&I_Default24[10],x,y,m_scale * 0xf0,m_scale * 0xf0,2);
  DrawChroShopTap(GetMenuStateVal(1));
  allTab = GetMenuStateVal(1);
  index = 0;
  for (row = 0; row < 3; row++) {
    for (col = 0; col < SHOP_COLUMNS; col++, index++) {
      if ((count > index) && ((allTab != 0 || (pChroItem.data[index].unk_4 != 0)))) {
        SetTouchArea(x + col * 0x28 * m_scale,y + m_scale * 0x80 + row * 36 * m_scale,m_scale * 0x28,
                     m_scale * 0x24,0,row * SHOP_COLUMNS + 0xb + col);
        WINE_DrawImage24coloralpha
                  (&I_Default24[87],x + m_scale * 2 + col * 0x28 * m_scale,
                   y + m_scale * 0x82 + row * 36 * m_scale,I_Default24[87].width,I_Default24[87].height,0,0,0,0,0x20,0xff,
                   getOffScreen());
        if ((GetMenuStateVal(2) == index) && (GetMenuStateDepth() == 2)) {
          WINE_DrawImage24Fastest
                    (&I_Default24[90],x + -1 + m_scale + col * 0x28 * m_scale,
                     y + m_scale * 0x7f + row * 36 * m_scale,getOffScreen());
          WINESetCursorTarget(x + m_scale * 0x14 + col * 0x28 * m_scale,
                              y + m_scale * 0x94 + row * 36 * m_scale,0xaa);
        }
        if ((allTab == 0) && (index == 0xb)) {
          WINE_DrawImage24Fastest
                    (&I_Chroshop24[7],x + m_scale * 10 + col * 0x28 * m_scale + 1,
                     y + m_scale * 0x89 + row * 36 * m_scale + 1,getOffScreen());
        }
        else {
          DrawItemIcon(&I_Icon[index],
                       x + m_scale * 10 + col * 0x28 * m_scale + 1,
                       y + m_scale * 0x89 + row * 36 * m_scale + 1,1);
        }
        if ((GetMenuStateVal(1) != 4) &&
           (pChroItem.data[index].unk_4 != 1)) {
          DrawDigit24(&I_Default24[28],x + m_scale * 0x1c + col * 0x28 * m_scale,
                      y + m_scale * 0x95 + row * 36 * m_scale,pChroItem.data[index].unk_4,m_scale * 4 + 1,10,0,2);
        }
        if ((allTab == 0) && (index == 6 || index == 7)) {
          WINE_DrawImage24Fastest(&I_Chroshop24[6],
                                  (int)((double)(x + m_scale * 0x1c + col * 0x28 * m_scale)
                                        - (double)I_Chroshop24[6].width * 0.8),
                                  y + m_scale * 0x95 + row * 36 * m_scale,getOffScreen());
        }
      }
    }
  }
  GetMenuStateVal(1);
  DrawChroShopItemDescript(GetMenuStateVal(2),x + m_scale * 5,y + m_scale * 0x1e);
  DrawUIBox24(&I_Default24[85],x + m_scale * 0x6c,y + m_scale * 0xda,m_scale * 0x7d,m_scale * 0x12,
              2);
  WINE_DrawImage24Fastest(&I_Chroshop24[3],x + m_scale * 0x71,y + m_scale * 0xdf,getOffScreen());
  DrawDigit24(&I_Default24[63],x + m_scale * 0xe4,y + m_scale * 0xdd,
              GetValDECODE(MyCHRO,MyCHROKey),m_scale * 9 + -2,0xd,
              0,2);
  TextDrawBold(ppStr5,x + m_scale * -0x32 + RelPos.values[0],y + m_scale * 0x28 + RelPos.values[1],
               0xff80,m_scale,0);
  TextDrawBold(ppStr5 + SHOP_TEXT_LENGTH,x + m_scale * -0x32 + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 0x19,0xff80,m_scale,0);
  TextDrawBold(ppStr5 + SHOP_TEXT_LENGTH * 2,x + m_scale * -0x32 + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 0x32,0xff80,m_scale,0);
  TextDrawBold(ppStr5 + SHOP_TEXT_LENGTH * 3,x + m_scale * -0x32 + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 0x4b,0xff80,m_scale,0);
  TextDrawBold(ppStr5 + SHOP_TEXT_LENGTH * 4,x + m_scale * -0x32 + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 100,0xff80,m_scale,0);
  TextDrawBold(ppStr5 + SHOP_TEXT_LENGTH * 5,x + m_scale * -0x32 + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 0x7d,0xff80,m_scale,0);
  TextDrawBold(ppStr5 + SHOP_TEXT_LENGTH * 6,x + m_scale * -0x32 + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 0x96,0xff80,m_scale,0);
  TextDrawBold(ppStr5 + SHOP_TEXT_LENGTH * 7,x + m_scale * -0x32 + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 0xaf,0xff80,m_scale,0);
  TextDrawBold(ppStr5 + SHOP_TEXT_LENGTH * 8,x + m_scale * -0x32 + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 200,0xff80,m_scale,0);
  TextDrawBold(ppStr5 + SHOP_TEXT_LENGTH * 9,x + m_scale * -0x32 + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 0xe1,0xff80,m_scale,0);
  TextDrawBold(ppStr6,x + m_scale * 0x1e + RelPos.values[0],y + m_scale * 0x28 + RelPos.values[1],
               0xff80,m_scale,0);
  TextDrawBold(ppStr6 + SHOP_TEXT_LENGTH,x + m_scale * 0x1e + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 0x19,0xff80,m_scale,0);
  TextDrawBold(ppStr6 + SHOP_TEXT_LENGTH * 2,x + m_scale * 0x1e + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 0x32,0xff80,m_scale,0);
  TextDrawBold(ppStr6 + SHOP_TEXT_LENGTH * 3,x + m_scale * 0x1e + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 0x4b,0xff80,m_scale,0);
  TextDrawBold(ppStr6 + SHOP_TEXT_LENGTH * 4,x + m_scale * 0x1e + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 100,0xff80,m_scale,0);
  TextDrawBold(ppStr6 + SHOP_TEXT_LENGTH * 5,x + m_scale * 0x1e + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 0x7d,0xff80,m_scale,0);
  TextDrawBold(ppStr6 + SHOP_TEXT_LENGTH * 6,x + m_scale * 0x1e + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 0x96,0xff80,m_scale,0);
  TextDrawBold(ppStr6 + SHOP_TEXT_LENGTH * 7,x + m_scale * 0x1e + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 0xaf,0xff80,m_scale,0);
  TextDrawBold(ppStr6 + SHOP_TEXT_LENGTH * 8,x + m_scale * 0x1e + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 200,0xff80,m_scale,0);
  TextDrawBold(ppStr6 + SHOP_TEXT_LENGTH * 9,x + m_scale * 0x1e + RelPos.values[0],
               y + m_scale * 0x28 + RelPos.values[1] + 0xe1,0xff80,m_scale,0);
  if (nAdColonyFlag == 1) {
    result = GetUnityAdsPoint();
    nAdColonyRtVal = result;
    if (result > 0) {
      gNetData.words[45] = result;
      gNetData.bytes[0xe9] = 3;
      nAdColonyFlag = 2;
      NetRequest(0x1d,0,0);
    }
    else if (result != 0) {
      nAdColonyFlag = 0;
    }
  }
  return;
}
