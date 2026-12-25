#ifdef C2R_PORT
#include <string.h>
#endif

/* obj25's 256 B precede it. */
#include "../include/balance.h"
#include "../include/entity.h"
#include "../include/player.h"
#include "../include/item.h"
struct AttackOptions {
    int unk_0[60];
    int attackPercent;
    int magicAttackPercent;
    int unk_f8[15];
    int powerPercent;
    int unk_138[74];
    int weaponBonus[16];
};
extern int getWeaponKind(int);

/* StrengthenAtt 0x919f0, 84 bytes: attack after `level` strengthening steps (each at least +1). */
int StrengthenAtt(int value, int level)
{
    int factors[20] = {1102, 1102, 1102, 1102, 1102, 1102, 1101, 1100, 1099, 1097, 1095, 1093,
                       1090, 1087, 1084, 1080, 1076, 1072, 1067, 1062};   /* per mille per step */
    int values[21];
    int index;
    unsigned cur;

    cur = value;
    values[0] = value;
    for (index = 1; index <= level; index++) {
        cur = cur * factors[index - 1] / 1000U;
        values[index] = cur;
        if (values[index - 1] >= values[index]) values[index] = values[index - 1] + 1;
    }
    return values[level];
}

/* StrengthenDef 0x91a44, 92 bytes: defence after `level` strengthening steps. */
int StrengthenDef(int value, int level)
{
    int factors[20] = {1084, 1084, 1084, 1084, 1084, 1084, 1084, 1084, 1084, 1084, 1083, 1082,
                       1081, 1080, 1079, 1077, 1075, 1073, 1070, 1067};
    int values[21];
    int index;

    values[0] = value;
    for (index = 1; index <= level; index++) {
        value = value * factors[index - 1] / 1000;
        values[index] = value;
        if (values[index - 1] >= value) values[index] = values[index - 1] + 1;
    }
    return values[level];
}

/* StrengthenVal 0x91aa0, 88 bytes: other stats after `level` strengthening steps (the attack factors). */
int StrengthenVal(int value, int level)
{
    int factors[20] = {1102, 1102, 1102, 1102, 1102, 1102, 1101, 1100, 1099, 1097, 1095, 1093,
                       1090, 1087, 1084, 1080, 1076, 1072, 1067, 1062};
    int values[21];
    int index;

    values[0] = value;
    for (index = 1; index <= level; index++) {
        value = value * factors[index - 1] / 1000;
        values[index] = value;
        if (values[index - 1] >= value) values[index] = values[index - 1] + 1;
    }
    return values[level];
}

/* getPhisicalMinAtt */
int getPhisicalMinAtt(int stat, unsigned char *equip, struct AttackOptions *options) {
    int jobs[12] = {100, 100, 100, 100, 100, 100, 100, 100, 100, 30, 60, 60};
    int value;
    int kind;
    value = gEntity.entities[0].level * BAL_T.values[0] / 10;
    value += BAL_T.values[1] * stat / 10;
    value += BAL_T.values[2] / 10;
    if (equip[3] != 255) {
        int power = (Xion.record.items[equip[3]].stats.values[ITEM_STAT_PRIMARY] * (options->powerPercent + 100) + 99) / 100;
        power = StrengthenAtt(power, Xion.record.items[equip[3]].strengthen);
        value += power * jobs[Xion.record.weaponKind] / 100;
    }
    kind = getWeaponKind(equip[3]);
    if (kind) value = (value * (options->attackPercent + 100) + options->weaponBonus[kind] + 99) / 100;
    else value = (value * (options->attackPercent + 100) + 99) / 100;
    return value * (Xion.record.attackBonus + 10) / 10;
}

/* getPhisicalMaxAtt */
int getPhisicalMaxAtt(int stat, unsigned char *equip, struct AttackOptions *options) {
    int jobs[12] = {100, 100, 100, 100, 100, 100, 100, 100, 100, 30, 60, 60};
    int value;
    int kind;
    value = gEntity.entities[0].level * BAL_T.values[0] / 10;
    value += BAL_T.values[1] * stat / 10;
    value += BAL_T.values[2] / 10;
    if (equip[3] != 255) {
        int power = (Xion.record.items[equip[3]].stats.values[ITEM_STAT_SECONDARY] * (options->powerPercent + 100) + 99) / 100;
        power = StrengthenAtt(power, Xion.record.items[equip[3]].strengthen);
        value += power * jobs[Xion.record.weaponKind] / 100;
    }
    kind = getWeaponKind(equip[3]);
    if (kind) value = (value * (options->attackPercent + 100) + options->weaponBonus[kind] + 99) / 100;
    else value = (value * (options->attackPercent + 100) + 99) / 100;
    return value * (Xion.record.attackBonus + 10) / 10;
}

/* getMagicalMinAtt */
int getMagicalMinAtt(int stat, unsigned char *equip, struct AttackOptions *options) {
    int jobs[12] = {10, 30, 20, 70, 50, 60, 30, 30, 40, 100, 100, 100};
    int value;
    int kind;
    value = gEntity.entities[0].level * BAL_T.values[3] / 10;
    value += BAL_T.values[4] * stat / 10;
    value += BAL_T.values[5] / 10;
    if (equip[3] != 255) {
        int power = (Xion.record.items[equip[3]].stats.values[ITEM_STAT_PRIMARY] * (options->powerPercent + 100) + 99) / 100;
        power = StrengthenAtt(power, Xion.record.items[equip[3]].strengthen);
        value += power * jobs[Xion.record.weaponKind] / 100;
    }
    kind = getWeaponKind(equip[3]);
    if (kind) value = (value * (options->magicAttackPercent + 100) + options->weaponBonus[kind] + 99) / 100;
    else value = (value * (options->magicAttackPercent + 100) + 99) / 100;
    return value * (Xion.record.attackBonus + 10) / 10;
}

/* getMagicalMaxAtt */
int getMagicalMaxAtt(int stat, unsigned char *equip, struct AttackOptions *options) {
    int jobs[12] = {10, 30, 20, 70, 50, 60, 30, 30, 40, 100, 100, 100};
    int value;
    int kind;
    value = gEntity.entities[0].level * BAL_T.values[3] / 10;
    value += BAL_T.values[4] * stat / 10;
    value += BAL_T.values[5] / 10;
    if (equip[3] != 255) {
        int power = (Xion.record.items[equip[3]].stats.values[ITEM_STAT_SECONDARY] * (options->powerPercent + 100) + 99) / 100;
        power = StrengthenAtt(power, Xion.record.items[equip[3]].strengthen);
        value += power * jobs[Xion.record.weaponKind] / 100;
    }
    kind = getWeaponKind(equip[3]);
    if (kind) value = (value * (options->magicAttackPercent + 100) + options->weaponBonus[kind] + 99) / 100;
    else value = (value * (options->magicAttackPercent + 100) + 99) / 100;
    return value * (Xion.record.attackBonus + 10) / 10;
}


#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/graphics-globals.h"
#include "../include/popup.h"
#include "../include/skill-counts.h"
#include "../include/image.h"
#ifndef C2R_PORT
typedef unsigned int size_t;
#endif
typedef _Bool bool;
#define CONCAT22(a,b) (((UInt)(a)<<16)|(unsigned short)(b))
#define CONCAT44(a,b) (((unsigned long long)(UInt)(a)<<32)|(UInt)(b))
#define CONCAT11(a,b) (((unsigned short)(Byte)(a)<<8)|(Byte)(b))
extern Image24 I_Icon[30];
#ifndef C2R_PORT
extern void *memcpy(void *, const void *, unsigned);
#endif
extern void DrawDescript(), DrawJobName(), DrawUIBox24(), DrawUIBox24Width(), SetTouchArea(), TextDrawBold();
extern void WINESetCursorTarget(), DrawItemIcon(), DrawSkillDescrib(), DrawUIBox24WidthAlpha(), WINE_DrawImage24Fastest();
extern int GetHScreenSizeX(), GetHScreenSizeY(), __udivsi3(), __aeabi_idivmod(), __divsi3();
extern void *getOffScreen();
/* DrawSelectChangeJob -- three job tabs using the shared tab-width table. */
void DrawSelectChangeJob(void)
{
    int width = m_scale * 220;
    int height = m_scale * 220;
    int x = GetHScreenSizeX() - width / 2;
    int y = GetHScreenSizeY() - height / 2;
    int tabWidths[12] = {59,75,61,65,65,65,55,73,65,56,79,59};
    int i, offset = 0;
    DrawUIBox24(&I_Default24[10],x,y,width,height,0);
    TextDrawBold(
        ppStr.rows[670], GetHScreenSizeX() + RelPos.values[0], y + m_scale * 10 + RelPos.values[1], 65535,
        m_scale, 1);
    x -= m_scale * 30;
    for (i = 0; i < 3; i++) {
        if (i == PopupState.values[0]) {
            DrawUIBox24Width(&I_MainUI24[123],x + m_scale * 42 + offset,y + m_scale * 28 - 1,
                            m_scale * (tabWidths[i + (unsigned char)(Xion.record.job / 3) * 3] + 4));
            DrawJobName(i + (unsigned char)(Xion.record.job / 3) * 3,1,
                        x + m_scale * 44 + offset + m_scale * (tabWidths[i + (unsigned char)(Xion.record.job / 3) * 3] / 2),
                        y + m_scale * 42,11);
            WINESetCursorTarget(x + m_scale * 44 + m_scale * (tabWidths[i + (unsigned char)(Xion.record.job / 3) * 3] / 2) + offset,
                                y + m_scale * 53,170);
        } else {
            DrawUIBox24Width(&I_Default24[9],x + m_scale * 44 + offset,y + m_scale * 30,
                                 m_scale * tabWidths[i + (unsigned char)(Xion.record.job / 3) * 3]);
            DrawJobName(i + (unsigned char)(Xion.record.job / 3) * 3,1,
                        x + m_scale * 44 + offset + m_scale * (tabWidths[i + (unsigned char)(Xion.record.job / 3) * 3] / 2),
                        y + m_scale * 42,11);
        }
        SetTouchArea(x + m_scale * 44 + offset,y + m_scale * 30,
                     m_scale * tabWidths[i + (unsigned char)(Xion.record.job / 3) * 3],m_scale * 36,0,i);
        offset += tabWidths[i + (unsigned char)(Xion.record.job / 3) * 3] * m_scale;
    }
    DrawDescript(1,1);
}
/* DrawExtreamSkillSelect1 -- job tabs and the extreme-skill selection grid. */
void DrawExtreamSkillSelect1(void)
{
    int width = m_scale * 220;
    int height = m_scale * 240;
    int x = GetHScreenSizeX() - width / 2;
    int y = GetHScreenSizeY() - height / 2;
    int tabWidths[12] = {59,75,61,65,65,65,55,73,65,56,79,59};
    int tab, offset = 0;
    unsigned skill;
    int col, row;
    DrawUIBox24(&I_Default24[10],x,y,width,height,0);
    x -= m_scale * 30;
    for (tab = 0; tab < 3; tab++) {
        if (tab == PopupState.values[1] >> 4) {
            DrawUIBox24Width(&I_MainUI24[35],x + m_scale * 44 + offset,y + m_scale * 9,
                            m_scale * tabWidths[tab + (unsigned char)(Xion.record.job / 3) * 3]);
            DrawJobName(tab + (unsigned char)(Xion.record.job / 3) * 3,1,
                        x + m_scale * 44 + offset + m_scale * (tabWidths[tab + (unsigned char)(Xion.record.job / 3) * 3] / 2),
                        y + m_scale * 22,11);
            WINESetCursorTarget(x + m_scale * 44 + m_scale * (tabWidths[tab + (unsigned char)(Xion.record.job / 3) * 3] / 2) + offset,
                                y + m_scale * 33,170);
        } else {
            DrawUIBox24WidthAlpha(&I_Default24[9],x + m_scale * 44 + offset,y + m_scale * 10,
                                 m_scale * tabWidths[tab + (unsigned char)(Xion.record.job / 3) * 3],255,0);
            DrawJobName(tab + (unsigned char)(Xion.record.job / 3) * 3,1,
                        x + m_scale * 44 + offset + m_scale * (tabWidths[tab + (unsigned char)(Xion.record.job / 3) * 3] / 2),
                        y + m_scale * 22,11);
        }
        SetTouchArea(x + m_scale * 44 + offset,y + m_scale * 10,
                     m_scale * tabWidths[tab + (unsigned char)(Xion.record.job / 3) * 3],m_scale * 36,0,tab);
        offset += tabWidths[tab + (unsigned char)(Xion.record.job / 3) * 3] * m_scale;
    }
    for (skill = 0; (int)skill < gSkillCount[4]; skill++) {
        int scale = m_scale;
        col = (int)skill % 5 * 37;
        int iconX = x + scale * 45 + col * scale;
        row = (int)skill / 5 * 38;
        WINE_DrawImage24Fastest(&I_MainUI24[135],iconX,
                                y + scale * 46 + row * scale,getOffScreen());
        if (skill == (PopupState.values[1] & 15)) {
            WINE_DrawImage24Fastest(&I_MainUI24[136],x + m_scale * 42 + col * m_scale - 1,
                                    y + m_scale * 43 + row * m_scale,getOffScreen());
        }
        DrawItemIcon(&I_Icon[skill],x + m_scale * 56 + col * m_scale,
                     y + m_scale * 57 + row * m_scale,0);
        if ((PopupState.values[1] & 15) == skill && PopupState.values[0] == 1) {
            WINESetCursorTarget(x + m_scale * 65 + col * m_scale,
                                y + m_scale * 68 + row * m_scale,170);
        }
        SetTouchArea(x + m_scale * 51 + col * m_scale,y + m_scale * 52 + row * m_scale,
                     m_scale * 31,m_scale * 31,m_scale * 5,skill + 10);
    }
    DrawSkillDescrib(4,PopupState.values[1] & 15,0,x + m_scale * 50,y + m_scale * 125,1);
}


/* ---- DrawHairStyle 0x96a10 and KeyHairStyle 0x96c70 ---- */
extern PartImage I_HairCut[];
extern int GetMenuStateVal(int);
extern void DrawSmallBase(int, int, int);
extern void WINE_DrawImageColor_indexedScale2x(PartImage *, int, int, int, int, int, int, int, int, int, int, int,
                                               int, int, int, void *);
extern void SetMenuStateVal(int, int), SetCostumeData(int, int), LoadEntitysImage(void);
extern void FormalMessage(const char *first, const char *second, int index, int timer, unsigned char color);
extern void CallPopup(int kind, int first, int second);

/* DrawHairStyle: the six hairstyle slots of the barber menu; locked styles are drawn dark. */
void DrawHairStyle(void) {
    int x = GetHScreenSizeX() - m_scale * 120;
    int y = GetHScreenSizeY();
    int step = m_scale;
    int offsets[6][2] = {{0, 0}, {-4, -3}, {-3, -3}, {1, -1}, {-4, -3}, {1, -1}};   /* icon nudge per slot */
    int locks[6] = {1, 0, 0, 1, 2, 2}; /* 0 always, 1 after rebirth, 2 after rebirth in extreme mode */
    int brightness;
    int i;

    DrawSmallBase(0, step * 60, 1);
    DrawUIBox24Width(&I_Default24[67], x + m_scale * 30, y - m_scale * 45, m_scale * 182);
    TextDrawBold("Change Hairstyle", GetHScreenSizeX() + RelPos.values[0], y + RelPos.values[1] - m_scale * 32,
                 0x9b51, m_scale, 1);
    for (i = 0; i < 6; i++) {
        if (i == GetMenuStateVal(2))
            WINESetCursorTarget(x + m_scale * 22 + i * step * 40, y + m_scale * 20, 170);
        if (i == Xion.record.baseSpriteVariant)
            WINE_DrawImage24Fastest(&I_MainUI24[35], x + m_scale * 3 + i * step * 40, y - m_scale, getOffScreen());
        else
            WINE_DrawImage24Fastest(&I_MainUI24[36], x + m_scale * 4 + i * step * 40, y, getOffScreen());
        if (locks[i] > 0 && !Xion.record.rebirth)
            brightness = 5;
        else if (locks[i] > 0 && locks[i] != 1 && !Xion.record.extreme)
            brightness = 5;
        else
            brightness = 32;
        PartImage *hair = &I_HairCut[i];
        int scale = m_scale;
        int previewX = x + scale * 9 + i * step * 40;
        int previewY = y + scale * 4;
        WINE_DrawImageColor_indexedScale2x(hair, 0, previewX + scale * offsets[i][0],
                                           previewY + offsets[i][1] * scale, hair->widths[0],
                                           hair->heights[0], 0, 0, 0, 255, brightness, brightness, brightness,
                                           0, 0xf81f, getOffScreen());
        SetTouchArea(i * step * 40 + x, y, m_scale * 40, m_scale * 38, 0, i);
    }
}

/* KeyHairStyle 0x96c70, 252 bytes */
void KeyHairStyle(int key) {
    int unlock[6] = {1, 0, 0, 1, 2, 2};   /* same as DrawHairStyle's locks */
    switch (key) {
    case -5: {
        int selected = GetMenuStateVal(2);
        if (unlock[selected] == 1 && Xion.record.rebirth == 0) {
            CallPopup(95, 52, 0);
        } else {
            selected = GetMenuStateVal(2);
            if (unlock[selected] == 2 && Xion.record.extreme == 0) {
                CallPopup(95, 53, 0);
            } else {
                Xion.record.baseSpriteVariant = GetMenuStateVal(2);
                SetCostumeData(0, 0);
                LoadEntitysImage();
                FormalMessage(ppStr.text + 0xa44e8, ppStr1.text + 0xa44e8, 1, 20, 0);
                SetMenuStateVal(-1, 1);
            }
        }
        break;
    }
    case -16:
        SetMenuStateVal(-1, 1);
        break;
    case -3: {
        int selected = GetMenuStateVal(2) - 1;
        if (selected < 0) {
            selected = 5;
        }
        SetMenuStateVal(selected, 2);
        break;
    }
    case -4: {
        int selected = GetMenuStateVal(2) + 1;
        if (selected >= 6) {
            selected = 0;
        }
        SetMenuStateVal(selected, 2);
        break;
    }
    }
}
