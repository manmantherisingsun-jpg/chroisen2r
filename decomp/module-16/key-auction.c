#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
/* The auction / teleport file's functions that own read-only data, in retail address
   order: KeyAuction (0x70628), GetTelePortGold (0x70bdc), GetEnemyTownTelePortGold (0x70fa0),
   KeyEnemyTownTeleport (0x70fc4), GetDungeonTelePortGold (0x7114c), KeyDungeonTelePort (0x71170),
   DrawAuction (0x72cb0) and NPCCanTake (0x77bec). Retail anchors their tables in one block at 0xa3fbc:
   KeyAuction's kindCounts {12, 14, 5, 2} at +0 and kindBase {1, 13, 27, 32} at +16 (DrawAuction's identical
   `kinds` initializer shares that constant: anchor + 16), then the fare and destination tables at +20,
   +48, +116, +388 and +444, and NPCCanTake's reach tables at +668 (anchor 0x280 + 28). The other functions
   between them have no anchored data and are not repeated here. */
#include "../include/primitive.h"
#include "../include/text.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/item-tables.h"
#include "../include/item-globals.h"
#include "../include/event-state.h"

/* Declared here with its .dynsym size until image.h carries it (the bound lets alias analysis
   separate the image-size loads from the stack stores, as retail schedules them). */
extern Image24 I_MainUI24[139];         /* 0x4c0204 [2224] */

enum {
    AUCTION_TABS = 3,          /* search, sell, my listings */
    SEARCH_ROWS = 5,
    SEARCH_RANGE_ROWS = 2,     /* the first two rows are the level range spinners */
    KIND_EQUIPMENT_SET = 3,    /* search category without a level range */
    CURSOR_SEARCH = 5,         /* GetMenuStateVal(3) on the search button */
    TAB_LABEL_SIZE = 30
};

/* Auction request/reply (same view as DrawMyAuction); the search filter bytes sit before the
   reply pager. */
struct NetworkData {
    unsigned char unk_0[92];
    int prices[10];
    int times[10];
    unsigned char unk_ac[53];
    unsigned char unk_e1;      /* search category, index into the category tables */
    unsigned char unk_e2;      /* kind within the category */
    unsigned char unk_e3;      /* lowest level */
    unsigned char unk_e4;      /* highest level */
    unsigned char unk_e5;
    unsigned char unk_e6;      /* grade filter row */
    unsigned char page;
    unsigned char pages;
};
extern struct NetworkData gNetData __attribute__((aligned(4)));

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetMenuStateDepth(void), GetMenuStateVal(int);
extern void DrawSmallBase(int, int, int);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void TextDrawBold(const char *, int, int, int, int, int);
extern void TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursor(int, int, int);
extern void WINESetCursorTarget(int, int, int);

extern void GetItemKindName(unsigned kind,char *out);
extern void DrawSellAuction(void), DrawMyAuction(void), DrawAutionSearchResult(void);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
extern int sprintf(char *, const char *, ...);
#endif

extern void SetMenuStateVal(int, int);
extern void NetRequest(int, int, int);
extern void CallPopup(int kind, int first, int second);
extern int LoadSellAuctionItem(int);
extern void LoadTargetItemIcon(Item *, int);
extern void SetpSelectedItem(Item *);
extern void KeySellAuction(int), KeyMyAuction(int), KeyAutionSearchResult(int);
extern void LoadFuctionDial(int);
#include "../include/world-tags.h"
#include "../include/menu-state.h"
#include "../include/frame-buffer.h"
extern int GetMenuStateVal2(int), GetDungeonTetleportTag(int), GetGold(void), GetTag(void *, int);
extern void SetMapMovewithFade(int map, int a, int b, int c, int fade);
extern void SetMenuStateVal2(int, int), UseGold(int), EndNpcMenu(void);
extern int GetTelePortGold(int), GetEnemyTownTelePortGold(int), GetDungeonTelePortGold(int);


/* Key codes. */
enum {
    KEY_BACK = -16,
    KEY_OK = -5,
    KEY_RIGHT = -4,
    KEY_LEFT = -3,
    KEY_DOWN = -2,
    KEY_UP = -1
};

enum {
    AUCTION_TAB_SEARCH,
    AUCTION_TAB_SELL,
    AUCTION_TAB_MINE
};

enum {
    FILTER_MIN_LEVEL,
    FILTER_MAX_LEVEL,
    FILTER_CATEGORY,
    FILTER_KIND,
    FILTER_GRADE,
    FILTER_SEARCH          /* the search button row */
};

#define MAX_LEVEL 200
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CATEGORY_COUNT 4
#define GRADE_COUNT 6
#define SELL_ICON_COUNT 15

/* KeyAuction 0x70628, 1044 bytes: auction house keys. Depth 2 picks the tab, depth 3 edits the search
   filter (tab 0) or forwards to the sell / own-listing pages, depth 4 the search results. */
void KeyAuction(int key)
{
    if (GetMenuStateDepth() == 2) {
        int selected;

        switch (key) {
        case KEY_OK:
            switch (GetMenuStateVal(2)) {
            case AUCTION_TAB_SEARCH: {
                unsigned char maxLevel;
                unsigned char minLevel;

                SetMenuStateVal(0, 3);
                maxLevel = 100;
                if (gEntity.entities[0].level < 95) maxLevel = gEntity.entities[0].level + 5;
                gNetData.unk_e4 = maxLevel;
                minLevel = MAX(maxLevel - 10, 1);
                gNetData.unk_e3 = minLevel;
                if (minLevel < 10) gNetData.unk_e4 = minLevel + 9;
                gNetData.unk_e1 = 0;
                gNetData.unk_e2 = 0;
                gNetData.unk_e6 = 0;
                nEventVal = 10;
                nEventVal_D = 0;
                nEventFlag = 1;
                return;
            }
            case AUCTION_TAB_SELL:
                LoadItemCount = LoadSellAuctionItem(0);
                if (LoadItemCount == 0) {
                    CallPopup(95, 15, 0);
                    return;
                }
                SetMenuStateVal(0, 3);
                LoadTargetItemIcon(Xion.record.items, LoadItemCount > SELL_ICON_COUNT ? SELL_ICON_COUNT : LoadItemCount);
                SetpSelectedItem(&Xion.record.items[TargetItemNumber[0]]);
                nEventVal = 11;
                nEventVal_D = 0;
                nEventFlag = 1;
                return;
            case AUCTION_TAB_MINE:
                gNetData.page = 0;
                NetRequest(10, 0, 0);
                nEventVal = 12;
                nEventVal_D = 0;
                nEventFlag = 1;
                return;
            }
            return;
        case KEY_BACK:
            SetMenuStateVal(-1, 1);
            return;
        case KEY_DOWN:
            selected = GetMenuStateVal(2) + 2;
            if (selected > 2) {
                selected -= 6;
                while (selected < 0) selected += 2;
            }
            break;
        case KEY_LEFT:
        case KEY_RIGHT:
            selected = GetMenuStateVal(2) ^ 1;
            if (selected > 2) selected ^= 1;
            SetMenuStateVal(selected, 2);
            return;
        case KEY_UP:
            selected = GetMenuStateVal(2) - 2;
            if (selected < 0) {
                selected += 6;
                while (selected > 2) selected -= 2;
            }
            break;
        default:
            return;
        }
        SetMenuStateVal(selected, 2);
    }
    else if (GetMenuStateDepth() == 3) {
        switch (GetMenuStateVal(2)) {
        case AUCTION_TAB_SEARCH: {
            int kindCounts[CATEGORY_COUNT] = {12, 14, 5, 2};
            unsigned char kindBase[CATEGORY_COUNT] = {1, 13, 27, 32};
            int row;

            switch (key) {
            case KEY_OK:
                if (GetMenuStateVal(3) == FILTER_SEARCH) {
                    gNetData.unk_e1 = kindBase[gNetData.unk_e1] + gNetData.unk_e2;
                    gNetData.unk_e6++;
                    if (gNetData.unk_e6 != GRADE_COUNT && (unsigned char)(gNetData.unk_e1 - 32) >= 2) {
                        gNetData.unk_e5 = gNetData.unk_e6;
                    }
                    else {
                        gNetData.unk_e5 = 1;
                        gNetData.unk_e6 = 7;
                    }
                    if ((unsigned char)(gNetData.unk_e1 - 32) < 2) {
                        gNetData.unk_e3 = 1;
                        gNetData.unk_e4 = MAX_LEVEL;
                    }
                    gNetData.page = 0;
                    SetMenuStateVal(-1, 2);
                    NetRequest(9, 0, 0);
                    return;
                }
                SetMenuStateVal(FILTER_SEARCH, 3);
                return;
            case KEY_BACK:
                SetMenuStateVal(-1, 2);
                return;
            case KEY_DOWN:
                row = GetMenuStateVal(3) + 1;
                if (row > FILTER_SEARCH) row = 0;
                SetMenuStateVal(row, 3);
                return;
            case KEY_UP:
                row = GetMenuStateVal(3) - 1;
                if (row < 0) row = FILTER_SEARCH;
                SetMenuStateVal(row, 3);
                return;
            case KEY_LEFT:
                switch (GetMenuStateVal(3)) {
                case FILTER_MIN_LEVEL:
                    if (--gNetData.unk_e3 == 0) gNetData.unk_e3 = MAX_LEVEL;
                    return;
                case FILTER_MAX_LEVEL:
                    if (--gNetData.unk_e4 == 0) gNetData.unk_e4 = MAX_LEVEL;
                    if (gNetData.unk_e3 > gNetData.unk_e4) gNetData.unk_e3 = gNetData.unk_e4;
                    return;
                case FILTER_CATEGORY:
                    if (gNetData.unk_e1 == 0) gNetData.unk_e1 = CATEGORY_COUNT - 1;
                    else gNetData.unk_e1--;
                    return;
                case FILTER_KIND:
                    if (gNetData.unk_e2 == 0) gNetData.unk_e2 = kindCounts[gNetData.unk_e1] - 1;
                    else gNetData.unk_e2--;
                    return;
                case FILTER_GRADE:
                    if (gNetData.unk_e6 == 0) gNetData.unk_e6 = GRADE_COUNT;
                    gNetData.unk_e6--;
                    return;
                }
                return;
            case KEY_RIGHT:
                switch (GetMenuStateVal(3)) {
                case FILTER_MIN_LEVEL:
                    if (++gNetData.unk_e3 > MAX_LEVEL) gNetData.unk_e3 = 1;
                    return;
                case FILTER_MAX_LEVEL:
                    if (++gNetData.unk_e4 > MAX_LEVEL) gNetData.unk_e4 = 1;
                    return;
                case FILTER_CATEGORY:
                    if (++gNetData.unk_e1 > CATEGORY_COUNT - 1) gNetData.unk_e1 = 0;
                    return;
                case FILTER_KIND:
                    gNetData.unk_e2++;
                    if (kindCounts[gNetData.unk_e1] <= gNetData.unk_e2) gNetData.unk_e2 = 0;
                    return;
                case FILTER_GRADE:
                    if (++gNetData.unk_e6 > GRADE_COUNT - 1) gNetData.unk_e6 = 0;
                    return;
                }
                return;
            }
            return;
        }
        case AUCTION_TAB_SELL:
            KeySellAuction(key);
            return;
        case AUCTION_TAB_MINE:
            KeyMyAuction(key);
            return;
        }
    }
    else if (GetMenuStateDepth() == 4) {
        KeyAutionSearchResult(key);
    }
}

/* GetTelePortGold 0x70bdc, 40 bytes: fare of a teleport destination. */
int GetTelePortGold(int index)
{
    int table[7] = {500, 7500, 15000, 22500, 30000, 30000, 0};

    return table[index];
}

/* GetEnemyTownTelePortGold 0x70fa0, 36 bytes: fare of an enemy-town teleport destination. */
int GetEnemyTownTelePortGold(int index)
{
    int table[17] = {4000, 5500, 8000, 10500, 11500, 12500, 14000, 14500, 15500, 17000, 18500, 20500,
                     22500, 29500, 33500, 35000, 36750};

    return table[index];
}

/* KeyEnemyTownTeleport 0x70fc4, 356 bytes */
void KeyEnemyTownTeleport(int key) {
 /* map, x, y, kind of each destination (17 each) */
 int table[68] = {
        4, 15, 232, 918, 9, 40, 64, 33, 54, 84, 100, 189, 109, 152, 139, 162, 239,
        48, 13, 39, 33, 20, 40, 20, 46, 50, 19, 37, 9, 12, 41, 45, 19, 35,
        7, 13, 18, 31, 11, 17, 6, 34, 29, 42, 12, 21, 40, 54, 30, 10, 7,
        3, 3, 1, 0, 1, 3, 3, 3, 3, 0, 3, 0, 1, 3, 1, 1, 2
 };
 int selected;
 switch(key) {
 case -5: {
  int unlocked=GetTag(EnemyTownTelePortTag,GetMenuStateVal(2));
  if(unlocked) {
  int gold=GetEnemyTownTelePortGold(GetMenuStateVal(2));
  if(gold>GetGold()) CallPopup(7,0,0);
  else {
   int map=table[GetMenuStateVal(2)];
   int kind=table[GetMenuStateVal(2)+51];
   int x=table[GetMenuStateVal(2)+17];
   int y=table[GetMenuStateVal(2)+34];
   SetMapMovewithFade(map,kind,x,y,5);
   UseGold(GetEnemyTownTelePortGold(GetMenuStateVal(2)));
   EndNpcMenu(); nAdViewVal_Common=1;
  }
  } else CallPopup(13,unlocked,unlocked);
  return;
 }
 case -16: SetMenuStateVal(-1,1); return;
 case -2:
  selected=GetMenuStateVal(2)+2;
  if(selected-GetMenuStateVal2(2)*2>5) SetMenuStateVal2(GetMenuStateVal2(2)+1,2);
  if(selected>16) { selected &= 1; SetMenuStateVal2(0,2); }
  goto vertical;
 case -1:
  selected=GetMenuStateVal(2)-2;
  if(selected<0) {
   selected+=100;
   while(selected>16)selected-=2;
   SetMenuStateVal2(6,2);
  }
  if(GetMenuStateVal2(2)*2>selected) SetMenuStateVal2(GetMenuStateVal2(2)-1,2);
 vertical:
  SetMenuStateVal(selected,2); return;
 case -4: case -3: {
  int horizontal=GetMenuStateVal(2)^1;
  if(horizontal>16)horizontal=16;
  SetMenuStateVal(horizontal,2); return;
 }
 default: return;
 }
}

/* GetDungeonTelePortGold 0x7114c, 36 bytes: fare of a dungeon teleport destination. */
int GetDungeonTelePortGold(int index)
{
    int table[14] = {5500, 7000, 12500, 16500, 22000, 26000, 27500, 31500, 32500, 36500, 38000, 39500, 41500, 0};

    return table[index];
}

/* KeyDungeonTelePort 0x71170, 344 bytes */
void KeyDungeonTelePort(int key) {
 /* map, x, y, kind of each destination (14 each) */
 int table[56] = {
        20, 80, 88, 86, 87, 91, 90, 92, 93, 89, 94, 95, 85, 399,
        18, 23, 21, 21, 17, 18, 13, 11, 16, 15, 11, 12, 20, 10,
        14, 9, 10, 13, 13, 16, 10, 17, 13, 10, 7, 13, 13, 10,
        0, 1, 1, 1, 0, 1, 0, 2, 0, 0, 3, 3, 1, 1
 };
 int selected;
 switch(key) {
 case -5: {
  int unlocked=GetDungeonTetleportTag(GetMenuStateVal(2));
  if(unlocked) {
  int gold=GetDungeonTelePortGold(GetMenuStateVal(2));
  if(gold>GetGold()) CallPopup(7,0,0);
  else {
   int map=table[GetMenuStateVal(2)];
   int kind=table[GetMenuStateVal(2)+42];
   int x=table[GetMenuStateVal(2)+14];
   int y=table[GetMenuStateVal(2)+28];
   SetMapMovewithFade(map,kind,x,y,5);
   UseGold(GetDungeonTelePortGold(GetMenuStateVal(2)));
   EndNpcMenu(); nAdViewVal_Common=1;
  }
  } else CallPopup(13,unlocked,unlocked);
  return;
 }
 case -16: SetMenuStateVal(-1,1); return;
 case -2:
  selected=GetMenuStateVal(2)+2;
  if(selected-GetMenuStateVal2(2)*2>5) SetMenuStateVal2(GetMenuStateVal2(2)+1,2);
  if(selected>13) { selected &= 1; SetMenuStateVal2(0,2); }
  goto vertical;
 case -1:
  selected=GetMenuStateVal(2)-2;
  if(selected<0) {
   selected+=100;
   while(selected>13)selected-=2;
   SetMenuStateVal2(4,2);
  }
  if(GetMenuStateVal2(2)*2>selected) SetMenuStateVal2(GetMenuStateVal2(2)-1,2);
 vertical:
  SetMenuStateVal(selected,2); return;
 case -4: case -3: {
  int horizontal=GetMenuStateVal(2)^1;
  if(horizontal>13)horizontal=13;
  SetMenuStateVal(horizontal,2); return;
 }
 default: return;
 }
}

/* DrawAuction 0x72cb0, 3408 bytes: auction house. Depth 2 is the tab menu, depth 3 the search filter
   (tab 0) or the sell / own-listing pages, depth 4 the search results. */
void DrawAuction(void)
{
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY() - m_scale * 90;
    int i;

    if (GetMenuStateDepth() == 2) {
        char labels[AUCTION_TABS][TAB_LABEL_SIZE];

        strcpy(labels[0], ppStr.text + 605000);
        strcpy(labels[1], ppStr1.text + 605000);
        strcpy(labels[2], ppStr2.text + 605000);
        DrawSmallBase(0, 150, 0);
        DrawUIBox24WidthAlpha2(&I_MainUI24[137], x + m_scale * 19, y + m_scale * 19, m_scale * 202, 25, 255, 0);
        TextDrawBold(ppStr.text + 606000, GetHScreenSizeX() + RelPos.values[0], y + RelPos.values[1] + m_scale * 29, 0, m_scale, 1);
        for (i = 0; i < AUCTION_TABS; i++) {
            SetTouchArea(x + m_scale * 31 + (i & 1) * 105 * m_scale, y + m_scale * 70 + (i >> 1) * 50 * m_scale,
                         m_scale * 75, I_Default24[9].height, m_scale * 5, i);
            if (GetMenuStateVal(2) == i) {
                DrawUIBox24Width(&I_MainUI24[123], x + m_scale * 24 + (i & 1) * 105 * m_scale, y + m_scale * 68 + (i >> 1) * 50 * m_scale, m_scale * 89);
                TextDrawSentence(labels[i], x + m_scale * 68 + (i & 1) * 105 * m_scale + RelPos.values[0],
                                 y + m_scale * 88 + (i >> 1) * 50 * m_scale + RelPos.values[1], 150, 22, 15, 10, 2, 255, 255, m_scale, 1);
                WINESetCursorTarget(x + m_scale * 68 + (i & 1) * 105 * m_scale, y + m_scale * 95 + (i >> 1) * 50 * m_scale, 170);
            } else {
                DrawUIBox24Width(&I_Default24[9], x + m_scale * 26 + (i & 1) * 105 * m_scale, y + m_scale * 70 + (i >> 1) * 50 * m_scale, m_scale * 85);
                TextDrawSentence(labels[i], x + m_scale * 68 + (i & 1) * 105 * m_scale + RelPos.values[0],
                                 y + m_scale * 88 + (i >> 1) * 50 * m_scale + RelPos.values[1], 150, 22, 1, 10, 2, 255, 255, m_scale, 1);
            }
        }
    } else if (GetMenuStateDepth() == 3) {
        if (GetMenuStateVal(2) == 0) {
            unsigned char kinds[4] = { 1, 13, 27, 32 };
            char categories[4][1000];
            char names[SEARCH_ROWS][1000];
            char grades[6][1000];
            int boxHeight;
            int x;
            int y;

            strcpy(names[0], ppStr.text + 607000);
            strcpy(names[1], ppStr1.text + 607000);
            strcpy(names[2], ppStr2.text + 607000);
            strcpy(names[3], ppStr3.text + 607000);
            strcpy(names[4], ppStr3.text + 606000);
            strcpy(categories[0], ppStr.text + 608000);
            strcpy(categories[1], ppStr1.text + 608000);
            strcpy(categories[2], ppStr2.text + 608000);
            strcpy(categories[3], ppStr3.text + 608000);
            strcpy(grades[0], ppStr.text + 609000);
            strcpy(grades[1], ppStr1.text + 609000);
            strcpy(grades[2], ppStr2.text + 609000);
            strcpy(grades[3], ppStr3.text + 609000);
            strcpy(grades[4], ppStr1.text + 610000);
            strcpy(grades[5], ppStr2.text + 610000);

            boxHeight = m_scale * 230;
            x = GetHScreenSizeX() - m_scale * 120;
            y = GetHScreenSizeY() - boxHeight / 2;
            DrawUIBox24alpha(&I_Default24[10], GetHScreenSizeX() - m_scale * 120, GetHScreenSizeY() - boxHeight / 2, m_scale * 240, boxHeight, 255, 2);
            DrawUIBox24WidthAlpha2(&I_MainUI24[137], x + m_scale * 5, y + m_scale * 4, m_scale * 231, 25, 255, 0);
            TextDrawBold(ppStr.text + 610000, GetHScreenSizeX() + RelPos.values[0], y + RelPos.values[1] + m_scale * 14, 0, m_scale, 1);
            for (i = 0; i < SEARCH_ROWS; i++) {
                TextDrawBold(names[i], x + RelPos.values[0] + m_scale * 40, y + RelPos.values[1] + m_scale * 55 + i * 30 * m_scale, 0xce59, m_scale, 1);
                if (GetMenuStateVal(3) == i)
                    WINESetCursor(x + m_scale * 157, y + m_scale * 67 + i * 30 * m_scale, 170);
                if (i < SEARCH_RANGE_ROWS) {
                    DrawUIBox24alpha(&I_Default24[10], x + m_scale * 118, y + m_scale * 50 + i * 30 * m_scale, m_scale * 78, m_scale * 26, 200, 2);
                    WINE_DrawImage24(&I_MainUI24[40], x + m_scale * 81, y + m_scale * 54 + i * 30 * m_scale,
                                     I_MainUI24[40].width, I_MainUI24[40].height, 0, 0, 0, 32, getOffScreen());
                    WINE_DrawImage24(&I_MainUI24[40], x + m_scale * 215, y + m_scale * 54 + i * 30 * m_scale,
                                     I_MainUI24[40].width, I_MainUI24[40].height, 0, 0, 4, 32, getOffScreen());
                    WINE_DrawImage24(&I_MainUI24[79], x + m_scale * 81 + m_scale * 20, y + m_scale * 54 + i * 30 * m_scale - 1,
                                     I_MainUI24[79].width, I_MainUI24[79].height, 0, 0, 4, 32, getOffScreen());
                    WINE_DrawImage24(&I_MainUI24[79], x + m_scale * 215 - m_scale * 20, y + m_scale * 54 + i * 30 * m_scale - 1,
                                     I_MainUI24[79].width, I_MainUI24[79].height, 0, 0, 0, 32, getOffScreen());
                    SetTouchArea(x + m_scale * 82 + m_scale * 22, y + m_scale * 54 + i * 30 * m_scale,
                                 I_MainUI24[79].width, I_MainUI24[79].height, m_scale * 3, i * 2);
                    SetTouchArea(x + m_scale * 216 - m_scale * 22, y + m_scale * 54 + i * 30 * m_scale,
                                 I_MainUI24[79].width, I_MainUI24[79].height, m_scale * 3, i * 2 + 1);
                } else {
                    DrawUIBox24alpha(&I_Default24[10], x + m_scale * 97, y + m_scale * 50 + i * 30 * m_scale, m_scale * 120, m_scale * 26, 200, 2);
                    WINE_DrawImage24(&I_MainUI24[79], x + m_scale * 81, y + m_scale * 54 + i * 30 * m_scale,
                                     I_MainUI24[79].width, I_MainUI24[79].height, 0, 0, 4, 32, getOffScreen());
                    WINE_DrawImage24(&I_MainUI24[79], x + m_scale * 215, y + m_scale * 54 + i * 30 * m_scale,
                                     I_MainUI24[79].width, I_MainUI24[79].height, 0, 0, 0, 32, getOffScreen());
                    SetTouchArea(x + m_scale * 82, y + m_scale * 54 + i * 30 * m_scale,
                                 I_MainUI24[79].width, I_MainUI24[79].height, m_scale * 3, i * 2);
                    SetTouchArea(x + m_scale * 216, y + m_scale * 54 + i * 30 * m_scale,
                                 I_MainUI24[79].width, I_MainUI24[79].height, m_scale * 3, i * 2 + 1);
                }
            }

            if (gNetData.unk_e4 < gNetData.unk_e3)
                gNetData.unk_e4 = gNetData.unk_e3;
            strcpy(TEMPchar.text, categories[gNetData.unk_e1]);
            TextDrawBold(TEMPchar.text, x + RelPos.values[0] + m_scale * 157, y + RelPos.values[1] + m_scale * 56 + m_scale * 60, 0xce59, m_scale, 1);
            GetItemKindName(kinds[gNetData.unk_e1] + gNetData.unk_e2, TEMPchar.text);
            TextDrawBold(TEMPchar.text, x + RelPos.values[0] + m_scale * 157, y + RelPos.values[1] + m_scale * 56 + m_scale * 90, 0xce59, m_scale, 1);
            if (gNetData.unk_e1 == KIND_EQUIPMENT_SET) {
                sprintf(TEMPchar.text, "%d", 1);
                TextDrawBold(TEMPchar.text, x + RelPos.values[0] + m_scale * 157, y + RelPos.values[1] + m_scale * 56, 0xce59, m_scale, 1);
                sprintf(TEMPchar.text, "%d", 200);
                TextDrawBold(TEMPchar.text, x + RelPos.values[0] + m_scale * 157, y + RelPos.values[1] + m_scale * 56 + m_scale * 30, 0xce59, m_scale, 1);
                strcpy(TEMPchar.text, grades[5]);
            } else {
                sprintf(TEMPchar.text, "%d", gNetData.unk_e3);
                TextDrawBold(TEMPchar.text, x + RelPos.values[0] + m_scale * 157, y + RelPos.values[1] + m_scale * 56, 0xce59, m_scale, 1);
                sprintf(TEMPchar.text, "%d", gNetData.unk_e4);
                TextDrawBold(TEMPchar.text, x + RelPos.values[0] + m_scale * 157, y + RelPos.values[1] + m_scale * 56 + m_scale * 30, 0xce59, m_scale, 1);
                strcpy(TEMPchar.text, grades[gNetData.unk_e6]);
            }
            TextDrawBold(TEMPchar.text, x + RelPos.values[0] + m_scale * 157, y + RelPos.values[1] + m_scale * 56 + m_scale * 120, 0xce59, m_scale, 1);
            if (GetMenuStateVal(3) == CURSOR_SEARCH)
                WINESetCursor(x + m_scale * 120, y + m_scale * 215, 170);
            DrawUIBox24Width(&I_Default24[33], x + m_scale * 80, y + m_scale * 203, m_scale * 82);
            WINE_DrawImage24(&I_MainUI24[80], x + m_scale * 98, y + m_scale * 209, I_MainUI24[80].width, I_MainUI24[80].height, 0, 0, 0, 32, getOffScreen());
            SetTouchArea(x + m_scale * 88, y + m_scale * 209, I_MainUI24[80].width + m_scale * 20, I_MainUI24[80].height, m_scale * 10, 10);
            SetTouchArea(x + m_scale * 80, y + m_scale * 54, I_MainUI24[79].width, I_MainUI24[79].height, m_scale * 3, 11);
            SetTouchArea(x + m_scale * 218, y + m_scale * 54, I_MainUI24[79].width, I_MainUI24[79].height, m_scale * 3, 12);
            SetTouchArea(x + m_scale * 80, y + m_scale * 54 + m_scale * 30, I_MainUI24[79].width, I_MainUI24[79].height, m_scale * 3, 13);
            SetTouchArea(x + m_scale * 218, y + m_scale * 54 + m_scale * 30, I_MainUI24[79].width, I_MainUI24[79].height, m_scale * 3, 14);
        } else if (GetMenuStateVal(2) == 1) {
            DrawSellAuction();
        } else if (GetMenuStateVal(2) == 2) {
            DrawMyAuction();
        }
    } else if (GetMenuStateDepth() == 4) {
        DrawAutionSearchResult();
    }
}

/* NPCCanTake 0x77bec, 200 bytes: is entity `index` within talking reach of the player (entity 0)?
   A kind-74 entity opens the next function dial instead. The reach is 35 on each side except the
   side the player faces from; retail's switch became four lookup tables (anchor 0x280 + 28). */
int NPCCanTake(int index)
{
    int right;
    int down;
    int left;
    int up;

    switch (gEntity.entities[0].facing) {
    case 0:
        right = 35;
        down = 35;
        left = 35;
        up = 0;
        break;
    case 1:
        right = 0;
        down = 35;
        left = 35;
        up = 35;
        break;
    case 2:
        right = 35;
        down = 0;
        left = 35;
        up = 35;
        break;
    case 3:
        right = 35;
        down = 35;
        left = 0;
        up = 35;
        break;
    default:
        right = 35;
        down = 35;
        left = 35;
        up = 35;
        break;
    }
    if (gEntity.entities[0].xy[0] > gEntity.entities[index].xy[0] - left && gEntity.entities[0].xy[0] < gEntity.entities[index].xy[0] + right &&
        gEntity.entities[0].xy[1] > gEntity.entities[index].xy[1] - up && gEntity.entities[0].xy[1] < gEntity.entities[index].xy[1] + down) {
        if (gEntity.entities[index].kind == 74) {
            if (Xion.record.townIndex > 5) Xion.record.townIndex = 0;
            LoadFuctionDial(Xion.record.townIndex + 15);
            return 0;
        }
        return 1;
    }
    return 0;
}
