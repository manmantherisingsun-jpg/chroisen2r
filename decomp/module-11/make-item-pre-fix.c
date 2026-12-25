#ifdef C2R_PORT
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif

#include "../include/wine-drawing.h"
/* The item file's functions that own read-only data, in retail address order:
   MakeItemPreFix (0x48334), DrawItemKind (0x491cc), Prob4StrengthenCritical (0x4b708), Prob4Strengthen
   (0x4b730), GiveMagic (0x4b854), DrawItemDescript (0x4c6c8), GetItemKindCount (0x4f9a8),
   GetCashEquipKindNumber (0x4f9c4), GetCashEquipDetailNumber (0x4fa04), getItemKindFusoinup (0x5015c),
   getSetItemEff (0x5019c), getMakeRebirthSetRequestItemCount (0x502d4), GetItemLevel (0x51fdc) and
   LoadStrenthenCoreItem (0x529dc). Retail block 0xa3134: the 34 item-group words at +0 (GiveMagic copies the
   same constant), DrawItemKind's icon table at +136, the strengthening tables at +276 and +356,
   DrawItemDescript's set tables at +0x1b4 (getSetItemEff reuses the first), then +0x1dc, +0x1e8, +0x278,
   +0x6f8, +0x6fc, +0x744, LoadStrenthenCoreItem's table at +0x76c (anchor 0x700 + 108), then
   LoadMagicCoreItem (0x52bb0) +0x780, LoadMartItem (0x53d2c) +0x790 and KeyMoveDungeon (0x54520) +0x7d0. */
#include "../include/popup.h"
#include "../include/selected-items.h"
#include "../include/file.h"

extern int FileOpen(const char *,int),WINE_RAND(int);
extern void FileClose(void);
#ifndef C2R_PORT
extern void *memcpy(void *,const void *,unsigned);
#endif
/* One candidate prefix: its id (record byte 0) and record bytes 7..9, copied
   as one block; [1] is the value range, [2] the selection weight. */
typedef struct PrefixChoice {
    unsigned char id;
    unsigned char unk_1[3];
} PrefixChoice;

/* One data/itemop.dat row: fifteen bytes. The file starts with a three-byte
   header (the row count is [1] + [2] * 256) and then walks count rows of
   fifteen bytes, the stride the loader uses. */
typedef unsigned char ItemOpRow[15];


/* MakeItemPreFix 0x48334, 296 bytes: pick a random prefix option allowed for
   the item kind's group and grade, weighted by each option's weight.
   Each row is copied whole into one fifteen-byte record and every field is
   read back from that record. */
int MakeItemPreFix(int kind,int grade,unsigned char *prefix,char *value) {
    unsigned table[34]={0,1,1,1,1,1,1,1,1,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,6,10,10,10,7,8,10,10};
    PrefixChoice choices[47];
    ItemOpRow record;
    if(FileOpen("data/itemop.dat",1)) {
        int i,count=0;
        int total=FilePoint.data[1]+FilePoint.data[2]*256;
        unsigned char *source=FilePoint.data+3;
        for(i=0;i<total;i++,source+=sizeof(ItemOpRow)) {
            memcpy(&record[0],source,sizeof record);
            unsigned group=table[kind];
            if((group==record[11]||group==record[12]||group==record[13]||group==record[14])&&grade>=record[8]) {
                choices[count].id=record[0];
                memcpy(choices[count].unk_1,record+7,3);
                count++;
            }
        }
        FileClose();
        if(count) {
            int i=0,sum=0;
            do {sum+=choices[i].unk_1[2];i++;}while(i<count);
            int random=WINE_RAND(sum-1);
            i=0;
            do {
                if(random<choices[i].unk_1[2]) {
                    *prefix=choices[i].id;
                    *value=WINE_RAND(choices[i].unk_1[1]-1)+1;
                    return 1;
                }
                random-=choices[i].unk_1[2];
                i++;
            }while(i<count);
        }
    }
    return -1;
}

#include "../include/geometry.h"
#include "../include/text.h"
#include "../include/item-banks.h"
#include "../include/language.h"
#include "../include/player.h"
#include "../include/image.h"
extern int m_scale;

#ifndef C2R_PORT
extern void *memset(void *,int,unsigned);
#endif
extern _Bool CanEquipable(int kind, int job);
extern int str_width(const void *input, int scale);
#ifndef C2R_PORT
extern int sprintf(char *,const char *,...);
#endif

extern void GetItemKindName(unsigned kind,char *out);
extern void TextDraw_F(const char *,int,int,int,int,int,int);
/* DrawItemKind 0x491cc, 372 bytes: the kind name and icon; returns the name's width. DrawItemDescript passes
   seven arguments (three on the stack); the last two are not read here, so their meaning is open. */
int DrawItemKind(Item *item,int x,int y,int font,int alignment,int unk_5,int unk_6) {
    int table[35]={0,0,0,0,0,0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,5,6,6,6,7,7,8,8,8};
    char text[256];
    memset(TEMPchar.text,0,255);
    memset(text,0,255);
    GetItemKindName(item->kind,text);
    if(CanEquipable(item->kind,Xion.record.job))sprintf(TEMPchar.text,"|01%s|",text);
    else sprintf(TEMPchar.text,"|07%s|",text);
    TextDraw_F(TEMPchar.text,x+m_scale*12,y,1,font,m_scale,alignment);
    /* Retail draws the icon in both arms; GCC hoists the RelPos/I_Default loads and merges the tails. */
    if(alignment==2){
        x=x-RelPos.values[0]-str_width(TEMPchar.text,m_scale);
        y-=RelPos.values[1];
        int height=I_Default[48].height;
        short width=I_Default[48].width;
        int offset=table[item->kind]*width/9;
        void *screen=getOffScreen();
        WINE_DrawImageFaster(&I_Default[48],x,y,(short)(width/9),height,offset,0,0,0xf81f,screen);
    } else {
        x-=RelPos.values[0];
        y-=RelPos.values[1];
        int height=I_Default[48].height;
        short width=I_Default[48].width;
        int offset=table[item->kind]*width/9;
        void *screen=getOffScreen();
        WINE_DrawImageFaster(&I_Default[48],x,y,(short)(width/9),height,offset,0,0,0xf81f,screen);
    }
    return str_width(text,m_scale);
}

/* Prob4StrengthenCritical 0x4b708, 40 bytes: chance (percent) of a critical strengthening, per kind and level. */
int Prob4StrengthenCritical(int level, int kind)
{
    unsigned char table[4][20] = {
        {25, 25, 22, 21, 20, 17, 16, 15, 12, 11, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {25, 25, 25, 22, 21, 20, 18, 17, 16, 15, 12, 9, 2, 0, 0, 0, 0, 0, 0, 0},
        {40, 40, 40, 38, 35, 32, 30, 28, 26, 23, 20, 20, 15, 5, 2, 2, 1, 0, 0, 0},
        {100, 100, 100, 100, 100, 95, 90, 85, 80, 50, 50, 40, 30, 10, 5, 3, 2, 1, 0, 0}
    };

    return table[kind][level];
}

/* Prob4Strengthen 0x4b730, 40 bytes: chance (percent) that strengthening succeeds, per kind and level. */
int Prob4Strengthen(int level, int kind)
{
    unsigned char table[4][20] = {
        {100, 80, 70, 60, 50, 40, 35, 30, 20, 10, 5, 2, 0, 0, 0, 0, 0, 0, 0, 0},
        {100, 90, 85, 80, 75, 70, 65, 60, 55, 50, 40, 25, 10, 5, 2, 0, 0, 0, 0, 0},
        {100, 100, 100, 100, 95, 90, 85, 80, 75, 70, 60, 40, 20, 10, 7, 5, 3, 2, 1, 0},
        {100, 100, 100, 100, 100, 95, 90, 85, 80, 75, 70, 60, 40, 20, 10, 7, 5, 3, 2, 0}
    };

    return table[kind][level];
}

#include "../include/file.h"
#include "../include/player.h"
#include "../include/item.h"
#define MAGIC_CATEGORIES 34
#define MAGIC_OPTIONS 60
#define MAGIC_RECORD_BYTES 15
union MagicOption {
    unsigned int encoded;
    struct {
        unsigned char number;
        unsigned char grade;
        unsigned char maximum;
        unsigned char weight;
    } fields;
};

/* File rows begin with the option copied into the weighted list. */
union MagicRecord {
    union MagicOption option;
    unsigned char bytes[MAGIC_RECORD_BYTES];
};


extern int GetItemSlotPos(const struct Item *item);
/* GiveMagic 0x4b854, 440 bytes */
/* Choose a weighted option and update the saved slot. */
void GiveMagic(struct Item *item, int field, int mode) {
    unsigned kinds[MAGIC_CATEGORIES] = {
        0,1,1,1,1,1,1,1,1,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,6,10,10,10,7,8,10,10
    };
    union MagicOption options[MAGIC_OPTIONS];
    union MagicRecord record;
    int slot, index, total, roll, count = 0;
    slot = GetItemSlotPos(item);
    if (slot >= 0 && FileOpen("data/itemop.dat", 1)) {
        unsigned char *data = FilePoint.data;
        int rows = data[1] + data[2] * 256;
        unsigned char *cursor = data + 3;
        for (index = 0; index < rows; index++, cursor += MAGIC_RECORD_BYTES) {
            unsigned category0, category1, category2, category3, grade, kind;
            memcpy(record.bytes, cursor, MAGIC_RECORD_BYTES);
            grade = cursor[1];
            category1 = cursor[5];
            category0 = cursor[4];
            category2 = cursor[6];
            category3 = cursor[7];
            kind = kinds[item->kind];
            if ((kind == category0 || kind == category1 || kind == category2 ||
                 kind == category3 || category0 == 10) && grade <= item->grade) {
                record.option.fields.grade = grade;
                options[count++] = record.option;
            }
        }
        FileClose();
        if (count) {
            total = 0;
            for (index = 0; index < count; index++)
                total += options[index].fields.weight;
            roll = WINE_RAND(total - 1);
            for (index = 0; index < count; index++) {
                unsigned weight = options[index].fields.weight;
                if (roll < (int)weight) {
                    item->options[field] = options[index].fields.number;
                    if (mode == 0)
                        item->values[field] = (WINE_RAND(options[index].fields.maximum - 1) / 5) * 2 + 1;
                    else if (mode == 1)
                        item->values[field] = (WINE_RAND(options[index].fields.maximum - 1) / 5) * 3 + 1;
                    else if (mode == 2)
                        item->values[field] = (WINE_RAND(options[index].fields.maximum - 1) / 5) * 4 + 1;
                    else {
                        unsigned maximum = options[index].fields.maximum;
                        int random = WINE_RAND(maximum - 1);
                        item->values[field] = (int)(maximum + 1) / 2 + 1 + random / 2;
                    }
                    Xion.record.items[slot].options[field] = item->options[field];
                    Xion.record.items[slot].values[field] = item->values[field];
                    break;
                }
                roll -= weight;
            }
        }
    }
}

#include "../include/primitive.h"
#include "../include/geometry.h"
#include "../include/graphics-globals.h"
#include "../include/default-images.h"
#include "../include/image.h"
#include "../include/item.h"
#include "../include/file.h"
#include "../include/menu-state.h"
#include "../include/player.h"
#include "../include/text.h"

enum {
    GOLD_ITEM = 50,
    SET_PIECES = 5,         /* equipment slots that make up a set */
    NO_SET = 255,
    EMPTY_SLOT = 255,
    SET_BONUS_PIECES = 3,   /* the first set bonus needs three pieces */
    COLOR_KEY = 0xf81f
};

extern FileAllocation pSetItem;   /* set bonus table: three (option, value) pairs per set */

extern int GetItemDescriptLine(Item *, int, int, int);
extern int GetItemNameLineCount(Item *, int, int, int);
extern int GetMagicGiveCount(Item *);
extern int GetCellPrice(int);
extern int GetMenuStateVal(int);
extern int DrawItemName(Item *, int, int, int, int, int, int, int, int);
extern void DrawItemFirstOption(Item *, int, int, int);
extern void DrawUIBox24(Image24 *, int, int, int, int, int);
extern void DrawUIBox24Tab(Image24 *, int, int, int, int, int);
extern void SetTouchAreaNewEx(int, int, int, int, int, int);
extern void getItemOptionval(int, char *, int, int, int);
extern void TextDraw_F(const char *, int, int, int, int, int, int);
extern int TextDrawSentence(const char *, int, int, int, int, int, int, int, int, int, int, int);





#ifndef C2R_PORT
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
#endif

/* One magic-option line of the item popup; advances the caller's line position. Static and called once, so GCC
   inlines it into DrawItemDescript and retail has no symbol for it: the name is descriptive, not recovered. */
static void DrawMagicGiveLine(Item *item, int index, int x, int *lineY, int lineHeight)
{
    if (item->options[index] == 0) {
        WINE_DrawImage24(&I_Default24[73], x + m_scale, *lineY + m_scale * 3, m_scale * 13, m_scale * 13, 0, 0, 0,
                         32, getOffScreen());
        TextDraw_F(ppStr.rows[346], x + m_scale * 14 + RelPos.values[0], *lineY + m_scale * 3 + RelPos.values[1],
                   13, 17, m_scale, 0);
    } else {
        WINE_DrawImage24(&I_Default24[73], x + m_scale, *lineY + m_scale * 3, m_scale * 13, m_scale * 13,
                         m_scale * 26, 0, 0, 32, getOffScreen());
        getItemOptionval(4, TEMPchar.text, item->options[index], item->values[index], 1);
        TextDraw_F(TEMPchar.text, x + m_scale * 14 + RelPos.values[0], *lineY + m_scale * 3 + RelPos.values[1],
                   13, 17, m_scale, 0);
    }
    *lineY += lineHeight;
}

/* DrawItemDescript 0x4c6c8, 4516 bytes */
void DrawItemDescript(Item *item, int x, int y, int mode, int priceMode)
{
    int lineHeight = m_scale * 14;
    int setSlots[SET_PIECES] = { 1, 3, 4, 6, 7 };
    int setFrames[SET_PIECES] = { 5, 0, 1, 2, 3 };
    char text[256];
    int width = m_scale * 133;
    int lines = GetItemDescriptLine(item, width, mode, priceMode);
    int maxX = ScreenSize.values[0] - 80;   /* popups keep 80 pixels clear of the right edge */
    int row;
    int count;
    int magic;
    int lineY;
    int owned;
    int slot;
    int cell;
    int i;
    int kindWidth;

    if (item == 0)
        return;

    if (item->kind == GOLD_ITEM) {
        sprintf(TEMPchar.text, "|03%d Gold|", item->price);
        TextDraw_F(TEMPchar.text, x + m_scale * 2 + RelPos.values[0], y + lineHeight + m_scale * 3 + RelPos.values[1], 1, 17,
                   m_scale, 0);
        switch (item->grade) {
        case 0:
            strcpy(TEMPchar.text, ppStr.rows[341]);
            break;
        case 1:
            strcpy(TEMPchar.text, ppStr.rows[342]);
            break;
        case 2:
            strcpy(TEMPchar.text, ppStr.rows[343]);
            break;
        case 3:
            strcpy(TEMPchar.text, ppStr.rows[344]);
            break;
        case 4:
            strcpy(TEMPchar.text, ppStr.rows[345]);
            break;
        }
        TextDraw_F(TEMPchar.text, x + m_scale * 2 + RelPos.values[0],
                   y + lineHeight + lineHeight + m_scale * 3 + RelPos.values[1], 1, 17, m_scale, 0);
    } else if (item->kind >= 1 && item->kind <= 31) {
        if (mode == 0) {
            if (y + lineHeight * lines + m_scale * 10 > ScreenSize.values[1])
                y = ScreenSize.values[1] - lineHeight * lines - m_scale * 10 - 50;
            if (x + width > maxX)
                x -= width;
            count = 3;
            if (item->prefix != 0)
                count = 5;
            if (item->stats.values[ITEM_STAT_BONUS_KIND] != 0)
                count++;
            if (priceMode != 0)
                count++;
            if (item->flags != NO_SET)
                count += 2;
            magic = GetMagicGiveCount(item);
            DrawUIBox24(&I_Default24[23], x, y, width,
                        lineHeight * (count + magic + GetItemNameLineCount(item, width, 0, 2)) + m_scale * 5, 2);
            WINE_DrawImageFaster(&I_Default[3], x + width - m_scale * 45, y + m_scale * 3, I_Default[3].width,
                                 I_Default[3].height / 3, 0, 0, 0, ClearVal, getOffScreen());
            SetTouchAreaNewEx(x + m_scale * 98, y, 40, 15, m_scale * 3, 0);
            DrawItemKind(item, x + RelPos.values[0] + 2, y + RelPos.values[1] + m_scale * 3, 10, 0, 0, 0);
            row = DrawItemName(item, x + RelPos.values[0] + 2, y + RelPos.values[1] + lineHeight + m_scale * 3, width, 17, 0,
                               0, lineHeight, 2);
            row++;
            if (priceMode == 1) {
                sprintf(TEMPchar.text, "|03%d Gold|", item->price);
                TextDraw_F(TEMPchar.text, x + m_scale * 2 + RelPos.values[0],
                           y + lineHeight * row + m_scale * 3 + RelPos.values[1], 1, 17, m_scale, 0);
                row++;
            } else if (priceMode == 2) {
                sprintf(TEMPchar.text, "|03%d Gold|", GetCellPrice(item->price));
                TextDraw_F(TEMPchar.text, x + m_scale * 2 + RelPos.values[0],
                           y + lineHeight * row + m_scale * 3 + RelPos.values[1], 1, 17, m_scale, 0);
                row++;
            }
            DrawItemFirstOption(item, x + m_scale * 2, y + lineHeight * row + m_scale * 3, 0);
            row++;
            if (item->prefix != 0) {
                getItemOptionval(5, TEMPchar.text, item->prefix, item->prefixValue, 0);
                TextDraw_F(TEMPchar.text, x + m_scale * 2 + RelPos.values[0],
                           y + lineHeight * row + m_scale * 3 + RelPos.values[1], 15, 17, m_scale, 0);
                row++;
            }
            if (item->stats.values[ITEM_STAT_BONUS_KIND] != 0) {
                getItemOptionval(5, TEMPchar.text, item->stats.values[ITEM_STAT_BONUS_KIND], item->stats.values[ITEM_STAT_BONUS_VALUE], 0);
                TextDraw_F(TEMPchar.text, x + m_scale * 2 + RelPos.values[0],
                           y + lineHeight * row + m_scale * 3 + RelPos.values[1], 15, 17, m_scale, 0);
                row++;
            }
            lineY = y + row * lineHeight;
            for (i = 0; i < GetMagicGiveCount(item); i++) {
                DrawMagicGiveLine(item, i, x, &lineY, lineHeight);
                row++;
            }
            if (item->flags == NO_SET)
                return;
            WINE_DrawImage24Fastest(&I_Default24[91], x + m_scale * 2, y + lineHeight * row + m_scale * 5, getOffScreen());
            owned = 0;
            for (i = 0; i < SET_PIECES; i++) {
                slot = Xion.record.equipment[setSlots[i]];
                if (slot != EMPTY_SLOT && item->flags == Xion.record.items[slot].flags) {
                    WINE_DrawImageFaster(&I_Default[48], x + m_scale * 30 + i * 16 * m_scale, y + lineHeight * row + m_scale * 3,
                                         I_Default[48].width / 9, I_Default[48].height, I_Default[48].width * setFrames[i] / 9,
                                         0, 0, COLOR_KEY, getOffScreen());
                    owned++;
                } else {
                    WINE_DrawImageColor(&I_Default[48], x + m_scale * 30 + i * 16 * m_scale, y + lineHeight * row + m_scale * 3,
                                        I_Default[48].width / 9, I_Default[48].height, I_Default[48].width * setFrames[i] / 9,
                                        0, 0, 255, 32, 32, 32, 16, COLOR_KEY, getOffScreen());
                }
            }
            if (owned >= SET_BONUS_PIECES) {
                getItemOptionval(4, TEMPchar.text, pSetItem.data[(item->flags * 3 + (owned - SET_BONUS_PIECES)) * 2],
                                 pSetItem.data[(item->flags * 3 + (owned - SET_BONUS_PIECES)) * 2 + 1], 0);
                TextDraw_F(TEMPchar.text, x + m_scale * 2 + RelPos.values[0],
                           y + lineHeight * (row + 1) + m_scale * 3 + RelPos.values[1], 1, 17, m_scale, 0);
            } else {
                getItemOptionval(4, TEMPchar.text, pSetItem.data[item->flags * 6], pSetItem.data[item->flags * 6 + 1], 0);
                TextDraw_F(TEMPchar.text, x + m_scale * 2 + RelPos.values[0],
                           y + lineHeight * (row + 1) + m_scale * 3 + RelPos.values[1], 16, 17, m_scale, 0);
            }
        } else {
            count = 1;
            if (item->prefix != 0)
                count = 2;
            if (item->stats.values[ITEM_STAT_BONUS_KIND] != 0)
                count++;
            if (item->flags != NO_SET)
                count += 2;
            if (count + GetMagicGiveCount(item) > 6)
                lineHeight = m_scale * 13;
            kindWidth = DrawItemKind(item, x + RelPos.values[0] + m_scale * 215, y + RelPos.values[1] + lineHeight + m_scale * 3,
                                     17, 2, 0, 0);
            DrawItemName(item, x + RelPos.values[0], y + RelPos.values[1] + lineHeight + m_scale * 3, 440 - kindWidth, 17, 0, 0, 0, 3);
            DrawItemFirstOption(item, x, y + lineHeight * 2 + m_scale * 3, 0);
            cell = 1;
            if (item->prefix != 0) {
                getItemOptionval(5, TEMPchar.text, item->prefix, item->prefixValue, 0);
                TextDraw_F(TEMPchar.text, x + m_scale * 3 + (cell & 1) * 112 * m_scale + RelPos.values[0],
                           y + lineHeight * ((cell >> 1) + 2) + m_scale * 3 + RelPos.values[1], 15, 17, m_scale, 0);
                cell++;
            }
            if (item->stats.values[ITEM_STAT_BONUS_KIND] != 0) {
                getItemOptionval(5, TEMPchar.text, item->stats.values[ITEM_STAT_BONUS_KIND], item->stats.values[ITEM_STAT_BONUS_VALUE], 0);
                TextDraw_F(TEMPchar.text, x + m_scale * 3 + (cell & 1) * 112 * m_scale + RelPos.values[0],
                           y + lineHeight * ((cell >> 1) + 2) + m_scale * 3 + RelPos.values[1], 15, 17, m_scale, 0);
                cell++;
            }
            for (i = 0; i < GetMagicGiveCount(item); i++) {
                if (item->options[i] == 0) {
                    WINE_DrawImage24(&I_Default24[73], x + m_scale * 2 + (cell & 1) * 115 * m_scale,
                                     y + lineHeight * ((cell >> 1) + 2) + m_scale * 3, I_Default24[73].width / 4,
                                     I_Default24[73].height, 0, 0, 0, 32, getOffScreen());
                    TextDraw_F(ppStr.rows[346], x + m_scale * 13 + (cell & 1) * 115 * m_scale + RelPos.values[0],
                               y + lineHeight * ((cell >> 1) + 2) + m_scale * 3 + RelPos.values[1], 13, 17, m_scale, 0);
                } else {
                    WINE_DrawImage24(&I_Default24[73], x + m_scale * 2 + (cell & 1) * 115 * m_scale,
                                     y + lineHeight * ((cell >> 1) + 2) + m_scale * 3, m_scale * 13, m_scale * 13,
                                     m_scale * 26, 0, 0, 32, getOffScreen());
                    getItemOptionval(4, TEMPchar.text, item->options[i], item->values[i], 0);
                    TextDraw_F(TEMPchar.text, x + m_scale * 13 + (cell & 1) * 115 * m_scale + RelPos.values[0],
                               y + lineHeight * ((cell >> 1) + 2) + m_scale * 3 + RelPos.values[1], 13, 17, m_scale, 0);
                }
                cell++;
            }
            if (cell & 1)
                cell++;
            if (item->flags == NO_SET || mode == 2)
                return;
            WINE_DrawImage24Fastest(&I_Default24[91], x + m_scale * 2 + (cell & 1) * 112 * m_scale,
                                    y + lineHeight * ((cell >> 1) + 2) + m_scale * 5, getOffScreen());
            owned = 0;
            for (i = 0; i < SET_PIECES; i++) {
                slot = Xion.record.equipment[setSlots[i]];
                if (slot != EMPTY_SLOT && item->flags == Xion.record.items[slot].flags) {
                    WINE_DrawImageFaster(&I_Default[48], x + m_scale * 27 + (cell & 1) * 112 * m_scale + i * 16 * m_scale,
                                         y + lineHeight * ((cell >> 1) + 2) + m_scale * 3, I_Default[48].width / 9,
                                         I_Default[48].height, I_Default[48].width * setFrames[i] / 9, 0, 0, COLOR_KEY,
                                         getOffScreen());
                    owned++;
                } else {
                    WINE_DrawImageColor(&I_Default[48], x + m_scale * 27 + (cell & 1) * 112 * m_scale + i * 16 * m_scale,
                                        y + lineHeight * ((cell >> 1) + 2) + m_scale * 3, I_Default[48].width / 9,
                                        I_Default[48].height, I_Default[48].width * setFrames[i] / 9, 0, 0, 255, 32, 32, 32, 16,
                                        COLOR_KEY, getOffScreen());
                }
            }
            cell++;
            if (owned >= SET_BONUS_PIECES) {
                getItemOptionval(4, TEMPchar.text, pSetItem.data[(item->flags * 3 + (owned - SET_BONUS_PIECES)) * 2],
                                 pSetItem.data[(item->flags * 3 + (owned - SET_BONUS_PIECES)) * 2 + 1], 0);
                TextDraw_F(TEMPchar.text, x + m_scale * 15 + (cell & 1) * 215 * m_scale + RelPos.values[0],
                           y + lineHeight * ((cell >> 1) + 2) + m_scale * 3 + RelPos.values[1], 1, 17, m_scale, 2);
            } else {
                getItemOptionval(4, TEMPchar.text, pSetItem.data[item->flags * 6], pSetItem.data[item->flags * 6 + 1], 0);
                TextDraw_F(TEMPchar.text, x + m_scale * 15 + (cell & 1) * 215 * m_scale + RelPos.values[0],
                           y + lineHeight * ((cell >> 1) + 2) + m_scale * 3 + RelPos.values[1], 16, 17, m_scale, 2);
            }
        }
    } else if (item->kind >= 32 && item->kind <= 34) {
        if (mode == 0) {
            if (lines * lineHeight + y + m_scale * 10 > ScreenSize.values[1])
                y = ScreenSize.values[1] - lineHeight * lines - m_scale * 10;
            if (x + width > maxX)
                x -= width;
            DrawUIBox24Tab(&I_Default24[23], x, y, width, lineHeight * lines + m_scale * 6, 0);
            WINE_DrawImageFaster(&I_Default[3], x + width - m_scale * 45, y + m_scale * 3, I_Default[3].width,
                                 I_Default[3].height / 3, 0, 0, 0, ClearVal, getOffScreen());
            SetTouchAreaNewEx(x + m_scale * 98, y, 40, 15, m_scale * 3, 0);
            if (DrawItemName(item, x + RelPos.values[0] + 5, y + RelPos.values[1] + m_scale * 3, width - m_scale * 28, 17, 0, 0,
                             0, 0) > width - m_scale * 28)
                row = 2;
            else
                row = 1;
            if (priceMode == 1) {
                sprintf(TEMPchar.text, "|03%d Gold|", item->price);
                TextDraw_F(TEMPchar.text, x + 5 + RelPos.values[0], y + lineHeight * row + m_scale * 3 + RelPos.values[1], 1,
                           17, m_scale, 0);
                row++;
            } else if (priceMode == 2) {
                sprintf(TEMPchar.text, "|03%d Gold|", (item->signedPrice + 3) / 4);
                TextDraw_F(TEMPchar.text, x + 5 + RelPos.values[0], y + lineHeight * row + m_scale * 3 + RelPos.values[1], 1,
                           17, m_scale, 0);
                row++;
            }
            TextDrawSentence(item->description, x + RelPos.values[0] + 5, y + RelPos.values[1] + lineHeight * row + m_scale * 3,
                             width - m_scale * 8, lineHeight, 0xffff, COLOR_KEY, 0, 255, 0, m_scale, 0);
        } else {
            DrawItemName(item, x + RelPos.values[0], y + RelPos.values[1] + lineHeight + m_scale * 5, 999, 17, 0, 0, 0, 0);
            if (GetMenuStateVal(1) != 6 && item->stats.values[ITEM_STAT_DURATION] != 0) {
                getItemOptionval(0, TEMPchar.text, item->stats.values[ITEM_STAT_PRIMARY], item->stats.values[ITEM_STAT_SECONDARY], 0);
                sprintf(text, "%s(%d%s)", TEMPchar.text, item->stats.values[ITEM_STAT_DURATION], ppStr1.rows[426]);
                TextDraw_F(text, x + m_scale * 2 + RelPos.values[0], y + RelPos.values[1] + lineHeight * 2 + m_scale * 5, 2, 17,
                           m_scale, 0);
                TextDrawSentence(item->description, x + RelPos.values[0], y + RelPos.values[1] + lineHeight * 3 + m_scale * 7,
                                 m_scale * 220, m_scale * 15, 0xffff, COLOR_KEY, 0, 255, 0, m_scale, 0);
            } else {
                TextDrawSentence(item->description, x + RelPos.values[0], y + RelPos.values[1] + lineHeight * 2 + m_scale * 7,
                                 m_scale * 220, m_scale * 15, 0xffff, COLOR_KEY, 0, 255, 0, m_scale, 0);
            }
        }
    }
}

/* GetItemKindCount 0x4f9a8, 28 bytes: stack size of the consumable kinds 26..34 (136 otherwise). */
int GetItemKindCount(int kind)
{
    static const unsigned char counts[9] = {247, 129, 129, 129, 117, 247, 136, 225, 55};

    if ((unsigned)(kind - 26) > 8) return 136;
    return counts[kind - 26];
}

/* GetCashEquipKindNumber 0x4f9c4, 64 bytes: item kind of a cash equipment slot, per job group. */
int GetCashEquipKindNumber(int job, int slot)
{
    int table[4][9] = {
        {1, 2, 3, 15, 19, 23, 26, 31, -1},
        {4, 5, 6, 16, 20, 24, 26, 31, 25},
        {7, 8, 9, 14, 18, 22, 26, 31, -1},
        {10, 11, 12, 13, 17, 21, 26, 31, -1}
    };

    if ((unsigned)slot > 8 || (unsigned)job > 11) return -1;
    return table[job / 3][slot];
}

/* GetCashEquipDetailNumber 0x4fa04, 84 bytes: item number of a cash equipment slot and detail row. */
int GetCashEquipDetailNumber(int job, int slot, int detail)
{
    int table[4][8][9] = {
        {
            {83, 83, 83, 83, 83, 83, 83, 83, -1},
            {84, 84, 84, 84, 84, 84, 84, 84, -1},
            {85, 85, 85, 85, 85, 85, 85, 85, -1},
            {81, 81, 81, 81, 81, 81, 97, 97, -1},
            {82, 82, 82, 82, 82, 82, 98, 98, -1},
            {86, 86, 86, 86, 86, 86, 103, 103, -1},
            {114, 114, 114, 114, 114, 114, 158, 158, -1},
            {115, 115, 115, 115, 115, 115, 162, 162, -1}
        },
        {
            {83, 83, 83, 83, 83, 83, 86, 86, 83},
            {84, 84, 84, 84, 84, 84, 87, 87, 84},
            {85, 85, 85, 85, 85, 85, 88, 88, 85},
            {81, 81, 81, 81, 81, 81, 95, 95, 81},
            {82, 82, 82, 82, 82, 82, 96, 96, 82},
            {86, 86, 86, 86, 86, 86, 104, 104, 86},
            {114, 114, 114, 114, 114, 114, 159, 159, 114},
            {115, 115, 115, 115, 115, 115, 163, 163, 115}
        },
        {
            {83, 83, 83, 83, 83, 83, 89, 89, -1},
            {84, 84, 84, 84, 84, 84, 90, 90, -1},
            {85, 85, 85, 85, 85, 85, 91, 91, -1},
            {81, 81, 81, 81, 81, 81, 77, 81, -1},
            {82, 82, 82, 82, 82, 82, 78, 82, -1},
            {86, 86, 86, 86, 86, 86, 102, 102, -1},
            {114, 114, 114, 114, 114, 114, 156, 156, -1},
            {115, 115, 115, 115, 115, 115, 160, 160, -1}
        },
        {
            {83, 83, 83, 83, 83, 83, 92, 92, -1},
            {84, 84, 84, 84, 84, 84, 93, 93, -1},
            {85, 85, 85, 85, 85, 85, 94, 94, -1},
            {81, 81, 81, 81, 81, 81, 99, 99, -1},
            {82, 82, 82, 82, 82, 82, 100, 100, -1},
            {86, 86, 86, 86, 86, 86, 101, 101, -1},
            {114, 114, 114, 114, 114, 114, 157, 157, -1},
            {115, 115, 115, 115, 115, 115, 161, 161, -1}
        }
    };

    if ((unsigned)detail > 7) return -1;
    return table[job / 3][detail][slot];
}

/* getItemKindFusoinup 0x5015c, 32 bytes: material kind produced by fusing two grades. */
int getItemKindFusoinup(int first, int second)
{
    static const unsigned char kinds[3] = {184, 185, 186};
    int index = (first + second) / 2 - 1;

    if ((unsigned)index > 2) return 187;
    return kinds[index];
}

/* getSetItemEff 0x5019c, 204 bytes */
int getSetItemEff(int *kind, int *value) {
    int slots[5] = {1, 3, 4, 6, 7};
    int first;
    int other;
    int count;
    int set;
    for (first = 0; first < 5; first++) {
        int index = Xion.record.equipment[slots[first]];
        if (index == 255) continue;
        set = Xion.record.items[index].flags;
        if (set == 255) continue;
        count = 0;
        for (other = 0; other < 5; other++) {
            index = Xion.record.equipment[slots[other]];
            if (index != 255 && Xion.record.items[index].flags != 255) {
                count += set == Xion.record.items[index].flags;
            }
        }
        if (count > 2) {
            int offset = (set * 3 + (count - 3)) * 2;
            *kind = pSetItem.data[offset];
            *value = pSetItem.data[offset + 1];
            return count;
        }
    }
    return -1;
}

/* getMakeRebirthSetRequestItemCount 0x502d4, 44 bytes */
int getMakeRebirthSetRequestItemCount(int kind, int index)
{
    int table[2][9] = {
        {50, 50, 50, 30, 20, 20, 20, 40, 20},
        {50, 50, 50, 30, 20, 20, 20, 40, 20}
    };

    return table[kind][index];
}

extern int FileOpenItemKind(int kind);
extern int FileOpenItemKind1(int), GetIdleSlotNum(void);
#ifndef C2R_PORT
extern int abs(int);
#endif
extern void SetItemDataSeparate(void *, const void *, int);

/* GetItemLevel 0x51fdc, 700 bytes: create an item of `kind` and `grade` in a free inventory slot, taking the
   file row whose level is closest to `level` (ties broken at random), its translated name and description,
   a random strengthening level and a prefix. Returns the slot, or -1. */
int GetItemLevel(int kind, int level, int grade)
{
    int chances[10] = {300, 400, 100, 100, 70, 15, 7, 4, 3, 1};   /* per mille, by strengthening level */
    int offset = 0;
    int headerCount;
    int length;
    int slot;
    int count;
    int best;
    int bestRow;
    int distance;
    int value;
    int columns;
    int stride;
    int contentBase;
    int consumed;
    int field;
    int roll;
    int luck;
    int i;
    unsigned char *record;
    unsigned char *data;
    unsigned char *text;
    int rowKind;
    int rowGrade;

    if (!FileOpenItemKind(kind)) return -1;
    if (level < 1) level = 1;
    slot = GetIdleSlotNum();
    bestRow = 9999;
    best = 10000;
    count = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
    offset = count * 4 + 1;
    Xion.record.items[slot].kind = 0;
    for (i = 0; i < count; i++) {
        if (i != 0) offset += FilePoint.data[i * 4 - 1];
        record = FilePoint.data + offset;
        rowKind = record[0];
        value = record[1] + record[2] * 256;
        rowGrade = record[3];
        if (rowKind == kind && rowGrade == grade) {
            if (value <= 350) {
                distance = abs(value - level);
                if (best >= distance && (best != distance || WINE_RAND(1) != 0)) {
                    SetItemDataSeparate(&Xion.record.items[slot], record, 0);
                    bestRow = i;
                    best = distance;
                }
            }
        }
    }
    FileClose();
    if (nLanguage != 0) {
        FileOpenItemKind1(kind);
        data = FilePoint.data;
        memcpy(&headerCount, data, 4);
        columns = data[4];
        stride = (columns + 1) * 4;
        contentBase = headerCount * stride + 5;
        consumed = 0;
        for (field = 0; field < columns; field++) {
            memcpy(&length, data + 9 + bestRow * stride + field * 4, 4);
            memcpy(&offset, data + bestRow * stride + 5, 4);
            offset = contentBase + offset + consumed;
            text = data + offset;
            if (field == 0) {
                memset(Xion.record.items[slot].name, 0, sizeof(Xion.record.items[slot].name));
                memcpy(Xion.record.items[slot].name, text, length);
            }
            else if (field == 1) {
                /* Shipped bug: the description goes to items[i], i left over from the row scan. */
                memset(Xion.record.items[i].description, 0, sizeof(Xion.record.items[i].description));
                memcpy(Xion.record.items[i].description, text, length);
            }
            consumed += length;
        }
        FileClose();
    }
    if (Xion.record.items[slot].kind == 0) return -1;
    Xion.record.items[slot].strengthen = 0;
    roll = WINE_RAND(1000);
    luck = Xion.record.baseStats[4];
    for (i = 9; i >= 0; i--) {
        if (roll < (luck + 1000) * chances[i] / 1000) {
            Xion.record.items[slot].strengthen = i;
            break;
        }
        roll -= (luck + 1000) * chances[i] / 1000;
    }
    Xion.record.items[slot].options[0] = 0;
    Xion.record.items[slot].options[1] = 0;
    Xion.record.items[slot].options[2] = 0;
    Xion.record.items[slot].values[0] = 0;
    Xion.record.items[slot].values[1] = 0;
    Xion.record.items[slot].values[2] = 0;
    Xion.record.items[slot].prefix = 0;
    Xion.record.items[slot].prefixValue = 0;
    MakeItemPreFix(Xion.record.items[slot].kind, Xion.record.items[slot].grade, &Xion.record.items[slot].prefix,
                   (char *)&Xion.record.items[slot].prefixValue);
    return slot;
}

/* LoadStrenthenCoreItem 0x529dc, 468 bytes: fixed upgrade items plus translated text. */
void LoadStrenthenCoreItem(void) {
    int selected[5] = {180, 181, 182, 183, 188};
    unsigned char *data;
    int i;
    int j;
    int offset;
    int base;
    int firstOffset;
    int headerCount;
    int length;
    int columns;
    int stride;
    int consumed;
    FileOpen("data/item8.dat", 1);
    firstOffset = ((FilePoint.data[1] + FilePoint.data[2] * 256) >> 2) * 4 + 1;
    for (i = 0; i < 5; i++) {
        offset = firstOffset;
        for (j = 0; j <= selected[i]; j++) {
            if (j > 0)
                offset += FilePoint.data[j * 4 - 1];
        }
        SetItemDataSeparate(&SelectItem.records[i], FilePoint.data + offset, 0);
    }
    FileClose();
    if (nLanguage == 0)
        return;
    headerCount = 0;
    if (nLanguage == 1)
        FileOpen("data/ko/item8.dat", 1);
    else if (nLanguage == 2)
        FileOpen("data/jp/item8.dat", 1);
    else if (nLanguage == 4)
        FileOpen("data/ch1/item8.dat", 1);
    else if (nLanguage == 5)
        FileOpen("data/ch2/item8.dat", 1);
    else if (nLanguage == 3)
        FileOpen("data/tha/item8.dat", 1);
    data = FilePoint.data;
    memcpy(&headerCount, data, 4);
    columns = data[4];
    stride = (columns + 1) * 4;
    base = stride * headerCount + 5;
    for (i = 0; i < 5; i++) {
        consumed = 0;
        for (j = 0; j < columns; j++) {
            memcpy(&length, data + stride * selected[i] + 9 + j * 4, 4);
            memcpy(&offset, data + stride * selected[i] + 5, 4);
            offset = base + offset + consumed;
            if (j == 0) {
                memset(SelectItem.records[i].name, 0, 40);
                if (length >= 40)
                    strcpy(SelectItem.records[i].name, "Item NameLen Over");
                else
                    memcpy(SelectItem.records[i].name, data + offset, length);
            } else if (j == 1) {
                memset(SelectItem.records[i].description, 0, 200);
                if (length >= 200)
                    strcpy(SelectItem.records[i].description, "Item Descriptlen Over");
                else
                    memcpy(SelectItem.records[i].description, data + offset, length);
            }
            consumed += length;
        }
    }
    FileClose();
}

/* LoadMagicCoreItem 0x52bb0, 480 bytes */
void LoadMagicCoreItem(void) {
    int selected[4] = {184, 185, 186, 187};
    int scanBase;
    int scanTotal;
    int offset;
    int count;
    int headerCount;
    int length;
    int i;
    int field;
    int columns;
    int stride;
    int contentBase;
    unsigned char *data;
    FileOpen("data/item8.dat", 1);
    count = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
    scanBase = count * 4 + 1;
    for (i = 0; i < (int)(sizeof(selected) / sizeof(selected[0])); i++) {
        int j;
        int selectedRow = selected[i];
        /* Shipped quirk: the cumulative row scan below is retained in the
         * original although selection uses the row offset table; its result
         * only reaches `offset`, which the translation pass overwrites. */
        scanTotal = scanBase;
        for (j = 0; j <= selectedRow; j++) {
            if (j > 0) {
                scanTotal += FilePoint.data[j * 4 - 1];
            }
        }
        offset = scanTotal;
        SetItemDataSeparate(&SelectItem.records[i],
                            FilePoint.data + (FilePoint.data[selectedRow * 4 + 1]
                                              + FilePoint.data[selectedRow * 4 + 2] * 256), 0);
    }
    FileClose();
    if (nLanguage == 0) {
        return;
    }
    headerCount = 0;
    if (nLanguage == 1) {
        FileOpen("data/ko/item8.dat", 1);
    } else if (nLanguage == 2) {
        FileOpen("data/jp/item8.dat", 1);
    } else if (nLanguage == 4) {
        FileOpen("data/ch1/item8.dat", 1);
    } else if (nLanguage == 5) {
        FileOpen("data/ch2/item8.dat", 1);
    } else if (nLanguage == 3) {
        FileOpen("data/tha/item8.dat", 1);
    }
    data = FilePoint.data;
    memcpy(&headerCount, data, 4);
    columns = data[4];
    stride = (columns + 1) * 4;
    contentBase = stride * headerCount + 5;
    /* Translated pass: every selected row carries its own name and
     * description field; over-long fields keep the shipped error text. */
    for (i = 0; i < (int)(sizeof(selected) / sizeof(selected[0])); i++) {
        int consumed = 0;
        for (field = 0; field < columns; field++) {
            int row = stride * selected[i];
            int source;
            memcpy(&length, data + row + 9 + field * 4, 4);
            memcpy(&offset, data + row + 5, 4);
            source = contentBase + offset + consumed;
            offset = source;
            if (field == 0) {
                memset(SelectItem.records[i].name, 0, sizeof(SelectItem.records[i].name));
                if (length > 39) {
                    strcpy(SelectItem.records[i].name, "Item NameLen Over");
                } else {
                    memcpy(SelectItem.records[i].name, data + source, length);
                }
            } else if (field == 1) {
                memset(SelectItem.records[i].description, 0, sizeof(SelectItem.records[i].description));
                if (length > 199) {
                    strcpy(SelectItem.records[i].description, "Item Descriptlen Over");
                } else {
                    memcpy(SelectItem.records[i].description, data + source, length);
                }
            }
            consumed += length;
        }
    }
    FileClose();
}

/* ---- LoadMartItem 0x53d2c */
extern int SetItCount();
static const int martKinds[16] = {0, -1, -1, -1, 1, -1, -1, -1, 4, -1, -1, -1, 2, 3, 5, 6};
/* Returns how many matching records were seen (the page count source): retail loads seen (sp+32) into r0
   before the stack-guard check. */
static int *GetMartFiles(int martFiles[4][4], int row)
{
    return martFiles[row];
}

int LoadMartItem(int kind, int row, int page, int minLevel, int maxLevel)
{
    int offset = 0;
    int headerCount;
    int length;
    int martFiles[4][4] = {{0, -1, -1, -1}, {1, -1, -1, -1}, {4, -1, -1, -1}, {2, 3, 5, 6}};
    int found[25];
    Item item;
    int skip;
    int seen = 0;
    int file;
    int *files;
    int total;
    int stride;
    int contentBase;
    int columns;
    int i;
    int count;
    int j;
    int k;
    int field;
    int consumed;
    char *path;
    unsigned char *data;
    unsigned char *record;
    Item *slot;
    int entry;

    if (maxLevel > 100 && kind == 3) {
        maxLevel = 100;
        minLevel = 75;
    }
    memset(&MartItem, 0, sizeof(MartItem));
    if (kind == 3) {
        skip = page * 5;
        files = GetMartFiles(martFiles, row);
        count = 0;
        for (j = 0; j < 4; j++) {
            file = files[j];
            if (file < 0)
                continue;
            path = TEMPchar.text;
            sprintf(path, "data/item%d.dat", file);
            FileOpen(path, 1);
            for (k = 0; k < sizeof(found) / sizeof(found[0]); k++)
                found[k] = 9999;
            total = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
            offset = total * 4 + 1;
            for (i = 0; i < total; i++) {
                if (i != 0)
                    offset += FilePoint.data[i * 4 - 1];
                record = FilePoint.data + offset;
                item.kind = record[0];
                item.level = record[1] + record[2] * 256;
                item.grade = record[3];
                SetItCount(&item, 1);
                if (item.kind != 0 && item.grade == 1 && item.level >= minLevel && item.level <= maxLevel &&
                    skip <= seen++ && count < 25) {
                    found[count] = i;
                    SetItemDataSeparate(&MartItem.records[count], record, 2);
                    MartItem.records[count].prefix = 0;
                    MartItem.records[count].prefixValue = 0;
                    count++;
                }
            }
            FileClose();
            if (nLanguage == 0)
                continue;
            if (nLanguage == 1)
                sprintf(path, "data/ko/item%d.dat", file);
            else if (nLanguage == 2)
                sprintf(path, "data/jp/item%d.dat", file);
            else if (nLanguage == 4)
                sprintf(path, "data/ch1/item%d.dat", file);
            else if (nLanguage == 5)
                sprintf(path, "data/ch2/item%d.dat", file);
            else if (nLanguage == 3)
                sprintf(path, "data/tha/item%d.dat", martFiles[row][j]);
            if (FileOpen(path, 1) == 0)
                continue;
            data = FilePoint.data;
            memcpy(&headerCount, data, 4);
            stride = (data[4] + 1) * 4;
            contentBase = stride * headerCount + 5;
            for (k = 0; k < 25; k++) {
                if (found[k] == 9999)
                    continue;
                memcpy(&length, data + stride * found[k] + 9, 4);
                memcpy(&offset, data + stride * found[k] + 5, 4);
                offset = contentBase + offset;
                memset(MartItem.records[k].name, 0, sizeof(MartItem.records[k].name));
                memcpy(MartItem.records[k].name, data + offset, length);
            }
            FileClose();
        }
    } else if (kind == 5) {
        memset(&MartItem, 0, sizeof(MartItem));
        /* The kind-5 shop lists levels up to 20. Retail compares the promoted level signed (`cmp r3,#20; bgt`);
           a literal `item.level < 21` is narrowed to an unsigned short compare (`bhi`). */
        maxLevel = 20;
        FileOpen("data/item7.dat", 1);
        for (k = 0; k < sizeof(found) / sizeof(found[0]); k++)
            found[k] = 9999;
        count = 0;
        total = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
        offset = total * 4 + 1;
        skip = page * 5;
        for (i = 0; i < total; i++) {
            if (i != 0)
                offset += FilePoint.data[i * 4 - 1];
            record = FilePoint.data + offset;
            item.kind = record[0];
            item.level = record[1] + record[2] * 256;
            item.grade = record[3];
            if (item.kind != 0 && item.grade < 4 && item.level <= maxLevel) {
                slot = &MartItem.records[count];
                memset(slot, 0, sizeof(Item));
                if (skip <= seen++ && count < 25) {
                    found[count] = i;
                    SetItemDataSeparate(slot, record, 3);
                    count++;
                }
            }
        }
        FileClose();
        if (nLanguage == 0)
            return seen;
        path = TEMPchar.text;
        if (nLanguage == 1)
            strcpy(path, "data/ko/item7.dat");
        else if (nLanguage == 2)
            strcpy(path, "data/jp/item7.dat");
        else if (nLanguage == 4)
            strcpy(path, "data/ch1/item7.dat");
        else if (nLanguage == 5)
            strcpy(path, "data/ch2/item7.dat");
        else if (nLanguage == 3)
            strcpy(path, "data/tha/item7.dat");
        FileOpen(path, 1);
        data = FilePoint.data;
        memcpy(&headerCount, data, 4);
        columns = data[4];
        stride = (columns + 1) * 4;
        contentBase = stride * headerCount + 5;
        for (k = 0; k < 25; k++) {
            if (found[k] != 9999) {
                consumed = 0;
                for (field = 0; field < columns; field++) {
                    data = FilePoint.data;
                    entry = stride * found[k];
                    memcpy(&length, data + entry + 9 + field * 4, 4);
                    memcpy(&offset, data + entry + 5, 4);
                    offset = contentBase + offset + consumed;
                    if (field == 0) {
                        memset(MartItem.records[k].name, 0, sizeof(MartItem.records[k].name));
                        memcpy(MartItem.records[k].name, data + offset, length);
                    } else {
                        memset(MartItem.records[k].description, 0, sizeof(MartItem.records[k].description));
                        memcpy(MartItem.records[k].description, data + offset, length);
                    }
                    consumed += length;
                }
            }
        }
        FileClose();
    } else if (kind == 15) {
        memset(&MartItem, 0, sizeof(MartItem));
        skip = page * 5;
        files = GetMartFiles(martFiles, row);
        count = 0;
        for (j = 0; j < 4; j++) {
            file = files[j];
            if (file < 0)
                continue;
            path = TEMPchar.text;
            sprintf(path, "data/item%d.dat", file);
            FileOpen(path, 1);
            for (k = 0; k < sizeof(found) / sizeof(found[0]); k++)
                found[k] = 9999;
            total = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
            offset = total * 4 + 1;
            for (i = 0; i < total; i++) {
                if (i != 0)
                    offset += FilePoint.data[i * 4 - 1];
                record = FilePoint.data + offset;
                item.kind = record[0];
                item.level = record[1] + record[2] * 256;
                item.grade = record[3];
                SetItCount(&item, 1);
                if (item.kind != 0 && item.grade == 2 && skip <= seen++ && count < 25) {
                    found[count] = i;
                    SetItemDataSeparate(&MartItem.records[count], record, 3);
                    MartItem.records[count].prefix = 0;
                    MartItem.records[count].prefixValue = 0;
                    count++;
                }
            }
            FileClose();
            if (nLanguage == 0)
                continue;
            if (nLanguage == 1)
                sprintf(path, "data/ko/item%d.dat", file);
            else if (nLanguage == 2)
                sprintf(path, "data/jp/item%d.dat", file);
            else if (nLanguage == 4)
                sprintf(path, "data/ch1/item%d.dat", file);
            else if (nLanguage == 5)
                sprintf(path, "data/ch2/item%d.dat", file);
            else if (nLanguage == 3)
                sprintf(path, "data/tha/item%d.dat", martFiles[row][j]);
            if (FileOpen(path, 1) == 0)
                continue;
            data = FilePoint.data;
            memcpy(&headerCount, data, 4);
            stride = (data[4] + 1) * 4;
            contentBase = stride * headerCount + 5;
            for (k = 0; k < 25; k++) {
                if (found[k] == 9999)
                    continue;
                memcpy(&length, data + stride * found[k] + 9, 4);
                memcpy(&offset, data + stride * found[k] + 5, 4);
                offset = contentBase + offset;
                memset(MartItem.records[k].name, 0, sizeof(MartItem.records[k].name));
                memcpy(MartItem.records[k].name, data + offset, length);
            }
            FileClose();
        }
    }
    return seen;
}

/* ---- KeyMoveDungeon 0x54520 ---- */
extern int GetDungeonTetleportTag(int);
extern void SetMapMovewithFade(int map, int a, int b, int c, int fade);
extern void TrashItemKind(unsigned kind, unsigned index, int count);
extern void ClosePopup(void), CallPopupFirst(int,int,int), KeyMainMenu(int);
/* KeyMoveDungeon 0x54520, 296 bytes */
void KeyMoveDungeon(int key) {
    /* map, x, y, kind of each dungeon (14 each) */
    int table[56] = {
        20, 80, 88, 86, 87, 91, 90, 92, 93, 89, 94, 95, 85, 399,
        18, 23, 21, 21, 17, 18, 13, 11, 16, 15, 11, 12, 20, 10,
        14, 9, 10, 13, 13, 16, 10, 17, 13, 10, 7, 13, 13, 10,
        0, 1, 1, 1, 0, 1, 0, 2, 0, 0, 3, 3, 1, 1
    };
    int n;
    switch(key) {
    case -5:
        if(GetDungeonTetleportTag(PopupState.values[0])!=0) {
            n=PopupState.values[0];
            SetMapMovewithFade(table[n],table[n+42],table[n+14],table[n+28],5);
            ClosePopup();
            if(GetMenuStateVal(0)==9){KeyMainMenu(-16);KeyMainMenu(-16);KeyMainMenu(-16);}
            if(pSelectedItem.items[0]->number==64)TrashItemKind(32,64,1);
        } else CallPopupFirst(13,0,0);
        break;
    case -16:ClosePopup();break;
    case -2:
        n=PopupState.values[0]+2;
        if(n-PopupState.values[1]*2>5)PopupState.values[1]++;
        if(n>13){n&=1;PopupState.values[1]=0;}
        PopupState.values[0]=n;break;
    case -1:
        n=PopupState.values[0]-2;
        if(n<0){n=PopupState.values[0]+98;while(n>13)n-=2;PopupState.values[1]=4;}
        if(PopupState.values[1]*2>n)PopupState.values[1]--;
        PopupState.values[0]=n;break;
    case -4:case -3:
        PopupState.values[0]^=1;if(PopupState.values[0]>13)PopupState.values[0]=13;break;
    }
}
