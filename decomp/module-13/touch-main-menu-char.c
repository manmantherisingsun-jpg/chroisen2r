extern unsigned short CompareXion[];
extern int GetTouchArea(int, int);
extern int GetMenuStateDepth(void);
extern void SetMenuStateVal(int, int);
extern void TouchTitleName(int, int);
extern int CompareXionStatCompare(void);
extern void UpdateCharacterData(void);
extern void CallPopup(int kind, int first, int second);

/* TouchMainMenuChar 0x60f0c, 128 bytes */
void TouchMainMenuChar(int x, int y) {
    int area = GetTouchArea(x, y);
    unsigned short count;
    if (GetMenuStateDepth() == 3) {
        TouchTitleName(x, y);
        return;
    }
    switch (area) {
    case 7:
        SetMenuStateVal(0, 3);
        return;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        SetMenuStateVal(area - 7, 2);
        count = CompareXion[29];
        if (count != 0) {
            CompareXion[29] = (unsigned short)(count - 1);
            CompareXion[area + 16]++;
            UpdateCharacterData();
            if (CompareXion[29] == 0) CallPopup(4, 0, 0);
            return;
        }
        if (CompareXionStatCompare() == 1) CallPopup(4, 0, 0);
        else CallPopup(8, 0, 0);
        return;
    default:
        return;
    }
}

extern unsigned char AniDigit[];
extern int getChiper(int);

/* OperateAniDigit 0x7a1e4, 120 bytes */
void OperateAniDigit(void) {
    int i;
    for (i = 0; i < 20; i++) {
        unsigned char *p = AniDigit + i * 16;
        unsigned age = *(unsigned short *)(p + 4);
        unsigned color;
        if (age == 0) continue;
        color = p[12];
        if (color >= 1 && color <= 4) {
            age = (unsigned short)(age + 1);
            *(unsigned short *)(p + 4) = age;
            if (age > (unsigned)getChiper(*(int *)p) + 5) *(unsigned short *)(p + 4) = 0;
        } else if (color >= 5 && color <= 8) {
            age = (unsigned short)(age + 1);
            *(unsigned short *)(p + 4) = age > 16 ? 0 : age;
        } else if (color > 9) {
            age = (unsigned short)(age + 1);
            *(unsigned short *)(p + 4) = age > 10 ? 0 : age;
        }
    }
}
