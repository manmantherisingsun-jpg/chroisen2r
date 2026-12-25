#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

/* Its .rodata is retail's 48 B block at 0xa2a8c. DrawEnemyTownUI is the natural inline form. */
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
extern int WINE_RAND(int);
extern int IsMovable(unsigned char *map, int x, int y);
/* Retail keeps "data/enmtown.dat" in the merged string pool (0x9f079); the named array in its own section stored it twice. */
#include "../include/enemy-town.h"
#ifndef C2R_PORT
_Static_assert(sizeof(int) == 4 && sizeof(long) == 4 && sizeof(void *) == 4, "ARM32 matching widths");
#endif
extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
extern int LoadEvent(int event);
extern void SetEnemyTownGenPoint(int, int);
/* Packed-image loaders..0x4f96c. */
extern void PackedImageLoad(void *, const char *, int);
extern void CallPopupDelay(int, int, int, int), LoadEnemyTownImage(void);
/* Image free loops below . An index walk lets -Os hoist the end pointer. */
struct ImageSlot {
    int words[4];
};
extern Image24 I_TouchUI[51], I_EnemyTown24[8], I_Dungeon24[10], I_Dungeon[3], I_Strenthen[5], I_Strenthen24[5];
extern void ImageFree(Image24 *slot);
/* A typed killed count preserves its load before the target spill. */





extern int WINE_RAND(int), RegenEnemy(int), GetMenuStateVal(int);
extern void SetEnemyTownGenPoint(int,int), getGenableRaandomPos(struct Map *,int,int,int,int,int);
extern Image24 I_Default[];
extern unsigned char Blend[];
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
extern int IsMovable(unsigned char *map, int x, int y);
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
extern int getSelectedNpcMenu(int, int), LoadMartItem(int, int, int, int, int);
extern void SetSound(unsigned char value);
extern void SetMenuStateVal(int, int), SetMenuStateVal2(int, int);
extern void LoadItemIcon(void *, int, int), SetpSelectedItem(Item *), BuyEnemyTownItem(void);
extern int GetMenuStateDepth(void),GetMenuStateVal(int),GetMenuStateVal2(int);
extern void SetMenuStateVal(int,int),KeyEnemyTownItem(int),SetpSelectedItem(Item *),LoadItemIcon(void *,int,int);
extern int getSelectedNpcMenu(int,int),LoadMartItem(int,int,int,int,int);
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

/* DrawEnemyTownUI 0x2e1d8, 828 bytes: the in-town timer and kill-progress
   bar.  It precedes DrawEnemyTownClear in the original unit; its level table
   is the first object of the unit's .rodata, which DrawEnemyTownClear's
   initialisers follow. */
int DrawEnemyTownUI(void)
{
    int levels[4] = {1, 5, 11, 15};
    int x = MyOption.record.touchPositions[5][0] - m_scale * 6;
    int height;
    int alpha;
    int pulse;
    int shift;

    if (gEnemyTown.total == 0) {
        gEnemyTown.total = 120;
    }
    height = m_scale * 18;
    if ((unsigned)gEnemyTown.elapsed < 5) {
        height = levels[gEnemyTown.elapsed - 1];
    } else if ((unsigned)gEnemyTown.elapsed < 15) {
        alpha = gEnemyTown.elapsed * 25 - 100;
        DrawUIBox24WidthAlpha(&I_Default24[74], x + m_scale * 10, m_scale * 5, m_scale * 120, alpha, 0);
        WINE_DrawImage24alpha(&I_Default24[76], x, m_scale, I_Default24[76].width, I_Default24[76].height, 0, 0, 0, 32, alpha, getOffScreen());
        DrawDigit24alpha(&I_Default24[77], x + m_scale * 110, 0, 0, m_scale * 12, 12, 0, alpha, 2);
        WINE_DrawImage24alpha(&I_Default24[77], x + m_scale * 110, 1, I_Default24[77].width / 12, I_Default24[77].height, m_scale * 132, 0, 0, 32, alpha, getOffScreen());
    } else {
        if ((unsigned)gEnemyTown.elapsed < 65) {
            pulse = 0;
            shift = ((unsigned)gEnemyTown.elapsed - 65) * 2;
        } else if ((unsigned)gEnemyTown.elapsed < 71) {
            shift = 0;
            pulse = Ani6[((unsigned)gEnemyTown.elapsed - 65) % 6];
        } else {
            pulse = 0;
            shift = 0;
        }
        DrawUIBox24Width(&I_Default24[74], x + m_scale * 10, m_scale * 5, m_scale * 120);
        if (pulse == 0) {
            DrawUIBox24Width(&I_Default24[75], x + m_scale * 18 + gEnemyTown.killed * 104 * m_scale / gEnemyTown.total - shift * 104 * m_scale / 100, m_scale * 8,
                             m_scale * 104 - gEnemyTown.killed * 104 * m_scale / gEnemyTown.total + shift * 104 * m_scale / 100);
        } else {
            DrawUIBox24WidthAlpha(&I_Default24[75], x + m_scale * 18 + gEnemyTown.killed * 104 * m_scale / gEnemyTown.total - shift * 104 * m_scale / 100, m_scale * 8,
                                  m_scale * 104 - gEnemyTown.killed * 104 * m_scale / gEnemyTown.total + shift * 104 * m_scale / 100, 255, pulse);
        }
        WINE_DrawImage24Fastest(&I_Default24[76], x, m_scale, getOffScreen());
        DrawDigit24(&I_Default24[77], x + m_scale * 110, 0, 100 - gEnemyTown.killed * 100 / gEnemyTown.total + shift, m_scale * 8, 12, 0, 2);
        WINE_DrawImage24(&I_Default24[77], x + m_scale * 110, 1, I_Default24[77].width / 12, I_Default24[77].height, m_scale * 132, 0, 0, 32, getOffScreen());
    }
    return height;
}

/* DrawEnemyTownClear 0x2e514, 7980 bytes */
void DrawEnemyTownClear(void)
{
    int x = GetHScreenSizeX() - m_scale * 103;
    int y = GetHScreenSizeY() - m_scale * 107;
    unsigned char scale[6] = {10, 60, 90, 110, 103, 100};
    int sizes[6] = {400, 350, 120, 90, 110, 90};
    int colors[BUTTONS] = {0, 13, 8};
    int offset;
    int alpha;
    int size;
    int i;

    if (PopupFrame.value < POP_END) {
        x = GetHScreenSizeX() - m_scale * 103 * scale[PopupFrame.value] / 100;
        y = GetHScreenSizeY() - m_scale * 107 * scale[PopupFrame.value] / 100;
        DrawUIBox24(&I_Default24[10], x, y, m_scale * 206 * scale[PopupFrame.value] / 100, m_scale * 214 * scale[PopupFrame.value] / 100, 0);
    } else if (PopupFrame.value < SLIDE_END) {
        offset = -m_scale * 206 + m_scale * 206 * scale[PopupFrame.value - POP_END] / 100;
        DrawUIBox24alpha(&I_Default24[10], x, y, m_scale * 206, m_scale * 214, BOX_ALPHA, 0);
        DrawUIBox24Width(&I_Default24[72], x + m_scale * 7 + offset, y + m_scale * 5, m_scale * 192);
        WINE_DrawImage24Fastest(&I_EnemyTown24[3], x + m_scale * 13 + offset, y + m_scale * 15, getOffScreen());
        DrawDigit24(&I_Default24[63], x + m_scale * 110 + offset, y + m_scale * 16, temptime / 3600, m_scale * 10, 13, 3, 0);
        DrawDigit24(&I_Default24[63], x + m_scale * 147 + offset, y + m_scale * 16, temptime % 3600 / 60, m_scale * 10, 13, 2, 0);
        DrawDigit24(&I_Default24[63], x + m_scale * 175 + offset, y + m_scale * 16, temptime % 60, m_scale * 10, 13, 2, 0);
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 141 + offset, y + m_scale * 12 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 141 + offset, y + m_scale * 18 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 168 + offset, y + m_scale * 12 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 168 + offset, y + m_scale * 18 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
    } else if (PopupFrame.value < COUNT_FADE_END) {
        alpha = ((unsigned)PopupFrame.value - SLIDE_END) * 255 / 12;
        DrawUIBox24alpha(&I_Default24[10], x, y, m_scale * 206, m_scale * 214, BOX_ALPHA, 0);
        DrawUIBox24Width(&I_Default24[72], x + m_scale * 7, y + m_scale * 5, m_scale * 192);
        WINE_DrawImage24Fastest(&I_EnemyTown24[3], x + m_scale * 13, y + m_scale * 15, getOffScreen());
        DrawDigit24(&I_Default24[63], x + m_scale * 110, y + m_scale * 16, temptime / 3600, m_scale * 10, 13, 3, 0);
        DrawDigit24(&I_Default24[63], x + m_scale * 147, y + m_scale * 16, temptime % 3600 / 60, m_scale * 10, 13, 2, 0);
        DrawDigit24(&I_Default24[63], x + m_scale * 175, y + m_scale * 16, temptime % 60, m_scale * 10, 13, 2, 0);
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 141, y + m_scale * 12 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 141, y + m_scale * 18 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 168, y + m_scale * 12 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 168, y + m_scale * 18 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        if (alpha != 0) {
            DrawUIBox24WidthAlpha(&I_Default24[71], x + m_scale * 9, y + m_scale * 60, m_scale * 105, alpha, 0);
            WINE_DrawImage24alpha(&I_EnemyTown24[2], x + m_scale * 16, y + m_scale * 75, I_EnemyTown24[2].width - m_scale * 25, I_EnemyTown24[2].height / 2, 0, I_EnemyTown24[2].height / 2, 0, 32, alpha, getOffScreen());
            WINE_DrawImage24alpha(&I_EnemyTown24[2], x + m_scale * 16, y + m_scale * 95, I_EnemyTown24[2].width, I_EnemyTown24[2].height / 2, 0, I_EnemyTown24[2].height / 2, 0, 32, alpha, getOffScreen());
            WINE_DrawImage24alpha(&I_EnemyTown24[2], x + m_scale * 16, y + m_scale * 115, I_EnemyTown24[2].width, I_EnemyTown24[2].height / 2, 0, 0, 0, 32, alpha, getOffScreen());
            DrawDigit24alpha(&I_Default24[28], x + m_scale * 63, y + m_scale * 76, gEnemyTown.attackCount, m_scale * 5, 10, 0, alpha, 0);
            DrawDigit24alpha(&I_Default24[28], x + m_scale * 63, y + m_scale * 96, gEnemyTown.hits, m_scale * 5, 10, 0, alpha, 0);
            DrawDigit24alpha(&I_Default24[28], x + m_scale * 63, y + m_scale * 116, gEnemyTown.damageTotal, m_scale * 5, 10, 0, alpha, 0);
        }
    } else if (PopupFrame.value < MARK_FADE_END) {
        DrawUIBox24alpha(&I_Default24[10], x, y, m_scale * 206, m_scale * 214, BOX_ALPHA, 0);
        DrawUIBox24Width(&I_Default24[72], x + m_scale * 7, y + m_scale * 5, m_scale * 192);
        WINE_DrawImage24Fastest(&I_EnemyTown24[3], x + m_scale * 13, y + m_scale * 15, getOffScreen());
        DrawDigit24(&I_Default24[63], x + m_scale * 110, y + m_scale * 16, temptime / 3600, m_scale * 10, 13, 3, 0);
        DrawDigit24(&I_Default24[63], x + m_scale * 147, y + m_scale * 16, temptime % 3600 / 60, m_scale * 10, 13, 2, 0);
        DrawDigit24(&I_Default24[63], x + m_scale * 175, y + m_scale * 16, temptime % 60, m_scale * 10, 13, 2, 0);
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 141, y + m_scale * 12 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 141, y + m_scale * 18 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 168, y + m_scale * 12 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 168, y + m_scale * 18 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        DrawUIBox24WidthAlpha(&I_Default24[71], x + m_scale * 9, y + m_scale * 60, m_scale * 105, 255, 0);
        WINE_DrawImage24alpha(&I_EnemyTown24[2], x + m_scale * 16, y + m_scale * 75, I_EnemyTown24[2].width - m_scale * 25, I_EnemyTown24[2].height / 2, 0, I_EnemyTown24[2].height / 2, 0, 32, 255, getOffScreen());
        WINE_DrawImage24alpha(&I_EnemyTown24[2], x + m_scale * 16, y + m_scale * 95, I_EnemyTown24[2].width, I_EnemyTown24[2].height / 2, 0, I_EnemyTown24[2].height / 2, 0, 32, 255, getOffScreen());
        WINE_DrawImage24alpha(&I_EnemyTown24[2], x + m_scale * 16, y + m_scale * 115, I_EnemyTown24[2].width, I_EnemyTown24[2].height / 2, 0, 0, 0, 32, 255, getOffScreen());
        DrawDigit24alpha(&I_Default24[28], x + m_scale * 63, y + m_scale * 76, gEnemyTown.attackCount, m_scale * 5, 10, 0, 255, 0);
        DrawDigit24alpha(&I_Default24[28], x + m_scale * 63, y + m_scale * 96, gEnemyTown.hits, m_scale * 5, 10, 0, 255, 0);
        DrawDigit24alpha(&I_Default24[28], x + m_scale * 63, y + m_scale * 116, gEnemyTown.damageTotal, m_scale * 5, 10, 0, 255, 0);
        alpha = ((unsigned)PopupFrame.value - COUNT_FADE_END) * 255 / 6;
        WINE_DrawImage24alpha(&I_EnemyTown24[0], x + m_scale * 137, y + m_scale * 59, I_EnemyTown24[0].width, I_EnemyTown24[0].height, 0, 0, 0, 32, alpha, getOffScreen());
    } else if (PopupFrame.value < RANK_END) {
        DrawUIBox24alpha(&I_Default24[10], x, y, m_scale * 206, m_scale * 214, BOX_ALPHA, 0);
        DrawUIBox24Width(&I_Default24[72], x + m_scale * 7, y + m_scale * 5, m_scale * 192);
        WINE_DrawImage24Fastest(&I_EnemyTown24[3], x + m_scale * 13, y + m_scale * 15, getOffScreen());
        DrawDigit24(&I_Default24[63], x + m_scale * 110, y + m_scale * 16, temptime / 3600, m_scale * 10, 13, 3, 0);
        DrawDigit24(&I_Default24[63], x + m_scale * 147, y + m_scale * 16, temptime % 3600 / 60, m_scale * 10, 13, 2, 0);
        DrawDigit24(&I_Default24[63], x + m_scale * 175, y + m_scale * 16, temptime % 60, m_scale * 10, 13, 2, 0);
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 141, y + m_scale * 12 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 141, y + m_scale * 18 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 168, y + m_scale * 12 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 168, y + m_scale * 18 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        DrawUIBox24WidthAlpha(&I_Default24[71], x + m_scale * 9, y + m_scale * 60, m_scale * 105, 255, 0);
        WINE_DrawImage24alpha(&I_EnemyTown24[2], x + m_scale * 16, y + m_scale * 75, I_EnemyTown24[2].width - m_scale * 25, I_EnemyTown24[2].height / 2, 0, I_EnemyTown24[2].height / 2, 0, 32, 255, getOffScreen());
        WINE_DrawImage24alpha(&I_EnemyTown24[2], x + m_scale * 16, y + m_scale * 95, I_EnemyTown24[2].width, I_EnemyTown24[2].height / 2, 0, I_EnemyTown24[2].height / 2, 0, 32, 255, getOffScreen());
        WINE_DrawImage24alpha(&I_EnemyTown24[2], x + m_scale * 16, y + m_scale * 115, I_EnemyTown24[2].width, I_EnemyTown24[2].height / 2, 0, 0, 0, 32, 255, getOffScreen());
        DrawDigit24alpha(&I_Default24[28], x + m_scale * 63, y + m_scale * 76, gEnemyTown.attackCount, m_scale * 5, 10, 0, 255, 0);
        DrawDigit24alpha(&I_Default24[28], x + m_scale * 63, y + m_scale * 96, gEnemyTown.hits, m_scale * 5, 10, 0, 255, 0);
        DrawDigit24alpha(&I_Default24[28], x + m_scale * 63, y + m_scale * 116, gEnemyTown.damageTotal, m_scale * 5, 10, 0, 255, 0);
        WINE_DrawImage24alpha(&I_EnemyTown24[0], x + m_scale * 137, y + m_scale * 59, I_EnemyTown24[0].width, I_EnemyTown24[0].height, 0, 0, 0, 32, 255, getOffScreen());
        size = sizes[PopupFrame.value - MARK_FADE_END];
        if (etownclass < 4) {
            WINE_DrawImage24Fastest_interp(&I_EnemyTown24[etownclass + 4], x + m_scale * 145, y + m_scale * 84, I_EnemyTown24[etownclass + 4].width * size / 100, I_EnemyTown24[etownclass + 4].height * size / 100, getOffScreen());
        } else {
            for (i = 0; i < etownclass - 2; i++) {
                WINE_DrawImage24Fastest_interp(&I_EnemyTown24[7], x + m_scale * 145 - m_scale * 6 * (etownclass - 3) * size / 50 + i * 12 * m_scale * size / 50, y + m_scale * 84, I_EnemyTown24[7].width * size / 100, I_EnemyTown24[7].height * size / 100, getOffScreen());
            }
        }
    } else if (PopupFrame.value < BUTTON_FADE_END) {
        DrawUIBox24alpha(&I_Default24[10], x, y, m_scale * 206, m_scale * 214, BOX_ALPHA, 0);
        DrawUIBox24Width(&I_Default24[72], x + m_scale * 7, y + m_scale * 5, m_scale * 192);
        WINE_DrawImage24Fastest(&I_EnemyTown24[3], x + m_scale * 13, y + m_scale * 15, getOffScreen());
        DrawDigit24(&I_Default24[63], x + m_scale * 110, y + m_scale * 16, temptime / 3600, m_scale * 10, 13, 3, 0);
        DrawDigit24(&I_Default24[63], x + m_scale * 147, y + m_scale * 16, temptime % 3600 / 60, m_scale * 10, 13, 2, 0);
        DrawDigit24(&I_Default24[63], x + m_scale * 175, y + m_scale * 16, temptime % 60, m_scale * 10, 13, 2, 0);
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 141, y + m_scale * 12 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 141, y + m_scale * 18 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 168, y + m_scale * 12 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 168, y + m_scale * 18 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        DrawUIBox24WidthAlpha(&I_Default24[71], x + m_scale * 9, y + m_scale * 60, m_scale * 105, 255, 0);
        WINE_DrawImage24alpha(&I_EnemyTown24[2], x + m_scale * 16, y + m_scale * 75, I_EnemyTown24[2].width - m_scale * 25, I_EnemyTown24[2].height / 2, 0, I_EnemyTown24[2].height / 2, 0, 32, 255, getOffScreen());
        WINE_DrawImage24alpha(&I_EnemyTown24[2], x + m_scale * 16, y + m_scale * 95, I_EnemyTown24[2].width, I_EnemyTown24[2].height / 2, 0, I_EnemyTown24[2].height / 2, 0, 32, 255, getOffScreen());
        WINE_DrawImage24alpha(&I_EnemyTown24[2], x + m_scale * 16, y + m_scale * 115, I_EnemyTown24[2].width, I_EnemyTown24[2].height / 2, 0, 0, 0, 32, 255, getOffScreen());
        DrawDigit24alpha(&I_Default24[28], x + m_scale * 63, y + m_scale * 76, gEnemyTown.attackCount, m_scale * 5, 10, 0, 255, 0);
        DrawDigit24alpha(&I_Default24[28], x + m_scale * 63, y + m_scale * 96, gEnemyTown.hits, m_scale * 5, 10, 0, 255, 0);
        DrawDigit24alpha(&I_Default24[28], x + m_scale * 63, y + m_scale * 116, gEnemyTown.damageTotal, m_scale * 5, 10, 0, 255, 0);
        WINE_DrawImage24alpha(&I_EnemyTown24[0], x + m_scale * 137, y + m_scale * 59, I_EnemyTown24[0].width, I_EnemyTown24[0].height, 0, 0, 0, 32, 255, getOffScreen());
        if (etownclass < 4) {
            WINE_DrawImage24Fastest(&I_EnemyTown24[etownclass + 4], x + m_scale * 145, y + m_scale * 84, getOffScreen());
        } else {
            for (i = 0; i < etownclass - 2; i++) {
                WINE_DrawImage24Fastest(&I_EnemyTown24[7], x + m_scale * 145 + m_scale * 6 * (3 - etownclass) + i * 12 * m_scale, y + m_scale * 84, getOffScreen());
            }
        }
        alpha = ((unsigned)PopupFrame.value - RANK_END) * 255 / 6;
        if (PopupState.values[1] == 0) {
            for (i = 0; i < BUTTONS; i++) {
                WINE_DrawImage24coloralpha(&I_EnemyTown24[1], x + m_scale * 25 + i * 60 * m_scale, y + m_scale * 153, I_EnemyTown24[1].width, I_EnemyTown24[1].height, 0, 0, 0, colors[i], 32, alpha, getOffScreen());
            }
        }
        WINESetCursor(0, 0, 0);
    } else {
        if (PopupFrame.value > LAST_FRAME) {
            PopupFrame.value = LAST_FRAME;
        }
        DrawUIBox24alpha(&I_Default24[10], x, y, m_scale * 206, m_scale * 214, BOX_ALPHA, 0);
        DrawUIBox24Width(&I_Default24[72], x + m_scale * 7, y + m_scale * 5, m_scale * 192);
        WINE_DrawImage24Fastest(&I_EnemyTown24[3], x + m_scale * 13, y + m_scale * 15, getOffScreen());
        DrawDigit24(&I_Default24[63], x + m_scale * 110, y + m_scale * 16, temptime / 3600, m_scale * 10, 13, 3, 0);
        DrawDigit24(&I_Default24[63], x + m_scale * 147, y + m_scale * 16, temptime % 3600 / 60, m_scale * 10, 13, 2, 0);
        DrawDigit24(&I_Default24[63], x + m_scale * 175, y + m_scale * 16, temptime % 60, m_scale * 10, 13, 2, 0);
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 141, y + m_scale * 12 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 141, y + m_scale * 18 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 168, y + m_scale * 12 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        WINE_DrawImage24(&I_Default24[63], x + m_scale * 168, y + m_scale * 18 + 4, m_scale * 7, m_scale * 10 - 4, m_scale * 119, 6, 0, 32, getOffScreen());
        DrawUIBox24WidthAlpha(&I_Default24[71], x + m_scale * 9, y + m_scale * 60, m_scale * 105, 255, 0);
        WINE_DrawImage24alpha(&I_EnemyTown24[2], x + m_scale * 16, y + m_scale * 75, I_EnemyTown24[2].width - m_scale * 25, I_EnemyTown24[2].height / 2, 0, I_EnemyTown24[2].height / 2, 0, 32, 255, getOffScreen());
        WINE_DrawImage24alpha(&I_EnemyTown24[2], x + m_scale * 16, y + m_scale * 95, I_EnemyTown24[2].width, I_EnemyTown24[2].height / 2, 0, I_EnemyTown24[2].height / 2, 0, 32, 255, getOffScreen());
        WINE_DrawImage24alpha(&I_EnemyTown24[2], x + m_scale * 16, y + m_scale * 115, I_EnemyTown24[2].width, I_EnemyTown24[2].height / 2, 0, 0, 0, 32, 255, getOffScreen());
        DrawDigit24alpha(&I_Default24[28], x + m_scale * 63, y + m_scale * 76, gEnemyTown.attackCount, m_scale * 5, 10, 0, 255, 0);
        DrawDigit24alpha(&I_Default24[28], x + m_scale * 63, y + m_scale * 96, gEnemyTown.hits, m_scale * 5, 10, 0, 255, 0);
        DrawDigit24alpha(&I_Default24[28], x + m_scale * 63, y + m_scale * 116, gEnemyTown.damageTotal, m_scale * 5, 10, 0, 255, 0);
        WINE_DrawImage24alpha(&I_EnemyTown24[0], x + m_scale * 137, y + m_scale * 59, I_EnemyTown24[0].width, I_EnemyTown24[0].height, 0, 0, 0, 32, 255, getOffScreen());
        if (etownclass < 4) {
            WINE_DrawImage24Fastest(&I_EnemyTown24[etownclass + 4], x + m_scale * 145, y + m_scale * 84, getOffScreen());
        } else {
            for (i = 0; i < etownclass - 2; i++) {
                WINE_DrawImage24Fastest(&I_EnemyTown24[7], x + m_scale * 145 + m_scale * 6 * (3 - etownclass) + i * 12 * m_scale, y + m_scale * 84, getOffScreen());
            }
        }
        if (PopupState.values[1] == 0) {
            for (i = 0; i < BUTTONS; i++) {
                WINE_DrawImage24coloralpha(&I_EnemyTown24[1], x + m_scale * 25 + i * 60 * m_scale, y + m_scale * 153, I_EnemyTown24[1].width, I_EnemyTown24[1].height, 0, 0, 0, colors[i], 32, 255, getOffScreen());
                SetTouchArea(x + m_scale * 25 + i * 60 * m_scale, y + m_scale * 153, I_EnemyTown24[1].width, I_EnemyTown24[1].height, m_scale * 3, i);
            }
            WINESetCursor(x + m_scale * 44 + PopupState.values[0] * 60 * m_scale, y + m_scale * 153 + m_scale * 19, CURSOR_ARROW);
            TextDraw_F(ppStr.rows[323], x + RelPos.values[0] + m_scale * 105, y + RelPos.values[1] + m_scale * 195, 1, 9, m_scale, 1);
        } else {
            if (PopupFrame.value < 10) {
                for (i = 0; i < BUTTONS; i++) {
                    WINE_DrawImage24coloralpha(&I_EnemyTown24[1], x + m_scale * 25 + i * 60 * m_scale, y + m_scale * 153, I_EnemyTown24[1].width / 4, I_EnemyTown24[1].height, (2 - i) * I_EnemyTown24[1].width / 4, 0, 0, 2, 32, 255, getOffScreen());
                }
                WINE_FillRect(x + m_scale * 7, y + m_scale * 142, m_scale * 192, m_scale * 65, 0xffff, (unsigned char)(PopupFrame.value * 25), getOffScreen());
            } else {
                sprintf(TEMPchar.text, "%s%d %s", ppStr.rows[324], markcount, ppStr1.rows[324]);
                TextDraw_F(TEMPchar.text, x + RelPos.values[0] + m_scale * 103, y + RelPos.values[1] + m_scale * 160, 1, 9, m_scale, 1);
                WINE_DrawImage24Fastest(&I_Default24[33], x + m_scale * 83, y + m_scale * 184, getOffScreen());
                WINE_DrawImage24(&I_Default24[36], x + m_scale * 95, y + m_scale * 190, I_Default24[36].width / 2, I_Default24[36].height, I_Default24[36].width / 2, 0, 0, 32, getOffScreen());
                WINESetCursor(x + m_scale * 103, y + m_scale * 196, CURSOR_ARROW);
                SetTouchArea(x + m_scale * 82, y + m_scale * 184, I_Default24[33].width, I_Default24[33].height, m_scale * 10, 0);
            }
            if (PopupFrame.value >= 10 && PopupFrame.value < 20) {
                WINE_FillRect(x + m_scale * 25, y + m_scale * 150, m_scale * 192, m_scale * 65, 0xffff, (unsigned char)((20 - PopupFrame.value) * 25), getOffScreen());
            }
        }
    }
    PopupFrame.value++;
}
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
