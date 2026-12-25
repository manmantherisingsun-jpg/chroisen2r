/* the death menu hook that streamlined_death_menu uses (host code, not recovered).

   When the "death_menu_rows" filter (start mask 15, extra = Recovery Book count, kind 33 slot 191) clears
   bit 1, the Recovery Book row is hidden: the view draws rows 0, 2, 3 with the row pitch closed up and a
   161-pixel box, selection 1 becomes 2, up/down cycle {0,2,3}, and touch area 1 is refused. Otherwise the
   original runs.

   Here DrawXionDead, KeyXionDead and TouchXionDead are link-time wraps (tools/src/port-build.ts DEFINITION_WRAPS
   renames the selected definitions to C2R_orig_<name>); the matched source is not edited. The wrappers are
   weak, as are the C2R_orig_ references, so a build without the wrap list keeps the matched definitions and
   never calls into this file. With the mod off (or no mod enabled) each wrapper calls the original unchanged. */
#include "port-mods.h"
#include <stdint.h>
#include <string.h>
#define C2R_PORT 1
#include "../../decomp/include/port-integer.h"
#include "../../decomp/include/menu-state.h"
#include "../../decomp/include/event-state.h"
#include "../../decomp/include/geometry.h"
#include "../../decomp/include/text.h"
#include "../../decomp/include/entity.h"
#include "../../decomp/include/player.h"
#include "../../decomp/include/graphics-globals.h"
#include "../../decomp/include/default-images.h"

#define WEAK __attribute__((weak))

extern WEAK void C2R_orig_DrawXionDead(void);
extern WEAK void C2R_orig_KeyXionDead(int key);
extern WEAK void C2R_orig_TouchXionDead(int x, int y);

extern int CallEffectSet(int kind, int x, int y, int mode, int extra);
extern void CallPopup(int kind, int first, int second);
extern void CheckTitleName(unsigned kind, unsigned variant, int amount);
extern void ClosePopup(void);
extern void DrawUIBox24Width(Image24 *image, int x, int y, int width);
extern void DrawUIBox24WidthAlpha2(Image24 *image, int x, int y, int width, int sourceX, int alpha, int brightness);
extern void DrawUIBox24alpha(Image24 *image, int x, int y, int width, int height, unsigned alpha, int tab);
extern int GetHScreenSizeX(void);
extern int GetHScreenSizeY(void);
extern int GetItemCount(unsigned kind, unsigned number);
extern int GetTouchArea(int x, int y);
extern int GetUnityAds2Point(void);
extern int SetAIState(int index, int state);
extern void SetAniDigit(int number, int x, int y, int kind, int flag);
extern void SetMenuStateVal(int, int);
extern void SetTouchArea(short x, short y, short width, short height, int margin, int index);
extern void TextDraw_F(const char *text, int x, int y, int color, int color2, int extra, int tail);
extern void TrashItemKind(unsigned kind, unsigned index, int count);
extern void WINESetCursorTarget(int x, int y, int alpha);
extern short TouchArea[][4];

/* 1 when a mod hides the Recovery Book row. A refused (negative) count keeps the row. */
static int hide_book(void) {
    int count, extra[1];
    if (!port_mods_active()) return 0;
    count = GetItemCount(33, 191);
    if (count < 0) return 0;
    extra[0] = count;
    return (port_mods_filter_int("death_menu_rows", 15, 1, extra) & 2) == 0;
}

/* The compacted view: same primitives, labels and metrics as DrawXionDead,
   row 1 left out, the box 37 * scale shorter, touch ids kept as the row numbers. The tail (the video-ad
   reward check) is the original's, unchanged. */
static void draw_compact(void) {
    TempTextStorage labels[4];
    int x, y, row, visible, off;
    if (Xion.record.deathSelection == 1) Xion.record.deathSelection = 2;
    x = GetHScreenSizeX() - m_scale * 120;
    y = GetHScreenSizeY() - m_scale * 95;
    strcpy(labels[0].text, ppStr3.rows[668]);
    strcpy(labels[1].text, ppStr.rows[668]);
    strcpy(labels[2].text, ppStr1.rows[668]);
    strcpy(labels[3].text, ppStr2.rows[668]);
    /* The hidden row draws no touch area this frame: clear area 1 so a stale one cannot be hit. */
    TouchArea[1][0] = TouchArea[1][1] = TouchArea[1][2] = TouchArea[1][3] = -32768;
    DrawUIBox24alpha(&I_Default24[10], x + m_scale * 20, y, m_scale * 200, m_scale * 161, 200, 2);
    for (row = 0, visible = 0; row < 4; row++) {
        if (row == 1) continue;
        off = m_scale * 37 * visible++;
        DrawUIBox24Width(&I_Default24[9], x + m_scale * 24, y + m_scale * 47 + off, m_scale * 192);
        TextDraw_F(labels[row].text, x + m_scale * 120 + RelPos.values[0], y + m_scale * 59 + off + RelPos.values[1],
                   Xion.record.deathSelection == row ? 2 : 1, 10, m_scale, 1);
        if (Xion.record.deathSelection == row) WINESetCursorTarget(x + m_scale * 120, y + m_scale * 69 + off, 170);
        SetTouchArea(x + m_scale * 30, y + m_scale * 53 + off, m_scale * 182, I_Default24[9].height, m_scale * 3, row);
    }
    DrawUIBox24WidthAlpha2(&I_Default24[72], x + m_scale * 24, y + m_scale * 4, m_scale * 192, 25, 255, 0);
    TextDraw_F(ppStr.rows[669], RelPos.values[0] + GetHScreenSizeX(), y + RelPos.values[1] + m_scale * 15, 9, 11, m_scale, 1);
    if (nAdColony2Flag == 1) {
        nAdColony2RtVal = GetUnityAds2Point();
        if (nAdColony2RtVal > 0) {
            ClosePopup();
            SetAIState(0, 0);
            SetMenuStateVal(2, 0);
            gEntity.entities[0].health = gEntity.entities[0].maximumHealth;
            Xion.record.mana = Xion.record.maxMana;
            CallEffectSet(0x51, (int)gEntity.entities[0].x, (int)gEntity.entities[0].y, 0, 1);
            SetAniDigit(gEntity.entities[0].health, (int)gEntity.entities[0].x,
                        (int)gEntity.entities[0].y - (int)gEntity.entities[0].height, 0, 3);
            gEntity.entities[0].hitCooldown = 100;
            CheckTitleName(11, -1, 1);
            TrashItemKind(0x21, 0xbf, 1);
            nEventVal = 0x15;
            nEventVal_D = 0;
            nEventFlag = 1;
            nAdColony2Flag = 2;
            CallPopup(0x5e, 0, 0);
        }
    }
}

WEAK void DrawXionDead(void) {
    if (hide_book()) draw_compact();
    else C2R_orig_DrawXionDead();
}

WEAK void KeyXionDead(int key) {
    if (hide_book()) {
        unsigned char *row = &Xion.record.deathSelection;
        if (*row == 1) *row = 2;
        if (key == -1 || key == -2) {
            do *row = (unsigned char)((*row + (key == -1 ? 3 : 1)) % 4);
            while (*row == 1);
            return;
        }
    }
    C2R_orig_KeyXionDead(key);
}

/* Hidden: TouchXionDead's own body (decomp/module-16/touch-teleport.c) with area 1 refused, so GetTouchArea runs once. */
WEAK void TouchXionDead(int x, int y) {
    unsigned area;
    if (!hide_book()) {
        C2R_orig_TouchXionDead(x, y);
        return;
    }
    area = (unsigned)GetTouchArea(x, y);
    if (area <= 3 && area != 1) {
        if (Xion.record.deathSelection == area) KeyXionDead(-5);
        else Xion.record.deathSelection = (unsigned char)area;
    }
}
