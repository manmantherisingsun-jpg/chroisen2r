extern int GetMenuStateDepth(void);
extern int GetMenuStateVal(int depth);
extern void KeyExInven(int key);
extern void TouchMyInven(int area);
extern void TouchExInven2(int area);
/* TouchExInven 0x56a20, 68 bytes */
/* dispatch external-inventory touch by menu depth. */
void TouchExInven(int area) {
    switch (GetMenuStateDepth()) {
    case 2:
        KeyExInven(-(area == GetMenuStateVal(2) ? 5 : 3));
        break;
    case 3:
    case 4:
        if (GetMenuStateVal(2) == 0)
            TouchMyInven(area);
        else
            TouchExInven2(area);
        break;
    }
}
