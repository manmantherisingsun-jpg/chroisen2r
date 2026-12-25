#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/image.h"
#include "../include/item.h"
#include "../include/item-banks.h"
#include "../include/item-globals.h"
#include "../include/item-tables.h"
#include "../include/graphics-globals.h"
#include "../include/menu.h"
#include "../include/menu-state.h"
#include "../include/player.h"
#include "../include/selected-items.h"
#include "../include/frame-buffer.h"

enum {
    COLOR_KEY = 0xf81f,        /* magenta: transparent pixels of the I_Strenthen strips */
    BLEND_MODE = 32,
    REEL_STEP = 39,            /* height of one reel symbol, in unscaled pixels */
    NO_ITEM = 255,
    EQUIPMENT_SLOTS = 10,
    STONE_ITEM_KIND = 33
};

/* Retail types: 4-byte objects in .dynsym (the shared headers still model them as byte arrays). */
extern int rouletteForce, rouletteVel, roulettedist;
extern int strenthentag;
extern Image24 I_Strenthen[5];
extern Image24 I_Strenthen24[5];

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern int GetScreenSizeX(void), GetScreenSizeY(void);







extern void DrawItemIcon(Image24 *, int, int, int);
extern int GetStrenthenGold(Item *);
extern void UseGold(int);
extern int GetMenuStateVal(int), GetMenuStateVal2(int);
extern void SetMenuStateVal(int, int);
extern void TrashItemKind(unsigned kind, unsigned index, int count);
extern int GetStrenthenStonCount(Item *);
extern int IsStrenthenSuccess(Item *, int, int);
extern int WINE_RAND(int);
extern void SetStrenthen(Item *, int);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern void UnsetEquip(Item *);
extern void TrashItem(Item *, int);
extern int LoadStrenthenItem(int);
extern void QuestValCheck_ETC(int);
extern int SaveData(int slot);
extern void LoadTargetItemIcon(Item *, int);
extern void SetpSelectedItem(Item *);
extern void LoadSelectedItemIcon(Item **, int);

/* DrawStrenthening 0x6db88, 3648 bytes */
void DrawStrenthening(void)
{
    int x = GetHScreenSizeX();
    int y = GetHScreenSizeY();
    int alpha;
    int pos;
    int cut;
    int count;
    int i;

#ifdef C2R_PORT
    extern int port_game_instant(void);
    int skipAnimation = MenuState.records[5].frame <= 50 && port_game_instant();
    if (skipAnimation) MenuState.records[5].frame = 50;
#endif
    if (MenuState.records[5].frame < 5) {
        roulettedist = 0;
        rouletteVel = 1000;
        rouletteForce = 500;
        WINE_FillRect(0, 0, GetScreenSizeX(), GetScreenSizeY(), 0, MenuState.records[5].frame * 25, getOffScreen());
        MenuState.records[5].frame++;
    } else if (MenuState.records[5].frame < 10) {
        alpha = (MenuState.records[5].frame - 4) * 51;
        WINE_FillRect(0, 0, GetScreenSizeX(), GetScreenSizeY(), 0, 128, getOffScreen());
        WINE_DrawImage24alpha(&I_Strenthen24[3], x - m_scale * 68, y - m_scale * 79, I_Strenthen24[3].width, I_Strenthen24[3].height, 0, 0, 0, BLEND_MODE, alpha, getOffScreen());
        WINE_DrawImage24alpha(&I_Strenthen24[4], x + m_scale * 19, y - m_scale * 78, I_Strenthen24[4].width, I_Strenthen24[4].height, 0, 0, 0, BLEND_MODE, alpha, getOffScreen());
        WINE_DrawImage(&I_Strenthen[1], x - m_scale * 40, y - m_scale * 13, I_Strenthen[1].width, I_Strenthen[1].height, 0, 0, 0, alpha, BLEND_MODE, COLOR_KEY, getOffScreen());
        /* retail draws the second reel with the third reel's height */
        WINE_DrawImage(&I_Strenthen[2], x - m_scale * 40, y, I_Strenthen[2].width, I_Strenthen[3].height, 0, 0, 0, alpha, BLEND_MODE, COLOR_KEY, getOffScreen());
        WINE_DrawImage(&I_Strenthen[3], x - m_scale * 40, y + m_scale * 13, I_Strenthen[3].width, I_Strenthen[3].height, 0, 0, 0, alpha, BLEND_MODE, COLOR_KEY, getOffScreen());
        WINE_DrawImage24alpha(&I_Strenthen24[0], x - I_Strenthen24[0].width / 2, y - m_scale * 40, I_Strenthen24[0].width, I_Strenthen24[0].height, 0, 0, 0, BLEND_MODE, alpha, getOffScreen());
        WINE_DrawImage(&I_Strenthen[0], x - m_scale * 28, y + m_scale * 21, I_Strenthen[0].width, I_Strenthen[0].height, 0, 0, 0, alpha, BLEND_MODE, COLOR_KEY, getOffScreen());
        WINE_DrawImage24alpha(&I_Strenthen24[1], x - m_scale * 66, y - m_scale * 21, I_Strenthen24[1].width, I_Strenthen24[1].height, 0, 0, 0, BLEND_MODE, alpha, getOffScreen());
        WINE_DrawImage24alpha(&I_Strenthen24[1], x + m_scale * 28, y - m_scale * 21, I_Strenthen24[1].width, I_Strenthen24[1].height, 0, 0, 4, BLEND_MODE, alpha, getOffScreen());
        WINE_DrawImage24alpha(&I_Strenthen24[2], x - m_scale * 54, y, I_Strenthen24[2].width, I_Strenthen24[2].height, 0, 0, 4, BLEND_MODE, alpha, getOffScreen());
        WINE_DrawImage24alpha(&I_Strenthen24[2], x + m_scale * 35, y, I_Strenthen24[2].width, I_Strenthen24[2].height, 0, 0, 4, BLEND_MODE, alpha, getOffScreen());
        MenuState.records[5].frame++;
    } else if (MenuState.records[5].frame < 15) {
        WINE_FillRect(0, 0, GetScreenSizeX(), GetScreenSizeY(), 0, 128, getOffScreen());
        WINE_DrawImage24Fastest(&I_Strenthen24[3], x - m_scale * 68, y - m_scale * 79, getOffScreen());
        WINE_DrawImage24Fastest(&I_Strenthen24[4], x + m_scale * 19, y - m_scale * 78, getOffScreen());
        WINE_DrawImageFaster(&I_Strenthen[1], x - m_scale * 40, y - m_scale * 13, I_Strenthen[1].width, I_Strenthen[1].height, 0, 0, 0, COLOR_KEY, getOffScreen());
        WINE_DrawImageFaster(&I_Strenthen[2], x - m_scale * 40, y, I_Strenthen[2].width, I_Strenthen[3].height, 0, 0, 0, COLOR_KEY, getOffScreen());
        WINE_DrawImageFaster(&I_Strenthen[3], x - m_scale * 40, y + m_scale * 13, I_Strenthen[3].width, I_Strenthen[3].height, 0, 0, 0, COLOR_KEY, getOffScreen());
        WINE_DrawImage24Fastest(&I_Strenthen24[0], x - I_Strenthen24[0].width / 2, y - m_scale * 40, getOffScreen());
        WINE_DrawImageFastest(&I_Strenthen[0], x - m_scale * 28, y + m_scale * 21, 0, getOffScreen());
        WINE_DrawImage24Fastest(&I_Strenthen24[1], x - m_scale * 66, y - m_scale * 21, getOffScreen());
        WINE_DrawImage24(&I_Strenthen24[1], x + m_scale * 28, y - m_scale * 21, I_Strenthen24[1].width, I_Strenthen24[1].height, 0, 0, 4, BLEND_MODE, getOffScreen());
        WINE_DrawImage24Fastest(&I_Strenthen24[2], x - m_scale * 54, y, getOffScreen());
        WINE_DrawImage24(&I_Strenthen24[2], x + m_scale * 35, y, I_Strenthen24[2].width, I_Strenthen24[2].height, 0, 0, 4, BLEND_MODE, getOffScreen());
        DrawItemIcon(&I_SelectedIcon[0], x - m_scale * 10, y - m_scale * 30, 0);
        MenuState.records[5].frame++;
    } else if (MenuState.records[5].frame < 200) {
        if (MenuState.records[5].frame == 50) {
            UseGold(GetStrenthenGold(pSelectedItem.items[0]));
            if (GetMenuStateVal(3) == 0)
                TrashItemKind(STONE_ITEM_KIND, SelectItem.records[4].number, 1);
            TrashItemKind(SelectItem.records[GetMenuStateVal(2)].kind, SelectItem.records[GetMenuStateVal(2)].number, GetStrenthenStonCount(pSelectedItem.items[0]));
            strenthentag = IsStrenthenSuccess(pSelectedItem.items[0], GetMenuStateVal(2), GetMenuStateVal(3));
            switch (strenthentag) {
            case 0:
            case 3:
                rouletteForce = -202 - WINE_RAND(2);
                break;
            case 2:
                rouletteForce = -227 - WINE_RAND(2);
                break;
            case 1:
                rouletteForce = -209 - WINE_RAND(1);
                break;
            }
            if (strenthentag == 2) {
                SetStrenthen(pSelectedItem.items[0], 2);
                CheckTitleName(6, -1, 1);
            } else if (strenthentag == 1) {
                SetStrenthen(pSelectedItem.items[0], 1);
                CheckTitleName(6, -1, 1);
            } else if (strenthentag == 3) {
                if (GetMenuStateVal(3) == 1) {
                    for (i = 0; i < EQUIPMENT_SLOTS; i++) {
                        if (Xion.record.equipment[i] != NO_ITEM && pSelectedItem.items[0] == &Xion.record.items[Xion.record.equipment[i]]) {
                            UnsetEquip(pSelectedItem.items[0]);
                            break;
                        }
                    }
                    TrashItem(pSelectedItem.items[0], 1);
                    LoadItemCount = LoadStrenthenItem(0);
                }
            } else {
                if (GetMenuStateVal(3) == 1)
                    SetStrenthen(pSelectedItem.items[0], -1);
                CheckTitleName(7, -1, 1);
            }
            QuestValCheck_ETC(1);
            SaveData(SelectedSaveSlot);
#ifdef C2R_PORT
            if (skipAnimation) goto refreshTargets;
#endif
        }

        if (rouletteForce > 0)
            rouletteVel = rouletteVel + rouletteForce;
        else if (rouletteForce + rouletteVel > 0)
            rouletteVel = rouletteForce + rouletteVel;
        roulettedist = roulettedist + rouletteVel;

        WINE_FillRect(0, 0, GetScreenSizeX(), GetScreenSizeY(), 0, 128, getOffScreen());
        WINE_DrawImage24Fastest(&I_Strenthen24[3], x - m_scale * 68, y - m_scale * 79, getOffScreen());
        WINE_DrawImage24Fastest(&I_Strenthen24[4], x + m_scale * 19, y - m_scale * 78, getOffScreen());

        /* each reel strip scrolls through the window y - 28 .. y - 15 and wraps */
        pos = y - m_scale * 13 + m_scale * roulettedist / -1000;
        while (pos < y - m_scale * 28)
            pos += m_scale * REEL_STEP;
        if (pos < y - m_scale * 15) {
            cut = y - m_scale * 15 - pos;
            WINE_DrawImageFaster(&I_Strenthen[1], x - m_scale * 40, y - m_scale * 13, I_Strenthen[1].width, I_Strenthen[1].height - cut, 0, cut, 0, COLOR_KEY, getOffScreen());
            WINE_DrawImageFaster(&I_Strenthen[1], x - m_scale * 40, pos + m_scale * REEL_STEP, I_Strenthen[1].width, cut, 0, 0, 0, COLOR_KEY, getOffScreen());
        } else {
            WINE_DrawImageFaster(&I_Strenthen[1], x - m_scale * 40, pos, I_Strenthen[1].width, I_Strenthen[1].height, 0, 0, 0, COLOR_KEY, getOffScreen());
        }

        pos = y + m_scale * roulettedist / -1000;
        while (pos < y - m_scale * 28)
            pos += m_scale * REEL_STEP;
        if (pos < y - m_scale * 15) {
            cut = y - m_scale * 15 - pos;
            WINE_DrawImageFaster(&I_Strenthen[2], x - m_scale * 40, y - m_scale * 13, I_Strenthen[2].width, I_Strenthen[2].height - cut, 0, cut, 0, COLOR_KEY, getOffScreen());
            WINE_DrawImageFaster(&I_Strenthen[2], x - m_scale * 40, pos + m_scale * REEL_STEP, I_Strenthen[2].width, cut, 0, 0, 0, COLOR_KEY, getOffScreen());
        } else {
            WINE_DrawImageFaster(&I_Strenthen[2], x - m_scale * 40, pos, I_Strenthen[2].width, I_Strenthen[3].height, 0, 0, 0, COLOR_KEY, getOffScreen());
        }

        pos = y + m_scale * 13 + m_scale * roulettedist / -1000;
        while (pos < y - m_scale * 28)
            pos += m_scale * REEL_STEP;
        if (pos < y - m_scale * 15) {
            cut = y - m_scale * 15 - pos;
            WINE_DrawImageFaster(&I_Strenthen[3], x - m_scale * 40, y - m_scale * 13, I_Strenthen[3].width, I_Strenthen[3].height - cut, 0, cut, 0, COLOR_KEY, getOffScreen());
            WINE_DrawImageFaster(&I_Strenthen[3], x - m_scale * 40, pos + m_scale * REEL_STEP, I_Strenthen[3].width, cut, 0, 0, 0, COLOR_KEY, getOffScreen());
        } else {
            WINE_DrawImageFaster(&I_Strenthen[3], x - m_scale * 40, pos, I_Strenthen[3].width, I_Strenthen[3].height, 0, 0, 0, COLOR_KEY, getOffScreen());
        }

        WINE_DrawImage24Fastest(&I_Strenthen24[0], x - I_Strenthen24[0].width / 2, y - m_scale * 40, getOffScreen());
        WINE_DrawImageFastest(&I_Strenthen[0], x - m_scale * 28, y + m_scale * 21, 0, getOffScreen());
        WINE_DrawImage24Fastest(&I_Strenthen24[1], x - m_scale * 66, y - m_scale * 21, getOffScreen());
        WINE_DrawImage24(&I_Strenthen24[1], x + m_scale * 28, y - m_scale * 21, I_Strenthen24[1].width, I_Strenthen24[1].height, 0, 0, 4, BLEND_MODE, getOffScreen());
        WINE_DrawImage24Fastest(&I_Strenthen24[2], x - m_scale * 54, y, getOffScreen());
        WINE_DrawImage24(&I_Strenthen24[2], x + m_scale * 35, y, I_Strenthen24[2].width, I_Strenthen24[2].height, 0, 0, 4, BLEND_MODE, getOffScreen());
        DrawItemIcon(&I_SelectedIcon[0], x - m_scale * 10, y - m_scale * 30, 0);

        MenuState.records[5].frame++;
        if (MenuState.records[5].frame > 100 && MenuState.records[5].frame < 120) {
            MenuState.records[5].frame = 101;
            if (rouletteVel > -200 && rouletteVel < 200) {
                rouletteForce = 0;
                rouletteVel = 0;
                MenuState.records[5].frame = 120;
            }
        } else if (MenuState.records[5].frame > 140) {
#ifdef C2R_PORT
refreshTargets:
#endif
            count = LoadStrenthenItem(GetMenuStateVal2(1));
            LoadItemCount = count;
            if (count > 5)
                count = 5;
            LoadTargetItemIcon(Xion.record.items, count);
            if (TargetItemNumber[0] == NO_ITEM) {
                SetpSelectedItem(0);
                SetMenuStateVal(strenthentag, 6);
            } else {
                SetpSelectedItem(&Xion.record.items[TargetItemNumber[GetMenuStateVal(1) - GetMenuStateVal2(1)]]);
                LoadSelectedItemIcon(pSelectedItem.items, 6);
                SetMenuStateVal(strenthentag, 6);
            }
        }
    }
}
