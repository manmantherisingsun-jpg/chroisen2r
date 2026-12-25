#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/world-map.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"

#ifndef C2R_PORT
typedef unsigned int size_t;
#endif

#define ZONE_CELL_WIDTH 0x37
#define ZONE_CELL_HEIGHT 0x2d
#define EMPTY_ZONE 9999
#define ZONE_NAME_BASE 1000
#define LINK_RIGHT 1
#define LINK_DOWN 2

extern int GetScreenSizeY(void);
extern int str_width(const void *input, int scale);
#ifndef C2R_PORT
extern void *memset(void *, int, size_t);
#endif
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void SetTouchAreaNewEx(int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);





extern void getMapNameIndata(char *, int);
extern Image24 I_MapUI24[8];

/* DrawZoneMap -- : draws the zone map of the current region; mode 0 only measures it. */
void DrawZoneMap(int x,int y,int flags,int mode,int *outMinX,int *outMinY,int *outMaxX,
                int *outMaxY)

{
  unsigned char *link;
  int minX;
  unsigned char cellFlags;
  unsigned kind;
  unsigned char *cell;
  int col;
  int minY;
  int row;
  int cellY;
  int cellX;
  int top;
  int maxX;
  int maxY;
  unsigned short id;

  minX = 10000;
  minY = 10000;
  maxX = 0;
  maxY = 0;
  if (WMap.layer == 1) {
    top = 1;
    if (flags & 2) {
      top = GetScreenSizeY() - 0x1f;
    }
    DrawUIBox24(&I_Default24[23],x,top,m_scale * 0x34,0x1e,0);
    x = x + 2;
    WINE_DrawImageFaster(&I_Default[3],x,top + 2,I_Default[3].width,I_Default[3].height / 3,0,
                         WMap.layer * I_Default[3].height / 3,0,0xf81f,getOffScreen());
    SetTouchAreaNewEx(x,top + 2,0x32,I_Default[3].height / 3,5,0);
    TextDraw_F("ZONE MAP",x + RelPos.values[0],top + 0xf + RelPos.values[1],1,10,1,0);
    return;
  }
  if (mode == 1) {
    DrawZoneMap(x,y,flags,0,&minX,&minY,&maxX,&maxY);
  }
  else {
    for (row = 0; row < WMap.rows; row++) {
      for (col = 0; col < WMap.columns; col++) {
        cell = WMap.files[0].data + (row * WMap.columns + col) * 4 + 3;
        id = cell[0] + cell[1] * 0x100;
        if (id != EMPTY_ZONE && cell[2] == WMap.selectedZone) {
          cellX = col * ZONE_CELL_WIDTH;
          cellY = row * ZONE_CELL_HEIGHT;
          if (cellX < minX) {
            minX = cellX;
          }
          if (cellY < minY) {
            minY = cellY;
          }
          if (cellX > maxX) {
            maxX = cellX;
          }
          if (cellY > maxY) {
            maxY = cellY;
          }
        }
      }
    }
  }
  top = y;
  if (flags & 2) {
    top = GetScreenSizeY() - maxY + minY - 0x46;
  }
  if (mode == 1) {
    DrawUIBox24(&I_Default24[23],x,top + y,maxX - minX + 100,maxY - minY + 0x46,0);
    WINE_DrawImageFaster(&I_Default[3],x + maxX - minX - I_Default[3].width + 0x61,top + 3,
                         I_Default[3].width,I_Default[3].height / 3,0,
                         WMap.layer * I_Default[3].height / 3,0,0xf81f,getOffScreen());
    SetTouchAreaNewEx(x + maxX - minX - I_Default[3].width + 0x61,top + 3,m_scale * 0x1e,
                      I_Default[3].height / 3,5,0);
    for (row = 0; row < WMap.rows; row++) {
      for (col = 0; col < WMap.columns; col++) {
        cell = WMap.files[0].data + (row * WMap.columns + col) * 4 + 3;
        id = cell[0] + cell[1] * 0x100;
        if (id != EMPTY_ZONE && cell[2] == WMap.selectedZone) {
          cellFlags = cell[3];
          kind = (cellFlags & 0x1f) >> 2;
          if (cellFlags & LINK_RIGHT) {
            WINE_DrawLine(x + col * ZONE_CELL_WIDTH - minX + 0x32,top + row * ZONE_CELL_HEIGHT - minY + 0x23,x + (col + 1) * ZONE_CELL_WIDTH - minX + 0x32,
                          top + row * ZONE_CELL_HEIGHT - minY + 0x23,0x9492,0xff,getOffScreen());
          }
          if (cellFlags & LINK_DOWN) {
            WINE_DrawLine(x + col * ZONE_CELL_WIDTH - minX + 0x32,top + row * ZONE_CELL_HEIGHT - minY + 0x23,x + col * ZONE_CELL_WIDTH - minX + 0x32,
                          top + (row + 1) * ZONE_CELL_HEIGHT - minY + 0x23,0x9492,0xff,getOffScreen());
          }
          if (kind < 5) {
            WINE_DrawImage24Fastest(&I_MapUI24[kind],
                                    x + col * ZONE_CELL_WIDTH - minX + 0x32 - I_MapUI24[kind].width / 2,
                                    top + row * ZONE_CELL_HEIGHT - minY + 0x23 - I_MapUI24[kind].height / 2,
                                    getOffScreen());
          }
          else if (kind == 5) {
            WINE_DrawImage24coloralpha(&I_MapUI24[0],x + col * ZONE_CELL_WIDTH - minX + 0x32 - I_MapUI24[0].width / 2,
                                       top + row * ZONE_CELL_HEIGHT - minY + 0x23 - I_MapUI24[0].height / 2,
                                       I_MapUI24[0].width,I_MapUI24[0].height,0,0,0,0xd,0x20,
                                       0xff,getOffScreen());
          }
        }
      }
    }
  }
  else if (mode == 0) {
    *outMaxX = maxX;
    *outMaxY = maxY;
    *outMinX = minX;
    *outMinY = minY;
  }
  for (row = 0; row < WMap.rows; row++) {
    for (col = 0; col < WMap.columns; col++) {
      cell = WMap.files[0].data + (row * WMap.columns + col) * 4 + 3;
      id = cell[0] + cell[1] * 0x100;
      if (id != EMPTY_ZONE) {
        cellFlags = cell[3];
        if (cell[2] == WMap.selectedZone) {
          if ((cellFlags & 0x1f) >> 2 != 3 && mode == 1) {
            memset(TEMPchar.text,0,0xff);
            getMapNameIndata(TEMPchar.text,id);
            if (col % 2 == 1)
              TextDraw_F(TEMPchar.text,x + col * ZONE_CELL_WIDTH - minX + 0x32 + RelPos.values[0] - str_width(TEMPchar.text,1) / 2,
                         top + row * ZONE_CELL_HEIGHT - minY + RelPos.values[1] + 0x2a,1,9,1,0);
            else
              TextDraw_F(TEMPchar.text,x + col * ZONE_CELL_WIDTH - minX + 0x32 + RelPos.values[0] - str_width(TEMPchar.text,1) / 2,
                         top + row * ZONE_CELL_HEIGHT - minY + RelPos.values[1] + 0xf,1,9,1,0);
          }
          if (row != WMap.rows - 1) {
            link = WMap.files[0].data + ((row + 1) * WMap.columns + col) * 4 + 3;
            if ((cellFlags & LINK_DOWN) && link[0] + link[1] * 0x100 != EMPTY_ZONE && link[2] != WMap.selectedZone) {
              if (mode == 1) {
                WINE_DrawImage24(&I_MapUI24[5],x + col * ZONE_CELL_WIDTH - minX + 0x32 - I_MapUI24[5].width / 2,
                                 top + (row + 1) * ZONE_CELL_HEIGHT - minY + 0x23 - I_MapUI24[5].height / 2,
                                 I_MapUI24[5].width,I_MapUI24[5].height,0,0,0,0,getOffScreen());
                memset(TEMPchar.text,0,0xff);
                getMapNameIndata(TEMPchar.text,link[2] + ZONE_NAME_BASE);
                if (col % 2 == 1)
                  TextDraw_F(TEMPchar.text,x + col * ZONE_CELL_WIDTH - minX + 0x32 + RelPos.values[0] - str_width(TEMPchar.text,1) / 2,
                             top + (row + 1) * ZONE_CELL_HEIGHT - minY + RelPos.values[1] + 0x2a,2,10,1,0);
                else
                  TextDraw_F(TEMPchar.text,x + col * ZONE_CELL_WIDTH - minX + 0x32 + RelPos.values[0] - str_width(TEMPchar.text,1) / 2,
                             top + (row + 1) * ZONE_CELL_HEIGHT - minY + RelPos.values[1] + 0xf,2,10,1,0);
              }
              else {
                *outMaxY = (row + 1) * ZONE_CELL_HEIGHT < maxY ? maxY : (row + 1) * ZONE_CELL_HEIGHT;
              }
            }
          }
          if (row != 0) {
            link = WMap.files[0].data + ((row - 1) * WMap.columns + col) * 4 + 3;
            if ((link[3] & LINK_DOWN) && link[0] + link[1] * 0x100 != EMPTY_ZONE &&
                link[2] != WMap.selectedZone) {
              if (mode == 1) {
                WINE_DrawLine(x + col * ZONE_CELL_WIDTH - minX + 0x32,top + row * ZONE_CELL_HEIGHT - minY + 0x23,x + col * ZONE_CELL_WIDTH - minX + 0x32,
                              top + (row - 1) * ZONE_CELL_HEIGHT - minY + 0x23,0x9492,0xff,getOffScreen());
                WINE_DrawImage24(&I_MapUI24[5],x + col * ZONE_CELL_WIDTH - minX + 0x32 - I_MapUI24[5].width / 2,
                                 top + (row - 1) * ZONE_CELL_HEIGHT - minY + 0x23 - I_MapUI24[5].height / 2,
                                 I_MapUI24[5].width,I_MapUI24[5].height,0,0,0,0,getOffScreen());
                memset(TEMPchar.text,0,0xff);
                getMapNameIndata(TEMPchar.text,link[2] + ZONE_NAME_BASE);
                if (col % 2 == 1)
                  TextDraw_F(TEMPchar.text,x + col * ZONE_CELL_WIDTH - minX + 0x32 + RelPos.values[0] - str_width(TEMPchar.text,1) / 2,
                             top + (row - 1) * ZONE_CELL_HEIGHT - minY + RelPos.values[1] + 0x2a,2,10,1,0);
                else
                  TextDraw_F(TEMPchar.text,x + col * ZONE_CELL_WIDTH - minX + 0x32 + RelPos.values[0] - str_width(TEMPchar.text,1) / 2,
                             top + (row - 1) * ZONE_CELL_HEIGHT - minY + RelPos.values[1] + 0xf,2,10,1,0);
              }
              else {
                *outMinY = minY < (row - 1) * ZONE_CELL_HEIGHT ? minY : (row - 1) * ZONE_CELL_HEIGHT;
              }
            }
          }
          if (col != WMap.columns - 1) {
            link = WMap.files[0].data + (row * WMap.columns + col) * 4 + 7;
            if ((cellFlags & LINK_RIGHT) && link[0] + link[1] * 0x100 != EMPTY_ZONE && link[2] != WMap.selectedZone) {
              if (mode == 1) {
                WINE_DrawImage24(&I_MapUI24[5],
                                 x + (col + 1) * ZONE_CELL_WIDTH - minX + 0x32 - I_MapUI24[5].width / 2,
                                 top + row * ZONE_CELL_HEIGHT - minY + 0x23 - I_MapUI24[5].height / 2,
                                 I_MapUI24[5].width,I_MapUI24[5].height,0,0,0,0,getOffScreen());
                memset(TEMPchar.text,0,0xff);
                getMapNameIndata(TEMPchar.text,link[2] + ZONE_NAME_BASE);
                if ((col + 1) % 2 == 1)
                  TextDraw_F(TEMPchar.text,x + (col + 1) * ZONE_CELL_WIDTH - minX + 0x32 + RelPos.values[0] - str_width(TEMPchar.text,1) / 2,
                             top + row * ZONE_CELL_HEIGHT - minY + RelPos.values[1] + 0x2a,2,10,1,0);
                else
                  TextDraw_F(TEMPchar.text,x + (col + 1) * ZONE_CELL_WIDTH - minX + 0x32 + RelPos.values[0] - str_width(TEMPchar.text,1) / 2,
                             top + row * ZONE_CELL_HEIGHT - minY + RelPos.values[1] + 0xf,2,10,1,0);
              }
              else {
                *outMaxX = maxX + ZONE_CELL_WIDTH;
              }
            }
          }
          if (col != 0) {
            link = WMap.files[0].data + (row * WMap.columns + col) * 4 - 1;
            if ((link[3] & LINK_RIGHT) && link[0] + link[1] * 0x100 != EMPTY_ZONE &&
                link[2] != WMap.selectedZone) {
              if (mode == 1) {
                WINE_DrawLine(x + col * ZONE_CELL_WIDTH - minX + 0x32,top + row * ZONE_CELL_HEIGHT - minY + 0x23,
                              x + (col - 1) * ZONE_CELL_WIDTH - minX + 0x32,top + row * ZONE_CELL_HEIGHT - minY + 0x23,0x9492,0xff,
                              getOffScreen());
                WINE_DrawImage24(&I_MapUI24[5],
                                 x + (col - 1) * ZONE_CELL_WIDTH - minX + 0x32 - I_MapUI24[5].width / 2,
                                 top + row * ZONE_CELL_HEIGHT - minY + 0x23 - I_MapUI24[5].height / 2,
                                 I_MapUI24[5].width,I_MapUI24[5].height,0,0,0,0,getOffScreen());
                memset(TEMPchar.text,0,0xff);
                getMapNameIndata(TEMPchar.text,link[2] + ZONE_NAME_BASE);
                if ((col - 1) % 2 == 1)
                  TextDraw_F(TEMPchar.text,x + (col - 1) * ZONE_CELL_WIDTH - minX + 0x32 + RelPos.values[0] - str_width(TEMPchar.text,1) / 2,
                             top + row * ZONE_CELL_HEIGHT - minY + RelPos.values[1] + 0x2a,2,10,1,0);
                else
                  TextDraw_F(TEMPchar.text,x + (col - 1) * ZONE_CELL_WIDTH - minX + 0x32 + RelPos.values[0] - str_width(TEMPchar.text,1) / 2,
                             top + row * ZONE_CELL_HEIGHT - minY + RelPos.values[1] + 0xf,2,10,1,0);
              }
              else {
                *outMinX = minX - ZONE_CELL_WIDTH;
              }
            }
          }
        }
      }
    }
  }
}
