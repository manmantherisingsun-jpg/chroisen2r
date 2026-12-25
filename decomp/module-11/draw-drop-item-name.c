#include "../include/image.h"
#include "../include/geometry.h"
/* DrawDropItemName (0x48de4): item labels and fade boxes, called by drop drawing. */
typedef struct Drop {
    unsigned short x;
    unsigned short y;
    short age;
    char name[40];
    unsigned char active;
    unsigned char unk_2f;
    unsigned char unk_30;
    unsigned char color;
    unsigned char unk_32[4];
} Drop;

_Static_assert(sizeof(Drop) == 54, "drop record stride");

extern Drop DropItem[];

extern int str_width(const void *input, int scale);
extern void DrawUIBox24WidthAlpha2(Image24 *, int, int, int, int, int, int);
extern void TextDraw_F(char *, int, int, int, int, int, int);
extern void setAlpha(int value);

void DrawDropItemName(int index)
{
    if (!DropItem[index].active)
        return;
    char *name = DropItem[index].name;
    int width = str_width(name, 1) + 10;
    if (DropItem[index].age < 100) {
        DrawUIBox24WidthAlpha2(I_Default24 + 20, DropItem[index].x - width / 2 - RelPos.values[0],
            DropItem[index].y - RelPos.values[1] - 27, width, 10, (DropItem[index].age + 25) * 2, 0);
        setAlpha((DropItem[index].age + 25) * 2);
        TextDraw_F(name, DropItem[index].x, DropItem[index].y - 25, DropItem[index].color, 9, 1, 1);
        setAlpha(255);
    } else {
        DrawUIBox24WidthAlpha2(I_Default24 + 20, DropItem[index].x - width / 2 - RelPos.values[0],
            DropItem[index].y - RelPos.values[1] - 27, width, 10, 255, 0);
        TextDraw_F(name, DropItem[index].x, DropItem[index].y - 25, DropItem[index].color, 9, 1, 1);
    }
}
