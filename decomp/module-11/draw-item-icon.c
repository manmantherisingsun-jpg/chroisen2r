#include "../include/image.h"
#include "../include/buff.h"
#include "../include/menu-state.h"
#include "../include/item-tables.h"
#include "../include/runtime-globals.h"
#include "../include/skill.h"
#include "../include/options.h"
#include "../include/primitive.h"
#include "../include/frame-buffer.h"

/* Local declarations that differ from the headers:
 * graphics-globals.h declares I_IconTemp as unsigned char[]; .dynsym gives it
 * 16 bytes (one Image24) and DrawItemIcon reads its width/height at +8/+10. */
extern int m_scale;
extern Image24 I_IconTemp;
/* buff.h declares ItemCooldown.unk_2 (the cooldown total) as short; retail
 * reads it with ldrh, hence the (unsigned short) below until the header changes. */
extern unsigned char Ani3[3];
extern unsigned char Ani5[5];

extern void WINE_DrawImageFastest(void *image, int x, int y, int flip, Image24 *screen);
extern void WINE_DrawImageFasterScale2x(Image24 *image, int x, int y, int width, int height, int sx, int sy,
                                        unsigned key, void *screen);
extern void WINE_DrawImageFaster(Image24 *image, int x, int y, int width, int height, int srcX, int srcY,
                                 int flip, unsigned key, void *screen);
extern void WINE_DrawImage8Mask24(Image24 *image, Image24 *mask, int x, int y, int width, int height, int srcX, int srcY, unsigned char flip, unsigned key, ScreenImage *screen);
extern void DrawRotateRect(int frame, int total, int x, int y, Image24 *screen);
extern void WINE_FillRect(int x, int y, int width, int height, unsigned color, int alpha, Image24 *screen);
extern int getShortCutItemCoolTimekind(int slot);

/* DrawItemIcon 0x4d86c, 796 bytes. slot >= 100 draws shortcut slot (slot - 100)
 * with its cooldown sweep and state flash; slot 1 draws a masked icon; other
 * slots draw the icon directly. Masked icons are composed in I_IconTemp.
 * The shortcut overlay is written once per scale arm: retail carries the zero
 * and the I_IconTemp pointer from each arm into it, and post-reload
 * cross-jumping merged the two identical copies. */
void DrawItemIcon(Image24 *icon, int x, int y, int slot)
{
    int index;
    Byte group;
    Byte member;
    int coolKind;
    int pos;

    if (m_scale > 1) {
        if (slot >= 100) {
            index = slot - 100;
            WINE_DrawImageFastest(getOffScreen(), -x, -y, 0, &I_IconTemp);
            WINE_DrawImageFasterScale2x(icon, 0, 0, icon->width, icon->height, 0, 0, ClearVal, &I_IconTemp);
            if (ShortCutInfoKind[index] == 1) {
                group = ShortCutInfoNumber[index] / 50;
                member = ShortCutInfoNumber[index] % 50;
                DrawRotateRect(pSkill.groups[group][member].cooldown, pSkill.groups[group][member].totalCooldown, 0, 0,
                               &I_IconTemp);
            } else if (ShortCutInfoKind[index] == 2) {
                coolKind = getShortCutItemCoolTimekind(index);
                if (coolKind >= 1 && coolKind <= 4) {
                    pos = index % 5;
                    DrawRotateRect(ItemCoolTime.records[coolKind - 1].cooldown, (unsigned short)ItemCoolTime.records[coolKind - 1].totalCooldown,
                                   MyOption.record.touchPositions[pos][0] - 1 - m_scale * 10,
                                   MyOption.record.touchPositions[pos][1] - 1 - m_scale * 10, &I_IconTemp);
                }
            }
            if (ShortCutState[index] != 0) {
                if (ShortCutState[index] <= 10)
                    WINE_FillRect(0, 0, m_scale * 20, m_scale * 20, 0xfa08, (Byte)(Ani3[ShortCutState[index] - 8] * 8 - 1),
                                  &I_IconTemp);
                else if (ShortCutState[index] <= 20)
                    WINE_FillRect(0, 0, m_scale * 20, m_scale * 20, 0xc61f, (Byte)(Ani5[ShortCutState[index] - 16] * 8 - 1),
                                  &I_IconTemp);
            }
            WINE_DrawImage8Mask24(&I_IconTemp, &I_Default24[93], x, y, I_IconTemp.width, I_IconTemp.height, 0, 0, 0, 32,
                                  getOffScreen());
        } else if (slot == 1) {
            WINE_DrawImageFastest(getOffScreen(), -x, -y, 0, &I_IconTemp);
            WINE_DrawImageFasterScale2x(icon, 0, 0, icon->width, icon->height, 0, 0, ClearVal, &I_IconTemp);
            WINE_DrawImage8Mask24(&I_IconTemp, &I_Default24[93], x, y, I_IconTemp.width, I_IconTemp.height, 0, 0, 0, 32,
                                  getOffScreen());
        } else {
            WINE_DrawImageFasterScale2x(icon, x, y, icon->width, icon->height, 0, 0, ClearVal, getOffScreen());
        }
    } else {
        if (slot >= 100) {
            index = slot - 100;
            WINE_DrawImageFastest(getOffScreen(), -x, -y, 0, &I_IconTemp);
            WINE_DrawImageFaster(icon, 0, 0, icon->width, icon->height, 0, 0, 0, ClearVal, &I_IconTemp);
            if (ShortCutInfoKind[index] == 1) {
                group = ShortCutInfoNumber[index] / 50;
                member = ShortCutInfoNumber[index] % 50;
                DrawRotateRect(pSkill.groups[group][member].cooldown, pSkill.groups[group][member].totalCooldown, 0, 0,
                               &I_IconTemp);
            } else if (ShortCutInfoKind[index] == 2) {
                coolKind = getShortCutItemCoolTimekind(index);
                if (coolKind >= 1 && coolKind <= 4) {
                    pos = index % 5;
                    DrawRotateRect(ItemCoolTime.records[coolKind - 1].cooldown, (unsigned short)ItemCoolTime.records[coolKind - 1].totalCooldown,
                                   MyOption.record.touchPositions[pos][0] - 1 - m_scale * 10,
                                   MyOption.record.touchPositions[pos][1] - 1 - m_scale * 10, &I_IconTemp);
                }
            }
            if (ShortCutState[index] != 0) {
                if (ShortCutState[index] <= 10)
                    WINE_FillRect(0, 0, m_scale * 20, m_scale * 20, 0xfa08, (Byte)(Ani3[ShortCutState[index] - 8] * 8 - 1),
                                  &I_IconTemp);
                else if (ShortCutState[index] <= 20)
                    WINE_FillRect(0, 0, m_scale * 20, m_scale * 20, 0xc61f, (Byte)(Ani5[ShortCutState[index] - 16] * 8 - 1),
                                  &I_IconTemp);
            }
            WINE_DrawImage8Mask24(&I_IconTemp, &I_Default24[93], x, y, I_IconTemp.width, I_IconTemp.height, 0, 0, 0, 32,
                                  getOffScreen());
        } else if (slot == 1) {
            WINE_DrawImageFastest(getOffScreen(), -x, -y, 0, &I_IconTemp);
            WINE_DrawImageFaster(icon, 0, 0, icon->width, icon->height, 0, 0, 0, ClearVal, &I_IconTemp);
            WINE_DrawImage8Mask24(&I_IconTemp, &I_Default24[93], x, y, I_IconTemp.width, I_IconTemp.height, 0, 0, 0, 32,
                                  getOffScreen());
        } else {
            WINE_DrawImageFaster(icon, x, y, icon->width, icon->height, 0, 0, 0, ClearVal, getOffScreen());
        }
    }
}
