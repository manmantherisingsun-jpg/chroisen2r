#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

/* original obj04, InitEnemyTown .. TouchEnemyTownItem (13 functions) in retail address order.
   getEnemyTownName moved to decomp/module-04/draw-enemy-town-ui.c and
   decomp/module-04/key-enemy-town-clear.c. */
#include "../include/item-state.h"
#include "../include/frame-buffer.h"
#include "../include/enemy-town.h"
#include "../include/menu-state.h"
#include "../include/graphics-state.h"
#include "../include/options.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/world-globals.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/runtime-globals.h"
#include "../include/map.h"
#include "../include/file.h"
#include "../include/world-state.h"
#include "../include/wine-drawing.h"
#include "../include/image.h"
#include "../include/primitive.h"
#include "../include/item.h"
#include "../include/item-banks.h"
#include "../include/item-globals.h"
#include "../include/item-icon-state.h"
#include "../include/selected-items.h"
#include "../include/effects.h"
#include "../include/input-state.h"
#include "../include/default-images.h"
#include "../include/world-tags.h"
#include "../include/npc-kind.h"
#include "../include/event.h"
#include "../include/dungeon.h"
#include "../include/audio-globals.h"
#include "../include/event-state.h"
#include "../include/file-state.h"
#include "../include/event-globals.h"

extern Image24 I_EnemyTown24[8];
extern void TimerCB(int timer);
extern void KeyFusion2(int key), KeySMSRequestion(int key), KeyExtreamModeCall1(int key),
    KeyDungeonInPopup(int key), KeyAlzzaPopup(int key), KeyQuestPrizeSelectItem(int key),
    KeyExtreamModeCall2(int key), KeyDungeonInfo(int key), ClosePopup(void);
extern int GetValDECODE(int value, int key);
extern void MC_mdaVibrator(int duration, int enable);
extern int GetScreenSizeX(void), GetScreenSizeY(void);
extern void FillRectShift(int x, int y, int width, int height, int color);
extern void SoundStop(void);
extern long long MC_knlCurrentTime(void);
extern void MC_knlSetTimer(int id, int zero, long long interval, int extra);
extern int str_width(const void *input, int scale);
extern int GetAIState(int slot);
extern int IsSealedSaveDataSlot(unsigned slot);
struct EffSlot {
    unsigned char a;
    char unused;
    unsigned char b, c;
    char rest[8];
};
struct EffSetS {
    char pad[7];
    struct EffSlot slot[20];
};

/* InitEnemyTown 0x2cdd0, 28 bytes */
void InitEnemyTown(void) {
    gEnemyTown.wave = 0;
    gEnemyTown.transitionTimer = 255;
    gEnemyTown.elapsed = 0;
    gEnemyTown.damageTotal = 0;
    gEnemyTown.signedUnk10 = 0;
    gEnemyTown.signedHits = 0;
}
#include <stddef.h>
struct Map;
extern struct Map cumap;
extern int WINE_RAND(int limit);
extern void LoadEntity(int entity, int type, int kind, int variant);
extern void SetEnemyStat(int entity, int level, int mode);
extern void getGenableRaandomPos(struct Map *map, int entity, int x, int y, int width, int height);
extern void SetAIState(int entity, int state);
extern void FreeEntityData(void);
extern void LoadEntitysImage(void);
_Static_assert(sizeof(EnemyTown) == 40, "enemy-town allocation");
_Static_assert(offsetof(EnemyTown, kinds) == 18, "enemy kinds");
_Static_assert(sizeof(Entity) == 4356, "actor stride");

/* StartEnemyTown 0x2cdec, 324 bytes */
void StartEnemyTown(void)
{
    int count;
    gEntityCount = 1;
    for (count = 0; count < gEnemyTown.population; count++) {
        int choice;
        unsigned char kind;
        do {
            choice = WINE_RAND(3);
            kind = gEnemyTown.kinds[choice];
        } while (kind == 0);
        LoadEntity(gEntityCount, 1, kind, gEnemyTown.variants[choice]);
        {
            int entity = gEntityCount;
            int level = gEnemyTown.minimumLevel;
            int extra = WINE_RAND(gEnemyTown.maximumLevel - level);
            SetEnemyStat(entity, level + extra, 0);
        }
        getGenableRaandomPos(&cumap, gEntityCount, gEnemyTown.spawnX - 3, gEnemyTown.spawnY - 3, 6, 6);
        {
            int entity = gEntityCount;
            int facing = WINE_RAND(3);
            gEntity.entities[entity].facing = facing;
        }
        SetAIState(gEntityCount, 50);
        gEntityCount++;
    }
    {
        int entity = gEntityCount;
        int type = WINE_RAND(3) + 9;
        LoadEntity(entity, type, gEnemyTown.kinds[4], gEnemyTown.variants[4]);
    }
    SetEnemyStat(gEntityCount, gEnemyTown.maximumLevel, 0);
    getGenableRaandomPos(&cumap, gEntityCount, gEnemyTown.spawnX - 3, gEnemyTown.spawnY - 3, 6, 6);
    {
        int entity = gEntityCount;
        int facing = WINE_RAND(3);
        gEntity.entities[entity].facing = facing;
    }
    SetAIState(gEntityCount, 50);
    gEntityCount++;
    FreeEntityData();
    LoadEntitysImage();
    gEnemyTown.wave = 0;
}
extern int WINE_RAND(int);
extern int IsMovable(Map *,int,int);

/* SetEnemyTownGenPoint 0x2cf30, 220 bytes */
void SetEnemyTownGenPoint(int cx,int cy) {
    for(;;) {
        int a=WINE_RAND(10);
        int y=WINE_RAND(10);
        int x;
        if(a*a+y+y<=48) continue;
        switch(WINE_RAND(3)) {
        case 1: a=-a; break;
        case 2: y=-y; break;
        case 3: a=-a; y=-y; break;
        }
        x=a+cx;
        if(x<=2) continue;
        if(x>=cumap.width-3) continue;
        y=y+cy;
        if(y<=2) continue;
        if(y>=cumap.height-3) continue;
        if(!IsMovable(&cumap,x*20,y*20)) continue;
        if(!IsMovable(&cumap,x*20,y*20+20)) continue;
        if(!IsMovable(&cumap,x*20,y*20-20)) continue;
        if(!IsMovable(&cumap,x*20+20,y*20)) continue;
        if(!IsMovable(&cumap,x*20-20,y*20)) continue;
        gEnemyTown.spawnX=x;
        gEnemyTown.spawnY=y;
        return;
    }
}
/* Retail keeps "data/enmtown.dat" in the merged string pool (0x9f079); the named array in its own section stored it twice. */
#include "../include/enemy-town.h"
#ifndef C2R_PORT
_Static_assert(sizeof(int) == 4 && sizeof(long) == 4 && sizeof(void *) == 4, "ARM32 matching widths");
#endif
extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
extern int LoadEvent(int event);
extern void SetEnemyTownGenPoint(int, int);

void LoadEnemyTown(void) {
    int number = 0;
    int offset;
    int end;
    unsigned char *data;
    unsigned short id;
    FileOpen("data/enmtown.dat", 1);
    data = FilePoint.data;
    id = cumap.id;
    end = data[1] * 14;
    for (offset = 0; offset != end; offset += 14) {
        unsigned char *row = data + 3 + offset;
        if (row[0] + row[1] * 256 == id) {
            gEnemyTown.kinds[0] = row[2];
            gEnemyTown.variants[0] = row[3];
            gEnemyTown.kinds[1] = row[4];
            gEnemyTown.variants[1] = row[5];
            gEnemyTown.kinds[2] = row[6];
            gEnemyTown.variants[2] = row[7];
            gEnemyTown.kinds[3] = row[8];
            gEnemyTown.variants[3] = row[9];
            gEnemyTown.kinds[4] = row[10];
            gEnemyTown.variants[4] = row[11];
            gEnemyTown.minimumLevel = row[12];
            gEnemyTown.maximumLevel = row[13];
            gEnemyTown.tableIndex = number;
        }
        number++;
    }
    FileClose();
    {
        int level;
        unsigned char width = 20;
        unsigned char height = 10;
        level = (gEnemyTown.maximumLevel + gEnemyTown.minimumLevel) >> 1;
        gEnemyTown.damageTotal = 0;
        gEnemyTown.wave = 254;
        gEnemyTown.attackCount = 0;
        gEnemyTown.hits = 0;
        gEnemyTown.transitionTimer = 0;
        gEnemyTown.elapsed = 0;
        gEnemyTown.generated = 0;
        if (level * 15 <= 849) {
            width = level * 15 / 50 + 3;
        }
        gEnemyTown.population = width;
        if (level * 8 < 400) {
            height = level * 8 / 50 + 2;
        }
        gEnemyTown.unk_21 = height;
        gEnemyTown.total = height * width;
        gEnemyTown.killed = 0;
    }
    SetEnemyTownGenPoint(gEntity.entities[0].xy[0] / 20, gEntity.entities[0].xy[1] / 20);
    LoadEvent(400);
}
/* Packed-image loaders..0x4f96c. */
extern void PackedImageLoad(void *, const char *, int);

/* LoadEnemyTownImage (0x2d148). */
/* LoadEnemyTownImage 0x2d148, 28 bytes */
void LoadEnemyTownImage(void) {
    PackedImageLoad(I_EnemyTown24, "image/etown.dat", 8);
}
extern void CallPopupDelay(int, int, int, int), LoadEnemyTownImage(void);

/* EnemyTownClear (0x2d164): grade the run and choose its mark reward. */
void EnemyTownClear(void) {
    EnemyTown *town = &gEnemyTown;
    int elapsed = town->elapsed;
    unsigned threshold;
    int result;

    temptime = elapsed;
    etownclass = 3;
    threshold = town->generated;
    if (elapsed >= (int)threshold * 5) {
        if (elapsed < (int)threshold * 20) {
            etownclass = 2;
        } else {
            etownclass = 1;
            if (elapsed >= (int)threshold * 100) {
                etownclass = 0;
            }
        }
    }
    if (town->hits == 0) {
        etownclass += 2;
    } else if (town->hits > 9) {
        goto reward;
    }
    etownclass++;
reward:
    if (etownclass < 0) {
        etownclass = 0;
    }
    if (etownclass > 3) {
        etownclass = 3;
    }
    markcount = (town->tableIndex + 1) * etownclass;
    result = WINE_RAND((markcount + 1) / 2);
    /* The original draws again on the nonnegative path. */
    if (result + markcount / 2 < 0) {
        result = 0;
    } else {
        result = WINE_RAND((markcount + 1) / 2) + markcount / 2;
    }
    town->wave = 255;
    markcount = result;
    CallPopupDelay(210, 0, 0, 50);
    LoadEnemyTownImage();
}
/* Image free loops below . An index walk lets -Os hoist the end pointer. */
struct ImageSlot {
    int words[4];
};
extern Image24 I_TouchUI[51], I_EnemyTown24[8], I_Dungeon24[10], I_Dungeon[3], I_Strenthen[5], I_Strenthen24[5];
extern void ImageFree(Image24 *slot);

/* FreeEnemyTownImage 0x2d240, 32 bytes */
void FreeEnemyTownImage(void) {
    int index = 0;
    do {
        ImageFree(&I_EnemyTown24[index]);
        index++;
    } while (index != 8);
}
/* A typed killed count preserves its load before the target spill. */





extern int WINE_RAND(int), RegenEnemy(int), GetMenuStateVal(int);
extern void SetEnemyTownGenPoint(int,int), getGenableRaandomPos(struct Map *,int,int,int,int,int);

/* OperateEnemyTown 0x2d260, 324 bytes */
void OperateEnemyTown(void) {
 int wave=gEnemyTown.wave;
 if(wave==255)return;
 int pop=gEnemyTown.population;
 int killed=gEnemyTown.killed;
 int target=(wave+1)*pop;
 if(killed>=target && gEnemyTown.transitionTimer<200) gEnemyTown.transitionTimer=201;
 unsigned int frame=gEnemyTown.frame;
 if((unsigned char)(frame%3)==0 && wave!=254) {
  int total=gEnemyTown.total, count=gEnemyTown.generated, ceiling=target;
  if(ceiling>total)ceiling=total;
  if(count<ceiling) {
   if(RegenEnemy(WINE_RAND(pop-1)+1)==1)gEnemyTown.generated++;
  } else if(gEnemyTown.unk_21==wave) {
   if(total>=count) {
    if(RegenEnemy(pop+1)==1)gEnemyTown.generated++;
   } else if((unsigned char)(frame%50)==0) RegenEnemy(WINE_RAND(pop-1)+1);
  }
 }
 gEnemyTown.frame++;
 unsigned char timer=gEnemyTown.transitionTimer;
 if(timer<30 || (unsigned char)(timer+55)<9) gEnemyTown.transitionTimer++;
 else if(timer==210) {
  gEnemyTown.wave++;
  SetEnemyTownGenPoint(gEnemyTown.spawnX, gEnemyTown.spawnY);
  gEnemyTown.transitionTimer=0;
  int i;
  for(i=1;i<gEntityCount;i++)
   if(gEntity.entities[i].type!=200)
    getGenableRaandomPos(&cumap,i,gEnemyTown.spawnX-3,gEnemyTown.spawnY-3,6,6);
 }
 if(GetMenuStateVal(0)!=7) gEnemyTown.elapsed++;
}
extern Image24 I_Default[];
extern unsigned char Blend[];

void DrawEnemyTownBase(void) {
    if(gEnemyTown.wave==255)return;
    unsigned char frame=gEnemyTown.transitionTimer;
    if(frame<10) { int py=gEnemyTown.spawnY,px=gEnemyTown.spawnX;
        int x=px*20-RelPos.values[0],y=py*20-RelPos.values[1];
        int width=I_Default[40].width,height=I_Default[40].height;
        void *screen=getOffScreen();
        WINE_DrawImageEffect(&I_Default[40],x,y,width,height,0,0,0,Blend+0xc00,(unsigned char)(frame*3),0,0,screen); }
    else if(frame>200) { int py=gEnemyTown.spawnY,px=gEnemyTown.spawnX;
        int x=px*20-RelPos.values[0],y=py*20-RelPos.values[1];
        int width=I_Default[40].width,height=I_Default[40].height;
        void *screen=getOffScreen();
        WINE_DrawImageEffect(&I_Default[40],x,y,width,height,0,0,0,Blend+0xc00,(unsigned char)((210-frame)*3),0,0,screen); }
    else { int py=gEnemyTown.spawnY,px=gEnemyTown.spawnX;
        int x=px*20-RelPos.values[0],y=py*20-RelPos.values[1];
        int width=I_Default[40].width,height=I_Default[40].height;
        void *screen=getOffScreen();
        WINE_DrawImageEffect(&I_Default[40],x,y,width,height,0,0,0,Blend+0xc00,32,0,0,screen); }
}
enum {
    ENEMY_TOWN_TABS = 4,
    TAB_NAME_LENGTH = 50,
    MART_COLUMNS = 5,
    MART_ROWS = 5,
    SLOT_SIZE = 38,
    ICON_FRAMES = 3,       /* I_Default[3] is a strip of three equal frames */
    TOKEN_PRICE = 9000     /* invented name: the grid shows price / 9000, at least 1 */
};
extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int), GetMenuStateVal2(int);
extern int GetItemCount(int, int);
extern void DrawMainBase(int);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawScrollBar(int, int, int, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void SetTouchAreaNewEx(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);
extern void DrawItemIcon(Image24 *, int, int, int);
extern int DrawDigit24(Image24 *, int, int, unsigned, int, int, int, int);
extern int DrawItemName(Item *, int, int, int, int, int, int, int, int);
extern void DrawItemDescript(Item *, int, int, int, int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
extern int sprintf(char *, const char *, ...);
#endif

/* DrawEnemyTownItem 0x2d4e0, 1882 bytes */
void DrawEnemyTownItem(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 120;
    int i;
    int page;
    int row;
    int col;
    int width;
    char names[ENEMY_TOWN_TABS][TAB_NAME_LENGTH];
    char text[256];

    strcpy(names[0], ppStr.text + 318000);
    strcpy(names[1], ppStr.text + 319000);
    strcpy(names[2], ppStr.text + 320000);
    strcpy(names[3], ppStr.text + 321000);
    DrawMainBase(0);
    DrawUIBox24WidthAlpha2(&I_MainUI24[104], x + m_scale * 5, y + m_scale * 11, m_scale * 230, 10, 255, 0);
    DrawUIBox24(&I_MainUI24[129], x + m_scale * 10, y + m_scale * 11, m_scale * 220, m_scale * 22, 2);
    sprintf(text, "%s: %d", ppStr.text + 317000, GetItemCount(33, 179));
    TextDraw_F(text, x + RelPos.values[0] + m_scale * 110, y + RelPos.values[1] + m_scale * 15, 1, 9, m_scale, 1);

    for (i = 0; i < ENEMY_TOWN_TABS; i++) {
        if (GetMenuStateDepth() >= 2 && GetMenuStateVal(2) == i) {
            DrawUIBox24WidthAlpha2(&I_MainUI24[123], x - m_scale * 4 - 1, y + m_scale * 44 + i * 47 * m_scale - 1, m_scale * 49, 20, 255, 0);
            TextDrawSentence(names[i], x + m_scale * 20 + RelPos.values[0], y + m_scale * 62 + i * 47 * m_scale + RelPos.values[1], 90, 22, 21, 10, 0, 255, 255, m_scale, 1);
            WINESetCursorTarget(x + m_scale * 20, y + m_scale * 58 + i * 47 * m_scale, 170);
        } else {
            DrawUIBox24WidthAlpha2(&I_MainUI24[122], x - m_scale * 2, y + m_scale * 46 + i * 47 * m_scale, m_scale * 44, 10, 255, 0);
            TextDrawSentence(names[i], x + m_scale * 20 + RelPos.values[0], y + m_scale * 62 + i * 47 * m_scale + RelPos.values[1], 100, 22, 1, 10, 0, 255, 255, m_scale, 1);
        }
        SetTouchArea(x, y + m_scale * 40 + i * 47 * m_scale, m_scale * 40, m_scale * 38, 0, i + 6);
    }

    page = GetMenuStateVal2(3);
    if (LoadItemCount > MART_ROWS * MART_COLUMNS) {
        DrawScrollBar(x + m_scale * 235, y + m_scale * 46, m_scale * 180, (LoadItemCount + MART_COLUMNS - 1) / MART_COLUMNS * SLOT_SIZE * m_scale, m_scale * 190, page * SLOT_SIZE);
    }

    for (row = 0; row < MART_ROWS; row++) {
        for (col = 0; col < MART_COLUMNS; col++) {
            SetTouchArea(x + m_scale * 40 + col * SLOT_SIZE * m_scale, y + m_scale * 41 + row * SLOT_SIZE * m_scale, m_scale * 40, m_scale * 38, 0, row * MART_COLUMNS + col + 11);
            WINE_DrawImage24Fastest(&I_MainUI24[108], x + m_scale * 42 + col * SLOT_SIZE * m_scale, y + m_scale * 40 + row * SLOT_SIZE * m_scale + 1, getOffScreen());
            if (GetMenuStateVal(3) - page * MART_COLUMNS == row * MART_COLUMNS + col && GetMenuStateDepth() == 3) {
                WINE_DrawImage24Fastest(&I_MainUI24[109], x + m_scale * 38 + col * SLOT_SIZE * m_scale + 1, y + m_scale * 36 + row * SLOT_SIZE * m_scale, getOffScreen());
                WINESetCursorTarget(x + m_scale * 62 + col * SLOT_SIZE * m_scale, y + m_scale * 61 + row * SLOT_SIZE * m_scale, 170);
            }
            if (MartItem.records[row * MART_COLUMNS + col].kind != 0) {
                DrawItemIcon(&I_Icon[row * MART_COLUMNS + col], x + m_scale * 51 + col * SLOT_SIZE * m_scale, y + m_scale * 50 + row * SLOT_SIZE * m_scale, 0);
                DrawDigit24(&I_Default24[28], x + m_scale * 70 + col * SLOT_SIZE * m_scale, y + m_scale * 64 + row * SLOT_SIZE * m_scale,
                            MartItem.records[row * MART_COLUMNS + col].signedPrice >= TOKEN_PRICE ? MartItem.records[row * MART_COLUMNS + col].signedPrice / TOKEN_PRICE : 1,
                            m_scale * 5, 10, 0, 2);
            }
        }
    }

    if (GetMenuStateDepth() == 3 && MartItem.records[GetMenuStateVal(3) - page * MART_COLUMNS].kind != 0) {
        if (Xion.record.showDescription == 0) {
            width = DrawItemName(pSelectedItem.items[0], x + m_scale * 9 + RelPos.values[0], y + m_scale * 218 + RelPos.values[1], 999, 17, 17, 0, 0, 1);
            DrawUIBox24(&I_Default24[23], x + m_scale * 7, y + m_scale * 214, m_scale * 55 + width, m_scale * 20, 0);
            width = DrawItemName(pSelectedItem.items[0], x + m_scale * 9 + RelPos.values[0], y + m_scale * 218 + RelPos.values[1], 999, 17, 0, 0, 0, 0);
            /* frame height, then the source offset of frame 1 (frame * height / frames) */
            WINE_DrawImageFaster(&I_Default[3], x + m_scale * 15 + width, y + m_scale * 220, I_Default[3].width, I_Default[3].height / ICON_FRAMES, 0, 1 * I_Default[3].height / ICON_FRAMES, 0, ClearVal, getOffScreen());
            SetTouchAreaNewEx(x + m_scale * 25 + width, y + m_scale * 218, 40, 15, m_scale * 3, 0);
        } else {
            DrawItemDescript(&MartItem.records[GetMenuStateVal(3) - page * MART_COLUMNS], x + m_scale * 67 + GetMenuStateVal(3) % MART_COLUMNS * SLOT_SIZE * m_scale, y + m_scale * 62 + (GetMenuStateVal(3) / MART_COLUMNS - page) * SLOT_SIZE * m_scale, 0, 0);
        }
    }
}
/* Entity and menu leaves below . Callees stay external. */
/* The target addresses the position as entity + 0xfe8 plus a 4-byte index,
   and entity + 0xfea plus 4 for y. */





extern int IsMovable(Map *map, int x, int y);
extern void ChangeToVector(int *x, int *y, int scale);
extern int DistanceCheck(int x1, int y1, int x2, int y2);
extern int MovePosX(const unsigned short *map, int delta, unsigned short *x, unsigned short *y, int mode);
extern int MovePosY(const Map *map, int delta, unsigned short *x, unsigned short *y, int mode);
extern int EnemyMove(int slot, int heading, int facing);
extern int IsHeatableEntity(int slot);
extern void SetAIState(int slot, int state);
extern int WINE_RAND(int span);
extern int GetItemCount(int kind, int index);
extern void CallPopup(int kind, int first, int second);
extern int GetMenuStateVal(int slot);
extern int SaveData(int slot);
extern void LoadSelectedItemIcon(Item **items, int count);
extern void LoadItemIcon(void *dest, int kind, int frame);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern void QuestValCheck_ETC(int kind);
extern void FrameGoCursor(void);

extern struct {
    unsigned short x;
    unsigned short y;
    unsigned short frame;
}
 Cursor;
/* Slice strides retain separate position bases and the +4 signed loads. */
struct PosX { short pad[2], value, tail; };
struct PosY { short pad[2], value; };

void BuyEnemyTownItem(void) {
    unsigned char kind = pSelectedItem.items[0]->kind;
    int count;
    int value;
    int quota;
    if ((unsigned)(kind - 1) <= 30) {
        count = GetItemCount(33, 179);
        value = pSelectedItem.items[0]->signedPrice;
        quota = value > 8999 ? value / 9000 : 1;
        if (count >= quota) CallPopup(43, 0, 0);
        else CallPopup(44, 0, 0);
        return;
    }
    if (kind <= 33) CallPopup(130, 1, 0);
}
extern int getSelectedNpcMenu(int, int), LoadMartItem(int, int, int, int, int);
extern void SetSound(unsigned char value);
extern void SetMenuStateVal(int, int), SetMenuStateVal2(int, int);
extern void LoadItemIcon(void *, int, int), SetpSelectedItem(Item *), BuyEnemyTownItem(void);

/* KeyEnemyTownItem 0x2dc9c, 940 bytes */
/* Navigate the enemy-town shop categories and its paged item grid. */
void KeyEnemyTownItem(int key)
{
    int menu;
    int next;
    if (GetMenuStateDepth() == 2) {
        switch (key) {
        case -5:
        case -4:
            SetMenuStateVal(0, 3);
            SetpSelectedItem(MartItem.records);
            break;
        case -16:
            SetMenuStateVal(-1, 1);
            break;
        case -2:
            next = GetMenuStateVal(2) + 1;
            if (next > 3) next = 0;
            SetMenuStateVal(next, 2);
            menu = getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1));
            LoadItemCount = LoadMartItem(menu, GetMenuStateVal(2), 0, 0, 200);
            LoadItemIcon(&MartItem, 25, 0);
            break;
        case -1:
            next = GetMenuStateVal(2) - 1;
            if (next < 0) next = 3;
            SetMenuStateVal(next, 2);
            menu = getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1));
            LoadItemCount = LoadMartItem(menu, GetMenuStateVal(2), 0, 0, 200);
            LoadItemIcon(&MartItem, 25, 0);
            break;
        }
    } else if (GetMenuStateDepth() == 3) {
        switch (key) {
        case -16:
            SetMenuStateVal(-1, 2);
            SetSound(130);
            break;
        case -5:
            BuyEnemyTownItem();
            SetSound(130);
            break;
        case 35:
            Xion.record.showDescription ^= 1;
            break;
        case -2:
            next = GetMenuStateVal(3) + 5;
            if (LoadItemCount <= next) next = (next + LoadItemCount) % 5;
            SetMenuStateVal(next, 3);
            SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
            break;
        case -1:
            next = GetMenuStateVal(3) - 5;
            if (next < 0) {
                next += LoadItemCount;
                while (next >= LoadItemCount) next -= 5;
            }
            SetMenuStateVal(next, 3);
            SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
            break;
        case -4:
            next = GetMenuStateVal(3) + 1;
            if (LoadItemCount <= next) next = 0;
            SetMenuStateVal(next, 3);
            SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
            break;
        case -3:
            next = GetMenuStateVal(3) - 1;
            if (next < 0) next = LoadItemCount - 1;
            SetMenuStateVal(next, 3);
            SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
            break;
        }
        /* Scroll the five-column item page to keep the selection visible. */
        if (GetMenuStateVal2(3) + 4 < GetMenuStateVal(3) / 5) {
            SetMenuStateVal2(GetMenuStateVal(3) / 5 - 4, 3);
            menu = getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1));
            LoadItemCount = LoadMartItem(menu, GetMenuStateVal(2), GetMenuStateVal2(3), 0, 200);
            LoadItemIcon(&MartItem, 25, 0);
            SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
        }
        if (GetMenuStateVal(3) / 5 < GetMenuStateVal2(3)) {
            SetMenuStateVal2(GetMenuStateVal(3) / 5, 3);
            menu = getSelectedNpcMenu(gEntity.entities[Xion.record.npc].dialogue, GetMenuStateVal(1));
            LoadItemCount = LoadMartItem(menu, GetMenuStateVal(2), GetMenuStateVal2(3), 0, 200);
            LoadItemIcon(&MartItem, 25, 0);
            SetpSelectedItem(&MartItem.records[GetMenuStateVal(3) - GetMenuStateVal2(3) * 5]);
        }
    }
}
extern int GetMenuStateDepth(void),GetMenuStateVal(int),GetMenuStateVal2(int);
extern void SetMenuStateVal(int,int),KeyEnemyTownItem(int),SetpSelectedItem(Item *),LoadItemIcon(void *,int,int);
extern int getSelectedNpcMenu(int,int),LoadMartItem(int,int,int,int,int);

/* TouchEnemyTownItem 0x2e048, 400 bytes */
void TouchEnemyTownItem(unsigned area) {
    if(GetMenuStateDepth()==2) {
        if(area-6<4) {
            int npc,menu;
            SetMenuStateVal(area-6,2);
            npc=gEntity.entities[Xion.record.npc].dialogue;
            menu=getSelectedNpcMenu(npc,GetMenuStateVal(1));
            LoadItemCount=LoadMartItem(menu,GetMenuStateVal(2),0,0,200);
            LoadItemIcon(MartItem.records,25,0);
        } else if(area-11<25) {
            int slot,page;
            area-=11;KeyEnemyTownItem(-5);
            slot=area; page=GetMenuStateVal2(3)*5;
            slot+=page; SetMenuStateVal(slot,3);
            slot=GetMenuStateVal(3);page=GetMenuStateVal2(3);
            SetpSelectedItem(&MartItem.records[slot-page*5]);
        }
    } else if(GetMenuStateDepth()==3) {
        if(area-6<4) {
            int npc,menu;
            KeyEnemyTownItem(-16);SetMenuStateVal(area-6,2);
            npc=gEntity.entities[Xion.record.npc].dialogue;
            menu=getSelectedNpcMenu(npc,GetMenuStateVal(1));
            LoadItemCount=LoadMartItem(menu,GetMenuStateVal(2),0,0,200);
            LoadItemIcon(MartItem.records,25,0);
        } else if(area-11<25) {
            int slot,page;
            area-=11;slot=GetMenuStateVal(3);page=GetMenuStateVal2(3);
            if((unsigned)(slot-page*5)==area)KeyEnemyTownItem(-5);
            else {
                slot=area; page=GetMenuStateVal2(3)*5;
            slot+=page; SetMenuStateVal(slot,3);
                slot=GetMenuStateVal(3);page=GetMenuStateVal2(3);
                SetpSelectedItem(&MartItem.records[slot-page*5]);
            }
        }
    }
}
/* Enemy-town clear popup, driven by PopupFrame.value (one step per call):
   0-5 the box pops open, 6-11 the result line slides in, 12-23 the counters
   fade in, 24-29 the clear mark fades in, 30-35 the rank badge settles,
   36-41 the three buttons fade in, then the popup waits for a choice. */
enum {
    POP_END = 6,
    SLIDE_END = 12,
    COUNT_FADE_END = 24,
    MARK_FADE_END = 30,
    RANK_END = 36,
    BUTTON_FADE_END = 42,
    LAST_FRAME = 100,
    BOX_ALPHA = 225,
    CURSOR_ARROW = 170,
    BUTTONS = 3
};
extern Image24 I_EnemyTown24[8];
extern unsigned char Ani6[6];
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void DrawUIBox24WidthAlpha(Image24 *, int, int, int, int, int);
extern int DrawDigit24(Image24 *, int, int, unsigned, int, int, int, int);
   /* returns the drawn width */
extern int DrawDigit24alpha(Image24 *, int, int, unsigned, int, int, int, int, int);
extern void WINESetCursor(int, int, int);
/* Enemy-town completion input. */






extern unsigned char   PopupStr[];
extern void ClosePopup(void), SetTempSavedItem(int, int, int), InitEnemyTown(void);
extern void SetMapMovewithFade(int map, int a, int b, int c, int fade);
extern void FreeEnemyTownImage(void);
extern void CallPopup(int kind, int first, int second);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern void SetTag(void *, int, int);
extern void getMapName(void *, int), QuestValCheck_EnemyTownClear(int);
extern int getItemKind(int kind,unsigned number,int count);
extern int GetTag(void *, int);
/* More leaves below . Guest declarations for ARM comparison. */



extern long long SPTimer;
extern void SoundPlay(int id, int mode);
extern void CallPopup(int kind, int first, int second);
extern void ClosePopup(void);
extern int WINE_ATAN_approximate(int dx, int dy);
extern void KeyEnemyTownClear(int key);
extern int arenatag;
extern void Free(void *block), FreeDungeonUI(void);
extern void WINEStopSound(void), MC_mdaStop(int clip);
extern Image24 I_Logo[6], I_EMO[7], I_Map24[8];
extern struct KindData {
    int a, b, c;
    unsigned char flag;
    char rest[71];
}
 gEntityKindData[20];
extern void FileClose(void);
extern void getMapName(void *, int);
extern void SetAIState(int, int);
extern int pEventScript[3];
extern void LoadIllust(int id, int index);
extern void LoadEmoticon(void);
extern void resetEvent(int);
extern void RunEvent(void);
extern void Alloc(int, void *);
extern void *SysEvent[3];
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif
