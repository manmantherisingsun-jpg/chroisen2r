#include "../include/wine-drawing.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/image.h"
#include "../include/default-images.h"
#include "../include/item.h"
#include "../include/item-banks.h"
#include "../include/player.h"
#include "../include/popup.h"
#include "../include/selected-items.h"
#include "../include/text.h"
#include "../include/frame-buffer.h"

enum {
    FUSION_FADE_IN_END = 18,   /* frames 1..17 flash the panel, frame 18 runs the fusion */
    FUSION_FADE_OUT_END = 35,
    NAME_WIDTH_LIMIT = 280,
    NO_NAME_LIMIT = 999
};

extern int GetHScreenSizeX(void), GetHScreenSizeY(void);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24alpha(Image24 *, int, int, int, int, int, int);
extern void DrawUIBox24Width(Image24 *, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern void TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);
extern void SetTouchArea(int, int, int, int, int, int);
extern void WINESetCursorTarget(int, int, int);


extern void DrawItemIcon(Image24 *, int, int, int);
extern int DrawItemName(Item *, int, int, int, int, int, int, int, int);
extern int SetFusion(Item *, Item *);
extern void SetfusionEnd(void);
extern void TrashItem(Item *, int);
extern int GetItemLevel(int, int, int);
extern void ClosePopup(void);
extern void CallPopup(int kind, int first, int second);
extern void CallPopupFirst(int, int, int);

/* DrawFusioning 0x1a5f8, 3644 bytes */
void DrawFusioning(void)
{
    int x = GetHScreenSizeX();
    int y = GetHScreenSizeY() - (m_scale * 222 >> 1);
    int width;
    int result;

    DrawUIBox24alpha(&I_Default24[10], x - m_scale * 110, y, m_scale * 220, m_scale * 222, 200, 0);
    DrawUIBox24WidthAlpha2(&I_MainUI24[137], x - m_scale * 105, y + m_scale * 6, m_scale * 210, 25, 255, 0);
    TextDraw_F("FUSION", x + RelPos.values[0], y + m_scale * 16 + RelPos.values[1], 9, 1, m_scale, 1);

    if (PopupFrame.value == 0) {
        DrawUIBox24alpha(&I_Default24[10], x - m_scale * 104, y + m_scale * 45, m_scale * 208, m_scale * 82, 120, 0);
        DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] + m_scale * 20, y + RelPos.values[1] + m_scale * 61, NO_NAME_LIMIT, 17, 1, 0, 0, 1);
        WINE_DrawImage24Fastest(&I_MainUI24[108], x - m_scale * 100, y + m_scale * 48, getOffScreen());
        DrawItemIcon(&I_SelectedIcon[0], x - m_scale * 90, y + m_scale * 57, 1);
        width = DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 61, NO_NAME_LIMIT, 17, 0, 0, 0, 1);
        if (width > NAME_WIDTH_LIMIT)
            DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 57, NAME_WIDTH_LIMIT, 17, 0, 0, 0, 0);
        else
            DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 61, NO_NAME_LIMIT, 17, 0, 0, 0, 0);
        WINE_DrawImage24Fastest(&I_MainUI24[108], x - m_scale * 100, y + m_scale * 86, getOffScreen());
        DrawItemIcon(&I_SelectedIcon[1], x - m_scale * 90, y + m_scale * 95, 1);
        width = DrawItemName(pSelectedItem.items[1], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 101, NO_NAME_LIMIT, 17, 1, 0, 0, 1);
        if (width > NAME_WIDTH_LIMIT)
            DrawItemName(pSelectedItem.items[1], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 94, NAME_WIDTH_LIMIT, 17, 0, 0, 0, 0);
        else
            DrawItemName(pSelectedItem.items[1], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 99, NO_NAME_LIMIT, 17, 0, 0, 0, 0);
        if (pSelectedItem.items[0]->kind < 32) {
            TextDraw_F(ppStr.rows[249], x + RelPos.values[0], y + m_scale * 133 + RelPos.values[1], 1, 9, m_scale, 1);
            TextDraw_F(ppStr.rows[250], x + RelPos.values[0], y + m_scale * 147 + RelPos.values[1], 1, 9, m_scale, 1);
            /* the third line comes from the second language table, as in retail */
            TextDraw_F(ppStr1.rows[250], x + RelPos.values[0], y + m_scale * 161 + RelPos.values[1], 1, 9, m_scale, 1);
        } else {
            TextDraw_F(ppStr.rows[251], x + RelPos.values[0], y + m_scale * 147 + RelPos.values[1], 1, 9, m_scale, 1);
        }
        DrawUIBox24Width(&I_Default24[9], x - m_scale * 85, y + m_scale * 180, m_scale * 75);
        TextDraw_F(ppStr.rows[252], x + RelPos.values[0] - m_scale * 48, y + m_scale * 191 + RelPos.values[1], (unsigned char)(2 - PopupState.values[0]), 10, m_scale, 1);
        SetTouchArea(x - m_scale * 85, y + m_scale * 180, m_scale * 75, I_Default24[9].height, m_scale * 5, 0);
        DrawUIBox24Width(&I_Default24[9], x + m_scale * 10, y + m_scale * 180, m_scale * 75);
        TextDraw_F(ppStr.rows[253], x + RelPos.values[0] + m_scale * 47, y + m_scale * 191 + RelPos.values[1], (unsigned char)(PopupState.values[0] + 1), 10, m_scale, 1);
        SetTouchArea(x + m_scale * 10, y + m_scale * 180, m_scale * 75, I_Default24[9].height, m_scale * 5, 1);
        WINESetCursorTarget(x - m_scale * 48 + PopupState.values[0] * 95 * m_scale, y + m_scale * 202, 170);
    } else if (PopupFrame.value < FUSION_FADE_IN_END) {
        DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] + m_scale * 20, y + RelPos.values[1] + m_scale * 61, NO_NAME_LIMIT, 17, 1, 0, 0, 1);
        WINE_DrawImage24Fastest(&I_MainUI24[108], x - m_scale * 100, y + m_scale * 48, getOffScreen());
        DrawItemIcon(&I_SelectedIcon[0], x - m_scale * 90, y + m_scale * 57, 1);
        width = DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 61, NO_NAME_LIMIT, 17, 0, 0, 0, 1);
        if (width > NAME_WIDTH_LIMIT)
            DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 57, NAME_WIDTH_LIMIT, 17, 0, 0, 0, 0);
        else
            DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 61, NO_NAME_LIMIT, 17, 0, 0, 0, 0);
        WINE_DrawImage24Fastest(&I_MainUI24[108], x - m_scale * 100, y + m_scale * 86, getOffScreen());
        DrawItemIcon(&I_SelectedIcon[1], x - m_scale * 90, y + m_scale * 95, 1);
        width = DrawItemName(pSelectedItem.items[1], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 101, NO_NAME_LIMIT, 17, 1, 0, 0, 1);
        if (width > NAME_WIDTH_LIMIT)
            DrawItemName(pSelectedItem.items[1], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 94, NAME_WIDTH_LIMIT, 17, 0, 0, 0, 0);
        else
            DrawItemName(pSelectedItem.items[1], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 99, NO_NAME_LIMIT, 17, 0, 0, 0, 0);
        DrawUIBox24Width(&I_Default24[9], x - m_scale * 85, y + m_scale * 180, m_scale * 75);
        TextDraw_F(ppStr.rows[252], x + RelPos.values[0] - m_scale * 48, y + m_scale * 191 + RelPos.values[1], (unsigned char)(2 - PopupState.values[0]), 10, m_scale, 1);
        DrawUIBox24Width(&I_Default24[9], x + m_scale * 10, y + m_scale * 180, m_scale * 75);
        TextDraw_F(ppStr.rows[253], x + RelPos.values[0] + m_scale * 47, y + m_scale * 191 + RelPos.values[1], (unsigned char)(PopupState.values[0] + 1), 10, m_scale, 1);
        WINE_FillRect(x - m_scale * 104, y + m_scale * 45, m_scale * 208, m_scale * 82, 0xffdf, (unsigned char)(PopupFrame.value * 15), getOffScreen());
        PopupFrame.value++;
    } else if (PopupFrame.value == FUSION_FADE_IN_END) {
        WINE_FillRect(x - m_scale * 104, y + m_scale * 45, m_scale * 208, m_scale * 82, 0xffdf, 255, getOffScreen());
        PopupFrame.value++;
        result = SetFusion(pSelectedItem.items[0], pSelectedItem.items[1]);
        if (result == 1 || result == 2) {
            if (result == 2) {
                TrashItem(pSelectedItem.items[0], 1);
                TrashItem(pSelectedItem.items[1], 1);
                pSelectedItem.items[0] = &Xion.record.items[GetItemLevel(SelectItem.records[0].kind, SelectItem.records[0].level, SelectItem.records[0].grade)];
            }
            SetfusionEnd();
        } else if (result == 3) {
            CallPopupFirst(135, 1, 0);
        } else {
            ClosePopup();
            CallPopup(61, 0, 0);
        }
    } else if (PopupFrame.value < FUSION_FADE_OUT_END) {
        DrawUIBox24alpha(&I_Default24[10], x - m_scale * 104, y + m_scale * 45, m_scale * 208, m_scale * 82, 120, 0);
        WINE_DrawImage24Fastest(&I_MainUI24[108], x - m_scale * 100, y + m_scale * 48, getOffScreen());
        DrawItemIcon(&I_SelectedIcon[0], x - m_scale * 90, y + m_scale * 57, 1);
        width = DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 61, NO_NAME_LIMIT, 17, 0, 0, 0, 1);
        if (width > NAME_WIDTH_LIMIT)
            DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 57, NAME_WIDTH_LIMIT, 17, 0, 0, 0, 0);
        else
            DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 61, NO_NAME_LIMIT, 17, 0, 0, 0, 0);
        DrawUIBox24Width(&I_Default24[9], x - m_scale * 37, y + m_scale * 180, m_scale * 75);
        TextDrawSentence(ppStr.rows[255], x + RelPos.values[0], y + m_scale * 196 + RelPos.values[1], 150, 22, 2, 10, 0, 255, 255, m_scale, 1);
        /* retail fade-out formula: the byte alpha wraps for frames 19..34 */
        WINE_FillRect(x - m_scale * 104, y + m_scale * 45, m_scale * 208, m_scale * 82, 0xffdf, (unsigned char)(35 - PopupFrame.value * 15), getOffScreen());
        PopupFrame.value++;
        WINESetCursorTarget(x, y + m_scale * 202, 0);
    } else {
        DrawUIBox24alpha(&I_Default24[10], x - m_scale * 104, y + m_scale * 45, m_scale * 208, m_scale * 82, 120, 0);
        WINE_DrawImage24Fastest(&I_MainUI24[108], x - m_scale * 100, y + m_scale * 48, getOffScreen());
        DrawItemIcon(&I_SelectedIcon[0], x - m_scale * 90, y + m_scale * 57, 1);
        width = DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 61, NO_NAME_LIMIT, 17, 0, 0, 0, 1);
        if (width > NAME_WIDTH_LIMIT)
            DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 57, NAME_WIDTH_LIMIT, 17, 0, 0, 0, 0);
        else
            DrawItemName(pSelectedItem.items[0], x + RelPos.values[0] - m_scale * 60, y + RelPos.values[1] + m_scale * 61, NO_NAME_LIMIT, 17, 0, 0, 0, 0);
        TextDraw_F(ppStr.rows[254], x + RelPos.values[0], y + m_scale * 140 + RelPos.values[1], 1, 9, m_scale, 1);
        DrawUIBox24Width(&I_Default24[9], x - m_scale * 37, y + m_scale * 180, m_scale * 75);
        TextDrawSentence(ppStr.rows[255], x + RelPos.values[0], y + m_scale * 196 + RelPos.values[1], 150, 22, 2, 10, 0, 255, 255, m_scale, 1);
        SetTouchArea(x - m_scale * 37, y + m_scale * 180, m_scale * 75, I_Default24[9].height, m_scale * 5, 0);
        WINESetCursorTarget(x, y + m_scale * 202, 170);
    }
}
