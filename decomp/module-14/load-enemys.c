#include "../include/port-integer.h"
#ifdef C2R_PORT
#include <string.h>
#endif

#include "../include/wine-drawing.h"
/* In one unit its neighbour table is the anchored constant at
   anchor + 64 (after LoadEnemys' table) that DrawWorldMap shares, so got-g2-i.c's 64-byte prefix copy is gone. */
#include "../include/npc-kind.h"
#include "../include/menu-state.h"
#include "../include/world-map.h"
#include "../include/map.h"
#include "../include/dungeon.h"
#include "../include/geometry.h"
#include "../include/file.h"
#include "../include/image.h"
#include "../include/text.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/graphics-globals.h"
#include "../include/map-move.h"
#include "../include/frame-buffer.h"
#include "../include/world-globals.h"

/* .dynsym sizes: MiniRelPos 4 bytes (the minimap scroll, two halfwords), gEntityCount,
   gMapMoveCount, frame 4 bytes, Ani4 4 bytes. */
extern int gEntityCount;
extern int gMapMoveCount;
extern int frame;
extern unsigned char Ani4[4];
extern Image24 I_Default24[100];

extern int GetScreenSizeX(void);
extern int IsMovableSmallBlock(int x, int y);
extern int GetAIState(int index);


extern void FillRectC(int x, int y, int width, int height, int red, int green, int blue,
                      int alpha);


enum { WORLD_ZONE_COUNT = 34, WORLD_DIRECTION_COUNT = 4 };

struct Spawn {
    unsigned char count;
    unsigned char x;
    unsigned char y;
    unsigned char width;
    unsigned char height;
    unsigned char kind;
    unsigned char id;
    unsigned char level;
    unsigned char direction;
    unsigned char minimumQuest;
    unsigned char maximumQuest;
    unsigned char unk_b;
    unsigned char unk_c;
};













extern _Bool FileOpen(const char *path, int mode);
extern int WINE_RAND(int);
extern void FileClose(void), FreeEntity(int), FreeEntityData(void), LoadEntitysImage(void);
extern void LoadEntity(int,int,int,int), SetEnemyStat(int,int,int), SetAISubState(int,int,int,int);
extern void getGenableRaandomPos(Map *,int,int,int,int,int), getNPCName(char *,int,int);
#ifndef C2R_PORT
extern void *memcpy(void *,const void *,unsigned);
extern char *strcpy(char *,const char *);
#endif
/* LoadEnemys 0x654d8, 868 bytes */
void LoadEnemys(int mode) {
    int i;
    gEntityCount = 1;
    for (i = 1; i < 25; i++) FreeEntity(i);
    if (mode != 3) {
        struct Spawn spawns[30];
        unsigned char *record;
        unsigned short count;
        int selectedCount = 0;
        int entry;
        if (!MyDungeon.active) {
            FileOpen("data/entity.dat", 1);
            record = FilePoint.data + 3;
            count = FilePoint.data[1] + FilePoint.data[2] * 256;
            for (entry = 0; entry < count; record += 15, entry++) {
                if (record[0] + record[1] * 256 == cumap.id) {
                    memcpy(&spawns[selectedCount], record + 2, 13);
                    selectedCount++;
                }
            }
            FileClose();
        } else {
            for (i = 0; i < MyDungeon.enemyTotal; i++) {
                LoadEntity(gEntityCount, MyDungeon.spawns[i].entityKind, MyDungeon.spawns[i].kind, MyDungeon.spawns[i].id);
                if (MyDungeon.spawns[i].entityKind == 13) {
                    int patterns[16] = {11, 4, 15, 0, 5, 13, 14, 8, 9, 1, 10, 3, 18, 2, 6, 24};
                    gEntity.entities[gEntityCount].pattern = patterns[MyDungeon.index];
                    gEntity.entities[gEntityCount].phase = 0;
                    gEntity.entities[gEntityCount].mana = 1000;
                }
                SetEnemyStat(gEntityCount, MyDungeon.minimumLevel + WINE_RAND(MyDungeon.maximumLevel - MyDungeon.minimumLevel), 0);
                getGenableRaandomPos(&cumap, gEntityCount, 3, 3, cumap.width - 3, cumap.width - 3);
                gEntity.entities[gEntityCount].facing = WINE_RAND(3);
                if (MyDungeon.spawns[i].kind == 73) {
                    getNPCName(gEntity.entities[gEntityCount].name, 73, MyDungeon.spawns[i].id);
                    SetAISubState(gEntityCount, 19, 100, 0);
                }
                gEntityCount++;
            }
            FreeEntityData();
            LoadEntitysImage();
            return;
        }
        if (selectedCount != 0) {
            for (i = 0; i < selectedCount; i++) {
                struct Spawn *spawn = &spawns[i];
                count = spawn->count;
                if (count == 255) {
                    int kind;
                    int actor;
                    NpcKind *npc;
                    for (kind = 0; kind < NPCkindCount; kind++) {
                        if (NPCkind[kind].kind == spawn->kind && NPCkind[kind].index == spawn->id) break;
                    }
                    if (NPCkindCount == kind) continue;
                    if (spawn->minimumQuest && spawn->minimumQuest > Xion.record.mainQuest) continue;
                    if (spawn->maximumQuest && spawn->maximumQuest <= Xion.record.mainQuest) continue;
                    LoadEntity(gEntityCount, 255, NPCkind[kind].kind, NPCkind[kind].index);
                    actor = gEntityCount;
                    npc = &NPCkind[kind];
                    strcpy(gEntity.entities[actor].title, npc->title);
                    strcpy(gEntity.entities[actor].name, npc->name);
                    gEntity.entities[actor].dialogue = npc->dialogue;
                    if (spawn->level == 255)
                        SetEnemyStat(actor, gEntity.entities[0].level, 0);
                    else
                        SetEnemyStat(actor, spawn->level, 0);
                    gEntity.entities[gEntityCount].xy[0] = spawn->width + spawn->x * 20;
                    gEntity.entities[gEntityCount].xy[1] = spawn->height + spawn->y * 20;
                    gEntity.entities[gEntityCount].facing = spawn->direction;
                    gEntityCount++;
                } else {
                    int actor;
                    for (actor = 0; actor < count; actor++) {
                        LoadEntity(gEntityCount, 2, spawn->kind, spawn->id);
                        SetEnemyStat(gEntityCount, spawn->level, 0);
                        getGenableRaandomPos(&cumap, gEntityCount, spawn->x, spawn->y, spawn->width, spawn->height);
                        gEntity.entities[gEntityCount].facing = WINE_RAND(3);
                        gEntityCount++;
                    }
                }
            }
        }
        FreeEntityData();
        LoadEntitysImage();
    }
}



extern void FreeMapUI(void), SetMenuStateVal(int,int), Free(FileAllocation *), QuestValCheck_ETC(int);
/* KeyWorldMap 0x66268, 292 bytes. The selected field is kept as an address in an unsigned: the same body
   with an unsigned char * changes register allocation (115 B differ). */
void KeyWorldMap(int key) {
    int adjacency[WORLD_ZONE_COUNT][WORLD_DIRECTION_COUNT] = {
        {-1,-1,-1,-1},
        {-1,2,-1,-1},
        {4,-1,5,1},
        {-1,-1,-1,-1},
        {-1,-1,2,-1},
        {2,7,29,6},
        {-1,5,-1,-1},
        {-1,8,-1,5},
        {-1,12,9,7},
        {8,10,-1,-1},
        {11,-1,-1,9},
        {12,-1,10,30},
        {13,15,11,8},
        {-1,14,12,-1},
        {-1,-1,15,13},
        {14,16,-1,12},
        {-1,-1,17,15},
        {16,18,-1,32},
        {-1,19,-1,17},
        {20,-1,-1,18},
        {23,21,19,-1},
        {-1,24,-1,20},
        {-1,-1,-1,-1},
        {-1,-1,20,-1},
        {25,-1,27,21},
        {26,-1,24,-1},
        {-1,28,25,-1},
        {24,-1,-1,-1},
        {-1,-1,31,26},
        {5,-1,-1,-1},
        {-1,11,-1,8},
        {28,-1,-1,-1},
        {-1,17,-1,-1},
        {-1,-1,-1,-1},
    };
    unsigned next;
    uintptr_t field;
    switch(key) {
    case -1:field=(uintptr_t)&WMap.selectedZone;next=adjacency[*(unsigned char *)field][0];goto check;
    case -2:field=(uintptr_t)&WMap.selectedZone;next=adjacency[*(unsigned char *)field][2];goto check;
    case -3:field=(uintptr_t)&WMap.selectedZone;next=adjacency[*(unsigned char *)field][3];goto check;
    case -4:field=(uintptr_t)&WMap.selectedZone;next=adjacency[*(unsigned char *)field][1];goto check;
check:
        if(next!=~0u) goto store;
        return;
    case 51:WMap.cellWidth-=5;WMap.cellHeight-=5;return;
    case -5:WMap.cellWidth=100;WMap.cellHeight=80;return;
    case 35:field=(uintptr_t)&WMap.layer;next=*(unsigned char *)field^1;goto store;
    case 57:WMap.cellWidth+=5;WMap.cellHeight+=5;return;
    case -16:case 42:
        FreeMapUI();SetMenuStateVal(2,0);
        Free(&WMap.files[2]);Free(&WMap.files[1]);Free(&WMap.files[0]);QuestValCheck_ETC(9);return;
    default:return;
    }
store:
    *(unsigned char *)field=next;
}


extern Image24 I_MapUI;


extern int GetScreenSizeX(void), GetScreenSizeY(void), GetHScreenSizeY(void);
extern void FillRectShiftAll(int);

extern void TextDraw(const char *,int,int,int,int,int,int), WINESetCursor(int,int,int);
extern void DrawZoneMap(int x,int y,int flags,int mode,int *outMinX,int *outMinY,int *outMaxX, int *outMaxY);
extern void getMapNameIndata(char *,int), DrawWorldMapIcon(int);
#ifndef C2R_PORT
extern void *memset(void *,int,unsigned);
#endif
/* DrawWorldMap 0x67478, 832 bytes */
void DrawWorldMap(void) {
    int x = (GetScreenSizeX()-I_MapUI.width)/2;
    int y = (GetScreenSizeY()-I_MapUI.height)/2;
    short coordinates[WORLD_ZONE_COUNT][2] = {
        {0,0},
        {35,64},
        {47,64},
        {0,0},
        {43,47},
        {51,75},
        {42,86},
        {67,68},
        {80,58},
        {83,73},
        {101,68},
        {99,60},
        {96,50},
        {103,33},
        {122,41},
        {115,56},
        {133,66},
        {78,182},
        {103,185},
        {127,184},
        {126,162},
        {156,153},
        {0,0},
        {129,146},
        {178,148},
        {172,119},
        {172,99},
        {178,168},
        {195,93},
        {57,85},
        {92,66},
        {197,111},
        {70,176},
        {28,165},
    };
    int adjacency[WORLD_ZONE_COUNT][WORLD_DIRECTION_COUNT] = {
        {-1,-1,-1,-1},
        {-1,2,-1,-1},
        {4,-1,5,1},
        {-1,-1,-1,-1},
        {-1,-1,2,-1},
        {2,7,29,6},
        {-1,5,-1,-1},
        {-1,8,-1,5},
        {-1,12,9,7},
        {8,10,-1,-1},
        {11,-1,-1,9},
        {12,-1,10,30},
        {13,15,11,8},
        {-1,14,12,-1},
        {-1,-1,15,13},
        {14,16,-1,12},
        {-1,-1,17,15},
        {16,18,-1,32},
        {-1,19,-1,17},
        {20,-1,-1,18},
        {23,21,19,-1},
        {-1,24,-1,20},
        {-1,-1,-1,-1},
        {-1,-1,20,-1},
        {25,-1,27,21},
        {26,-1,24,-1},
        {-1,28,25,-1},
        {24,-1,-1,-1},
        {-1,-1,31,26},
        {5,-1,-1,-1},
        {-1,11,-1,8},
        {28,-1,-1,-1},
        {-1,17,-1,-1},
        {-1,-1,-1,-1},
    };
    int i;
    FillRectShiftAll(128);
    WINE_DrawImageFaster(&I_MapUI,x,y,I_MapUI.width,I_MapUI.height,0,0,0,ClearVal,getOffScreen());
    for (i = 0; i < WORLD_DIRECTION_COUNT; i++) {
        int selected = WMap.selectedZone;
        int next = adjacency[selected][i];
        if (next != -1) {
            int x1 = coordinates[selected][0]*40/24+x;
            int y1 = coordinates[selected][1]*40/24+y;
            int x2 = coordinates[next][0]*40/24+x;
            int y2 = coordinates[next][1]*40/24+y;
            WINE_DrawLine(x1,y1,x2,y2,0xffdf,128,getOffScreen());
        }
    }
    for (i = 0; i < WORLD_ZONE_COUNT; i++) {
        if (coordinates[i][0] != 0) {
            int drawY = coordinates[i][1]*40/24+y-3;
            ScreenImage *screen = getOffScreen();
            WINE_DrawImage24Fastest(&I_MapUI24[6],coordinates[i][0]*40/24+x-3,drawY,screen);
        }
    }
    WINE_DrawImage24Fastest(&I_MapUI24[7],coordinates[WMap.selectedZone][0]*40/24+x-4,coordinates[WMap.selectedZone][1]*40/24+y-4,getOffScreen());
    WINE_DrawImage24Fastest(&I_MapUI24[5],coordinates[WMap.currentZone][0]*40/24+x-8,coordinates[WMap.currentZone][1]*40/24+y-8,getOffScreen());
    memset(TEMPchar.text,0,255);
    getMapNameIndata(TEMPchar.text,WMap.selectedZone+1000);
    TextDraw(TEMPchar.text,coordinates[WMap.selectedZone][0]*40/24+x+RelPos.values[0],coordinates[WMap.selectedZone][1]*40/24+y+RelPos.values[1]-13,0xffd2,0x30c0,1,1);
    WINESetCursor(coordinates[WMap.selectedZone][0]*40/24+x,coordinates[WMap.selectedZone][1]*40/24+y,170);
    if (coordinates[WMap.selectedZone][1]*40/24+y < GetHScreenSizeY()) {
        DrawZoneMap(m_scale*100,1,2,1,0,0,0,0);
        DrawWorldMapIcon(1);
    } else {
        DrawZoneMap(m_scale*60,1,0,1,0,0,0,0);
    }
}

/* ---- DrawMiniMap 0x67d5c */
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

/* DrawMiniMap -- : draw the walkable-block minimap at (screenX, screenY), at most
   maxWidth x maxHeight pixels, with entities, town markers, map exits and the player.
   The body works on x/y/width/height, copies of the request that it clamps to the map and the screen. */
void DrawMiniMap(int screenX, int screenY, int maxWidth, int maxHeight)

{
  ScreenImage *screen;
  int x;
  int y;
  int width;
  int height;
  unsigned short playerX;
  unsigned short playerY;
  unsigned short *pixel;
  unsigned short *pixels;
  unsigned color;
  int row;
  int col;
  int i;
  int kind;
  short marker;
  int clipWidth;
  int clipHeight;
  int left;
  int top;
  int exitWidth;
  int exitHeight;
  int halfWidth;
  int halfHeight;

  screen = getOffScreen();
  x = screenX;
  y = screenY;
  width = maxWidth;
  height = maxHeight;
  if (x < 0) x = 0;
  if (width > cumap.width * 2) width = cumap.width * 2;
  if (height > cumap.height * 2) height = cumap.height * 2;
  playerX = gEntity.entities[0].xy[0] / 10;
  playerY = gEntity.entities[0].xy[1] / 10;
  if (playerX > cumap.width * 2) playerX = cumap.width * 2 - 1;
  if (playerY > cumap.height * 2) playerY = cumap.height * 2 - 1;
  if (cumap.width * 2 <= width)
    MiniRelPos[0] = (cumap.width * 2 - width) / 2;
  else {
    halfWidth = width / 2;
    if (playerX <= halfWidth)
      MiniRelPos[0] = 0;
    else if (playerX >= cumap.width * 2 - halfWidth)
      MiniRelPos[0] = cumap.width * 2 - width;
    else
      MiniRelPos[0] = playerX - halfWidth;
  }
  if (cumap.height * 2 <= height)
    MiniRelPos[1] = (cumap.height * 2 - height) / 2;
  else {
    halfHeight = height / 2;
    if (playerY <= halfHeight)
      MiniRelPos[1] = 0;
    else if (playerY >= cumap.height * 2 - halfHeight)
      MiniRelPos[1] = cumap.height * 2 - height;
    else
      MiniRelPos[1] = playerY - halfHeight;
  }
  if (x + width > ScreenSize.values[0]) x = ScreenSize.values[0] - width;
  if (y + height > ScreenSize.values[1]) y = ScreenSize.values[1] - height;

  for (row = 0; row < cumap.height * 2; row++) {
    pixel = (unsigned short *)screen->pixels + (x + 1) + (y + 1 + row) * GetScreenSizeX();
    for (col = 0; col < cumap.width * 2; col++) {
      if (col < width && row < height) {
        if (IsMovableSmallBlock(col + MiniRelPos[0],row + MiniRelPos[1]) == 1) {
          color = (*pixel | *pixel << 16) & 0x7e0f81f;
          color >>= 1;
          *pixel = ((color & 0x7e00000) >> 16) | (color & 0xf81f);
        }
        else {
          color = ((*pixel | *pixel << 16) & 0x7e0f81f) + 0x7c0f81f;
          color >>= 1;
          *pixel = (color & 0xf81f) | ((color & 0x7e00000) >> 16);
        }
      }
      pixel++;
    }
  }

  for (i = 0; i < gEntityCount; i++) {
    if ((short)(gEntity.entities[i].xy[0] / 10) - MiniRelPos[0] + 3 < width &&
        (short)(gEntity.entities[i].xy[1] / 10) - MiniRelPos[1] + 3 < height &&
        GetAIState(i) != 50) {
      if (gEntity.entities[i].dialogue & 8) {
        WINE_DrawImageFaster(I_Default,
                             (short)(gEntity.entities[i].xy[0] / 10) - 5 - MiniRelPos[0] + x,
                             (short)(gEntity.entities[i].xy[1] / 10) - 5 - MiniRelPos[1] + y,13,13,0,0,
                             0,0xf81f,getOffScreen());
      }
      else if (gEntity.entities[i].dialogue & 0x40) {
        WINE_DrawImageFaster(I_Default,
                             (short)(gEntity.entities[i].xy[0] / 10) - 5 - MiniRelPos[0] + x,
                             (short)(gEntity.entities[i].xy[1] / 10) - 5 - MiniRelPos[1] + y,13,13,26,0,
                             0,0xf81f,getOffScreen());
      }
      else if (gEntity.entities[i].dialogue & 0x1000) {
        WINE_DrawImageFaster(I_Default,
                             (short)(gEntity.entities[i].xy[0] / 10) - 5 - MiniRelPos[0] + x,
                             (short)(gEntity.entities[i].xy[1] / 10) - 5 - MiniRelPos[1] + y,13,13,13,0,
                             0,0xf81f,getOffScreen());
      }
      else {
        FillRectC((short)(gEntity.entities[i].xy[0] / 10) + RelPos.values[0] + 1 - MiniRelPos[0] + x,
                  (short)(gEntity.entities[i].xy[1] / 10) + RelPos.values[1] + 1 - MiniRelPos[1] + y,3,3,
                  255,0,0,255);
      }
      if (gEntity.entities[i].type == 255) {
        if (gEntity.entities[i].questComplete != 0) {
          WINE_DrawImage24(&I_Default24[57],
                           (short)(gEntity.entities[i].xy[0] / 10) + 1 - MiniRelPos[0] + x,
                           (short)(gEntity.entities[i].xy[1] / 10) + 1 - MiniRelPos[1] + y - 2 -
                           Ani4[frame % 4],4,8,0,0,0,32,getOffScreen());
        }
        else if (gEntity.entities[i].subQuestCount != 0) {
          WINE_DrawImage24(&I_Default24[56],
                           (short)(gEntity.entities[i].xy[0] / 10) + 1 - MiniRelPos[0] + x - 1,
                           (short)(gEntity.entities[i].xy[1] / 10) + 1 - MiniRelPos[1] + y - 2 -
                           Ani4[frame % 4],6,8,0,0,0,32,getOffScreen());
        }
      }
    }
  }

  kind = -1;
  if (cumap.id == 500) kind = 0;
  if (cumap.id == 520) kind = 1;
  if (cumap.id == 540) kind = 2;
  if (cumap.id == 560) kind = 3;
  if (cumap.id == 580) kind = 4;
  {
    int markers[5][3][2] = {
      {{870,405},{201,622},{0,0}},
      {{350,500},{300,120},{0,0}},
      {{170,240},{1120,400},{0,0}},
      {{900,170},{600,660},{0,0}},
      {{0,0},{0,0},{0,0}}
    };

    if (kind >= 0) {
      for (marker = 0; marker < 3; marker++) {
        if (markers[kind][marker][0] != 0) {
          int scrollX = MiniRelPos[0],scrollY = MiniRelPos[1];
          int markerX = markers[kind][marker][0];
          int markerY = markers[kind][marker][1];
          int drawX = markerX / 10 - 5 - scrollX + x;
          int drawY = markerY / 10 - 5 - scrollY + y;
          ScreenImage *markerScreen = getOffScreen();
          /* Clamps as MIN/MAX expressions: GCC folds them to MIN_EXPR/MAX_EXPR and TER expands them inside the
             call, so the I_Default address is loaded before the first division, as in retail. */
          clipWidth = MIN(width - (markerX / 10 - 5 - scrollX), 13);
          clipHeight = MIN(height - (markerY / 10 - 5 - scrollY), 13);
          WINE_DrawImageFaster(I_Default,drawX,drawY,MAX(clipWidth, 0),
                               MAX(clipHeight, 0),marker * 13,0,0,0xf81f,markerScreen);
        }
      }
    }
  }

  pixels = (unsigned short *)screen->pixels;
  for (i = 0; i < gMapMoveCount; i++) {
    left = gMapMove.records[i].x * 2 - MiniRelPos[0] + x + 1;
    exitWidth = gMapMove.records[i].width * 2;
    top = gMapMove.records[i].y * 2 - MiniRelPos[1] + y + 1;
    exitHeight = gMapMove.records[i].height * 2;
    if (left < x) {
      exitWidth += left - x;
      left = x;
    }
    if (top < y) {
      exitHeight += top - y;
      top = y;
    }
    if (left > x + width + 1) left = x + width + 1;
    else if (left < x) left = x;
    if (top > y + height + 1) top = y + height + 1;
    else if (top < y) top = y;
    clipWidth = x + width - left + 1;
    if (exitWidth <= clipWidth) clipWidth = exitWidth < 0 ? 0 : exitWidth;
    clipHeight = y + height - top + 1;
    if (exitHeight <= clipHeight) clipHeight = exitHeight < 0 ? 0 : exitHeight;
    for (row = top; row < top + clipHeight; row++) {
      for (col = left; col < left + clipWidth; col++) {
        pixels[col + row * GetScreenSizeX()] = 0x7e0;
      }
    }
  }

  {
    FillRectC((short)(gEntity.entities[0].xy[0] / 10) + RelPos.values[0] - MiniRelPos[0] + x,
              (short)(gEntity.entities[0].xy[1] / 10) + RelPos.values[1] - MiniRelPos[1] + y, 5, 5, 255, 255, 255, 128);
  }
  WINE_DrawRect(x,y,width + 2,height + 2,0xffdf,255,getOffScreen());
}
