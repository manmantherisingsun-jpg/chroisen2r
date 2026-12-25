#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
#include "../include/graphics-state.h"
#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/entity.h"
#include "../include/image.h"
#include "../include/frame-buffer.h"

#ifndef C2R_PORT
typedef unsigned int size_t;
#endif

extern Image24 I_TouchUI[51];
extern unsigned char Ani12[12];
extern unsigned short Blend[10][512];
extern int frame;

extern void DrawUIBox24Width(Image24 *image, int x, int y, int width);
extern void DrawUIBox24WidthAlpha2(Image24 *image, int x, int y, int width, int sourceX, int alpha, int brightness);
extern int DrawUnderBarText(char *text, int x, int y, int height, int entity, int color, int alpha, int current,
                             int maximum, int font, int unk_a);
extern void TextDraw_F(const char *text, int x, int y, int font, int color, int unk_5, int unk_6);



extern void setAlpha(int value);
extern int str_width(const void *input, int scale);
#ifndef C2R_PORT
extern int sprintf(char *buffer, const char *format, ...);
extern char *strcpy(char *destination, const char *source);
extern size_t strlen(const char *text);
#endif

/* DrawEntityNameScaled 0x32cb4: name plate above an entity, scaled by m_ScopeRate percent.
   boxWidth is the plate width (text width + 40); retail adds the 40 right after str_width, before it
   reads m_ScopeRate, which decides the reload registers in the 9..12 and 13 arms. */
void DrawEntityNameScaled(int index)
{
    Entity *entity = &gEntity.entities[index];
    int x = entity->x - RelPos.values[0];
    int y = entity->y - entity->height - RelPos.values[1];
    int effectX = entity->lastX - RelPos.values[0];
    int effectY = entity->lastY - entity->height - RelPos.values[1];
    unsigned type;

    if (entity->seed != 0) {
        int lift = entity->seed / -10000;

        y += lift;
        effectY += lift;
    }
    type = entity->type;
    if (type == 255) {
        int nameY = entity->y - RelPos.values[1] - 48;

        strcpy(TEMPchar.text, entity->name);
        DrawUnderBarText(TEMPchar.text, x * m_ScopeRate / 100, nameY * m_ScopeRate / 100, 8, index, 0,
                         entity->nameAlpha * 35, 1, 1, 1, 0);
        strcpy(TEMPchar.text, entity->title);
        if (strlen(TEMPchar.text) > 1)
            DrawUnderBarText(TEMPchar.text, x * m_ScopeRate / 100, nameY * m_ScopeRate / 100 - 15, 8,
                             index, 0, entity->nameAlpha * 35, 1, 1, 5, 0);
        return;
    }
    if (type >= 4 && type <= 7) {
        int alpha;
        int boxWidth;

        switch (type) {
        case 4:
        default:
            sprintf(TEMPchar.text, "%s %s", ppStr.rows[326], entity->name);
            break;
        case 5:
            sprintf(TEMPchar.text, "%s %s", ppStr.rows[327], entity->name);
            break;
        case 6:
            sprintf(TEMPchar.text, "%s %s", ppStr.rows[328], entity->name);
            break;
        case 7:
            sprintf(TEMPchar.text, "%s %s", ppStr.rows[329], entity->name);
            break;
        }
        alpha = entity->nameAlpha * 51;
        setAlpha(alpha);
        boxWidth = str_width(TEMPchar.text, 1) + 40;
        DrawUIBox24WidthAlpha2(&I_TouchUI[20], x * m_ScopeRate / 100 - boxWidth / 2,
                               y * m_ScopeRate / 100, boxWidth, 10, alpha, 0);
        DrawUIBox24WidthAlpha2(&I_TouchUI[22], x * m_ScopeRate / 100 - (boxWidth - 10) / 2,
                               y * m_ScopeRate / 100 + 1,
                               entity->health * (boxWidth - 6) / entity->maximumHealth, 10, alpha, 0);
        WINE_DrawImageEffect(&I_Default[24], effectX * m_ScopeRate / 100 - boxWidth / 2 - 25,
                             effectY * m_ScopeRate / 100 - 10, I_Default[24].width, I_Default[24].height, 0, 0,
                             0, Blend[3], Ani12[frame % 12], 7, 0, getOffScreen());
        WINE_DrawImage24alpha(&I_TouchUI[21], x * m_ScopeRate / 100 - boxWidth / 2 - 28,
                              y * m_ScopeRate / 100 - 12, I_TouchUI[21].width, I_TouchUI[21].height, 0, 0, 0,
                              32, alpha, getOffScreen());
        TextDraw_F(TEMPchar.text, x * m_ScopeRate / 100 + RelPos.values[0],
                   y * m_ScopeRate / 100 - 8 + RelPos.values[1], 1, 9, 1, 1);
        setAlpha(255);
        return;
    }
    if (type == 8)
        return;
    if (type >= 9 && type <= 12) {
        int alpha = entity->nameAlpha * 51;
        int boxWidth;

        setAlpha(alpha);
        sprintf(TEMPchar.text, "|15Chief| %s", entity->name);
        boxWidth = str_width(TEMPchar.text, 1) + 40;
        DrawUIBox24WidthAlpha2(&I_TouchUI[20], x * m_ScopeRate / 100 - boxWidth / 2,
                               y * m_ScopeRate / 100, boxWidth, 10, alpha, 0);
        DrawUIBox24WidthAlpha2(&I_TouchUI[24], x * m_ScopeRate / 100 - (boxWidth - 10) / 2,
                               y * m_ScopeRate / 100 + 1,
                               entity->health * (boxWidth - 6) / entity->maximumHealth, 10, alpha, 0);
        WINE_DrawImageEffect(&I_Default[24], effectX * m_ScopeRate / 100 - boxWidth / 2 - 27,
                             effectY * m_ScopeRate / 100 - 10, I_Default[24].width, I_Default[24].height, 0, 0,
                             0, Blend[3], Ani12[frame % 12], 7, 0, getOffScreen());
        WINE_DrawImage24alpha(&I_TouchUI[23], x * m_ScopeRate / 100 - boxWidth / 2 - 30,
                              y * m_ScopeRate / 100 - 13, I_TouchUI[23].width, I_TouchUI[23].height, 0, 0, 0,
                              32, alpha, getOffScreen());
        TextDraw_F(TEMPchar.text, x * m_ScopeRate / 100 + RelPos.values[0],
                   y * m_ScopeRate / 100 - 8 + RelPos.values[1], 1, 9, 1, 1);
        setAlpha(255);
        return;
    } else if (type == 13) {
        int alpha = entity->nameAlpha * 51;
        int boxWidth;

        setAlpha(alpha);
        sprintf(TEMPchar.text, "|15Boss %s|", entity->name);
        boxWidth = str_width(TEMPchar.text, 1) + 40;
        DrawUIBox24WidthAlpha2(&I_TouchUI[20], x * m_ScopeRate / 100 - boxWidth / 2,
                               y * m_ScopeRate / 100, boxWidth, 10, alpha, 0);
        DrawUIBox24WidthAlpha2(&I_TouchUI[26], x * m_ScopeRate / 100 - (boxWidth - 10) / 2,
                               y * m_ScopeRate / 100 + 1,
                               entity->health * (boxWidth - 6) / entity->maximumHealth, 10, alpha, 0);
        WINE_DrawImageEffect(&I_Default[24], effectX * m_ScopeRate / 100 - boxWidth / 2 - 27,
                             effectY * m_ScopeRate / 100 - 10, I_Default[24].width, I_Default[24].height, 0, 0,
                             0, Blend[3], Ani12[frame % 12], 2, 0, getOffScreen());
        WINE_DrawImage24alpha(&I_TouchUI[25], x * m_ScopeRate / 100 - boxWidth / 2 - 30,
                              y * m_ScopeRate / 100 - 15, I_TouchUI[25].width, I_TouchUI[25].height, 0, 0, 0,
                              32, alpha, getOffScreen());
        TextDraw_F(TEMPchar.text, x * m_ScopeRate / 100 + RelPos.values[0],
                   y * m_ScopeRate / 100 - 8 + RelPos.values[1], 1, 9, 1, 1);
        setAlpha(255);
        return;
    } else if (type == 200) {
        int boxWidth;

        sprintf(TEMPchar.text, "|01%s %s|", ppStr.rows[330], entity->name);
        boxWidth = str_width(TEMPchar.text, 1) + 40;
        DrawUIBox24Width(&I_TouchUI[20], x * m_ScopeRate / 100 - boxWidth / 2,
                         y * m_ScopeRate / 100, boxWidth);
        DrawUIBox24Width(&I_TouchUI[30], x * m_ScopeRate / 100 - (boxWidth - 10) / 2,
                         y * m_ScopeRate / 100 + 1, entity->health * (boxWidth - 6) / entity->maximumHealth);
        DrawUIBox24Width(&I_TouchUI[38], x * m_ScopeRate / 100 - (boxWidth - 10) / 2,
                         y * m_ScopeRate / 100 + 5, (boxWidth - 5) * entity->id / entity->originalId);
        WINE_DrawImage24(&I_TouchUI[29], x * m_ScopeRate / 100 - boxWidth / 2 - 22,
                         y * m_ScopeRate / 100 - 10, I_TouchUI[29].width, I_TouchUI[29].height, 0, 0, 0, 32,
                         getOffScreen());
        TextDraw_F(TEMPchar.text, x * m_ScopeRate / 100 + RelPos.values[0],
                   y * m_ScopeRate / 100 - 8 + RelPos.values[1], 1, 9, 1, 1);
        return;
    } else {
        int alpha = entity->nameAlpha * 51;
        int boxWidth;

        setAlpha(alpha);
        sprintf(TEMPchar.text, "Lv%d %s", entity->level, entity->name);
        boxWidth = str_width(TEMPchar.text, 1) + 40;
        DrawUIBox24WidthAlpha2(&I_TouchUI[20], x * m_ScopeRate / 100 - boxWidth / 2,
                               y * m_ScopeRate / 100, boxWidth, 10, alpha, 0);
        WINE_DrawImage24alpha(&I_TouchUI[27], x * m_ScopeRate / 100 - boxWidth / 2 - 9,
                              y * m_ScopeRate / 100 - 3, I_TouchUI[27].width, I_TouchUI[27].height, 0, 0, 0,
                              32, alpha, getOffScreen());
        DrawUIBox24WidthAlpha2(&I_TouchUI[28], x * m_ScopeRate / 100 - (boxWidth - 10) / 2,
                               y * m_ScopeRate / 100 + 1,
                               entity->health * (boxWidth - 6) / entity->maximumHealth, 10, alpha, 0);
    }
    TextDraw_F(TEMPchar.text, x * m_ScopeRate / 100 + RelPos.values[0],
               y * m_ScopeRate / 100 - 8 + RelPos.values[1], 1, 9, 1, 1);
    setAlpha(255);
}
