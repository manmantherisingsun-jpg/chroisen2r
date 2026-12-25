#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/buff.h"
#include "../include/geometry.h"
#include "../include/image.h"
#include "../include/item.h"
#include "../include/item-state.h"
#include "../include/options.h"
#include "../include/text.h"
#include "../include/frame-buffer.h"

/* .dynsym sizes: I_Default24 1600 bytes (100 images), I_TouchUI 816 bytes (51 images),
   I_AliceBuffItem 64 bytes (4 images), AliceItem 1104 bytes (4 items). */
extern int m_scale;
extern Image24 I_Default24[100];
extern Image24 I_TouchUI[51];
extern Image24 I_AliceBuffItem[4];
extern Item AliceItem[4];
extern int alicebufftime;

enum {
    BUFF_SLOTS = 6,
    BUFF_ICON_SIZE = 22,   /* one buff icon cell, in unscaled pixels */
    BUFF_TIME_HOUR = 720   /* alicebufftime counts 12 ticks per minute (invented reading) */
};

extern void DrawItemIcon(Image24 *, int, int, int);
extern void DrawRotateRect(int, int, int, int, void *);
extern void DrawCoolDigit(int, int, int, int);
extern void DrawUIBox24WidthAlpha(Image24 *, int, int, int, int, int);
extern void getItemOptionval(int, char *, int, int, int);



extern int str_width(const void *input, int scale);
extern void TextDraw_F(const char *, int, int, int, int, int, int);

void DrawBuff(int y)
{
    int alice;
    int i;
    int offset;
    int width;
    int count;

    alice = 0;
    if (alicebufftime != 0) {
        DrawItemIcon(&I_AliceBuffItem[0], MyOption.record.touchPositions[5][0] + m_scale,
                     MyOption.record.touchPositions[5][1] + m_scale + y, 0);
        DrawRotateRect(alicebufftime, AliceItem[0].stats.values[ITEM_STAT_DURATION] * BUFF_TIME_HOUR,
                       MyOption.record.touchPositions[5][0] + m_scale,
                       MyOption.record.touchPositions[5][1] + m_scale + y, getOffScreen());
        DrawCoolDigit(alicebufftime, MyOption.record.touchPositions[5][0] + m_scale,
                      MyOption.record.touchPositions[5][1] + m_scale + y, 0);
        if (m_scale >= 2)
            WINE_DrawImage24(&I_TouchUI[13], MyOption.record.touchPositions[5][0] + 1,
                             MyOption.record.touchPositions[5][1] + y + 1, I_TouchUI[13].width,
                             I_TouchUI[13].height, 0, 0, 4, 32, getOffScreen());
        else
            WINE_DrawRectFix(MyOption.record.touchPositions[5][0], MyOption.record.touchPositions[5][1] + y,
                             m_scale * BUFF_ICON_SIZE, m_scale * BUFF_ICON_SIZE, 0xffff, 255, getOffScreen());
        alice = 1;
        if (alicebuffToolTip != 0) {
            alicebuffToolTip--;
            getItemOptionval(5, TEMPchar.text, AliceItem[0].stats.values[ITEM_STAT_PRIMARY],
                             AliceItem[0].stats.values[ITEM_STAT_SECONDARY], 1);
            width = str_width(TEMPchar.text, 1);
            DrawUIBox24WidthAlpha(&I_Default24[20], MyOption.record.touchPositions[5][0] - width / 2,
                                  MyOption.record.touchPositions[5][1] + y + 5, width + 7,
                                  alicebuffToolTip * 50 > 255 ? 255 : alicebuffToolTip * 50, 0);
            TextDraw_F(TEMPchar.text, MyOption.record.touchPositions[5][0] + RelPos.values[0] + 3 - width / 2,
                       MyOption.record.touchPositions[5][1] + y + RelPos.values[1] + 7, 15, 17, 1, 0);
        }
    }
    for (i = 0; i != BUFF_SLOTS; i++) {
        if (Buff.records[i].remaining == 0)
            break;
        if (m_scale < 2)
            offset = alice * -BUFF_ICON_SIZE + i * -BUFF_ICON_SIZE;
        else
            offset = (i + alice) * BUFF_ICON_SIZE * m_scale;
        DrawItemIcon(&I_BUFF[i], MyOption.record.touchPositions[5][0] + offset + m_scale,
                     MyOption.record.touchPositions[5][1] + m_scale + y, 0);
        DrawRotateRect(Buff.records[i].remaining, Buff.records[i].duration,
                       MyOption.record.touchPositions[5][0] + offset + m_scale,
                       MyOption.record.touchPositions[5][1] + m_scale + y, getOffScreen());
        DrawCoolDigit(Buff.records[i].remaining, MyOption.record.touchPositions[5][0] + offset + m_scale,
                      MyOption.record.touchPositions[5][1] + m_scale + y, 0);
        if (m_scale >= 2)
            WINE_DrawImage24(&I_TouchUI[13], MyOption.record.touchPositions[5][0] + offset,
                             MyOption.record.touchPositions[5][1] + y, I_TouchUI[13].width,
                             I_TouchUI[13].height, 0, 0, 4, 32, getOffScreen());
        else
            WINE_DrawRectFix(MyOption.record.touchPositions[5][0] + offset, MyOption.record.touchPositions[5][1] + y,
                             m_scale * BUFF_ICON_SIZE, m_scale * BUFF_ICON_SIZE, 0xffff, 255, getOffScreen());
        if (Buff.records[i].tooltip != 0) {
            Buff.records[i].tooltip--;
            getItemOptionval(5, TEMPchar.text, Buff.records[i].kinds[0], Buff.records[i].values[0], 1);
            width = str_width(TEMPchar.text, 1);
            DrawUIBox24WidthAlpha(&I_Default24[20], MyOption.record.touchPositions[5][0] + offset - width / 2,
                                  MyOption.record.touchPositions[5][1] + y + 5, width + 7,
                                  Buff.records[i].tooltip * 50 > 255 ? 255 : Buff.records[i].tooltip * 50, 0);
            TextDraw_F(TEMPchar.text,
                       MyOption.record.touchPositions[5][0] + offset + RelPos.values[0] + 3 - width / 2,
                       MyOption.record.touchPositions[5][1] + y + RelPos.values[1] + 7, 15, 17, 1, 0);
        }
    }
    for (count = 0; count != BUFF_SLOTS; count++)
        if (Buff.records[count].remaining == 0)
            break;
    if (count + alice == 0)
        WINE_DrawImage24Fastest(&I_Default24[27], MyOption.record.touchPositions[5][0],
                                MyOption.record.touchPositions[5][1] + y, getOffScreen());
}
