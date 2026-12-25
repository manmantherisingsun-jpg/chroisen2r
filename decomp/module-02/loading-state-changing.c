#ifdef C2R_PORT
#include <string.h>
#endif

/* The goto layout reproduces retail's pre-allocation block order (hard-register copy propagation and reload's round-robin depend on it).
   Open question: the two chro-shop accepts return `depth == 0`, true on
   those paths and folded only by VRP; a literal `return 1` there costs 304 bytes (980-byte body). */
#include "../include/item-banks.h"
#include "../include/item-tables.h"
#include "../include/event.h"
#include "../include/selected-items.h"
#include "../include/menu-state.h"
#include "../include/saved-menu-state.h"
#include "../include/menu.h"
#include "../include/primitive.h"
#include "../include/text.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/world-globals.h"
#include "../include/item-globals.h"
#include "../include/image.h"

extern int m_scale;
extern Image24 I_Alice;

extern void CallPopup(int kind, int first, int second);
extern void FreeChroShop(void), FreeEntity(int), FreeEntityData(void), FreeImageChroShop(void);
extern void FreeMainUI(void), FreeOptionImage(void), FreeTitle(void), ImageFree(Image24 *), InitNewGame(void);
extern void LoadChroShop(unsigned), LoadEntity(int, int, unsigned, unsigned), LoadEntitysImage(void), LoadImageChroShop(void);
extern void LoadMagicCoreItem(void), LoadMainUI(void), LoadSelectedItemIcon(SelectedItemBank *, int);
extern void LoadStrenthenCoreItem(void), LoadTargetItemIcon(Item *, int), LoadimgData(Image24 *, char *);
extern void SetCompareXion(int), SetpSelectedItem(Item *), SoundPlay(int, int);
extern void SetMenuStateVal(int, int);
extern void setDescript(int, int, int, int, int, int, int, int, int, unsigned short *, int *);
extern void setXionFirst(int);
extern int GetHScreenSizeX(void), GetHScreenSizeY(void), GetMenuStateVal(int), GetScreenSizeX(void);
extern int GetScreenSizeY(void), LoadMagicGiveItem(int), LoadStrenthenItem(int);
#ifndef C2R_PORT
extern char *strcpy(char *, const char *);
#endif

/* LoadingStateChanging: per-transition resource work when the menu at `depth` changes from `from` to `to`
   (called by SetMenuStateVal before it stores `to`). Returns -1 to refuse the change, 1 to make `depth`
   the current depth and clear the deeper menu levels, 0 to keep them (a nested SetMenuStateVal set them). */
int LoadingStateChanging(int depth, int from, int to) {
    if (depth == 0) {
        if (from == 3) {
            if (to == 7) {
                FreeTitle();
                FreeOptionImage();
                FreeEntity(0);
                FreeEntity(1);
                FreeEntity(2);
                FreeEntity(3);
                LoadEntity(0, 0, 0, gEntity.entities[GetMenuStateVal(1)].weaponKind);
                gEntityCount = 1;
                FreeEntityData();
                LoadEntitysImage();
                setXionFirst(gEntity.entities[GetMenuStateVal(1)].weaponKind);
                Xion.record.event = Xion.record.mainQuest;
                return 1;
            }
            goto shopEnter;
        } else if (from == 2) {
            if (to == 9) {
                strcpy(TEMPchar.text, "image/illust13.dat");
                LoadimgData(&I_Alice, TEMPchar.text);
                return 1;
            }
            goto shopEnter;
        } else if (from == 9) {
            if (to == 2) {
                ImageFree(&I_Alice);
                return 1;
            }
            goto soundExit;
        } else
            goto checkNewGame;
        /* Retail keeps this block order before register allocation: the from == 16 test and the new-game
           body come before the sound exit, and the from == 6 test sits after the tail (checkNewGame). */
checkSound:
        if (from == 16)
            goto soundExit;
        goto otherFrom;
newGame:
        InitNewGame();
        if (GetScreenSizeX() > GetScreenSizeY())
            setDescript(5, 0, GetHScreenSizeX() - m_scale * 110, GetHScreenSizeY() + m_scale * 15,
                        m_scale * 215, 100 * m_scale, m_scale * 15, 1, 9, 0, &MenuState.records[1].selection);
        else
            setDescript(5, 0, GetHScreenSizeX() - m_scale * 110, GetHScreenSizeY() + m_scale * 15,
                        m_scale * 215, 140 * m_scale, m_scale * 15, 1, 9, 0, &MenuState.records[1].selection);
        return 1;
soundExit:
        if (to != 6)
            goto shopEnter;
        Xion.record.unk_8806[0] = 0;
        SoundPlay(0, 1);
        return 1;
from6:
        if (to == 3)
            goto newGame;
        goto shopEnter;
shopEnter:
        if (to == 20) {
            LoadChroShop(0);
            LoadImageChroShop();
            PrevStateTag = from;
            if (from == 2) LoadMainUI();
            return depth == 0;
        }
        if (to == 22) {
            LoadItemCount = LoadStrenthenItem(0);
            if (LoadItemCount == 0) {
                CallPopup(15, 0, 0);
                goto refuseTransition;
            }
            PrevStateTag = from;
            PrevStateVal.values[0] = GetMenuStateVal(1);
            PrevStateVal.values[1] = GetMenuStateVal(2);
            PrevStateVal.values[2] = GetMenuStateVal(3);
            LoadTargetItemIcon(Xion.record.items, LoadItemCount > 5 ? 5 : LoadItemCount);
            SetpSelectedItem(&Xion.record.items[TargetItemNumber[0]]);
            LoadStrenthenCoreItem();
            pSelectedItem.items[1] = &SelectItem.records[0];
            pSelectedItem.items[2] = &SelectItem.records[1];
            pSelectedItem.items[3] = &SelectItem.records[2];
            pSelectedItem.items[4] = &SelectItem.records[3];
            pSelectedItem.items[5] = &SelectItem.records[4];
            LoadSelectedItemIcon(&pSelectedItem, 6);
            SetMenuStateVal(0, 1);
            if (GetMenuStateVal(0) != 7) return 0;
            DESet.record.strenthenOpen = 1;
            goto refuseTransition;
        }
        if (to == 21) {
            LoadItemCount = LoadMagicGiveItem(0);
            if (LoadItemCount == 0) {
                CallPopup(19, 0, 0);
                goto refuseTransition;
            }
            PrevStateTag = from;
            PrevStateVal.values[0] = GetMenuStateVal(1);
            PrevStateVal.values[1] = GetMenuStateVal(2);
            PrevStateVal.values[2] = GetMenuStateVal(3);
            LoadTargetItemIcon(Xion.record.items, LoadItemCount > 5 ? 5 : LoadItemCount);
            SetpSelectedItem(&Xion.record.items[TargetItemNumber[0]]);
            LoadMagicCoreItem();
            pSelectedItem.items[1] = &SelectItem.records[0];
            pSelectedItem.items[2] = &SelectItem.records[1];
            pSelectedItem.items[3] = &SelectItem.records[2];
            pSelectedItem.items[4] = &SelectItem.records[3];
            LoadSelectedItemIcon(&pSelectedItem, 5);
            SetMenuStateVal(0, 1);
            if (GetMenuStateVal(0) != 7) return 0;
            DESet.record.magicGiveOpen = 1;
            goto refuseTransition;
        }
    }
    if (GetMenuStateVal(0) == 9 && depth == 1 && (to == 0 || to == 2)) SetCompareXion(0);
    return 1;

checkNewGame:
    if (from == 6)
        goto from6;
    goto checkSound;
otherFrom:
    if (from == 20)
        goto chroShop;
    goto shopEnter;
leaveIllustration:
    MenuState.records[0].selection = 0;
    SetMenuStateVal(5, 1);
    SetMenuStateVal(1, 2);
    return 0;
chroShop:
    FreeChroShop();
    FreeImageChroShop();
    MenuState.records[0].value = PrevStateTag;
    if (PrevStateTag != 2) {
        if (PrevStateTag == 9) goto leaveIllustration;
    } else {
        FreeMainUI();
    }
    return depth == 0;
refuseTransition:
    return -1;
}
