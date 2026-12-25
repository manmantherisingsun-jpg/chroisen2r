#include "../include/options.h"
/* TouchUIEdit -- apply the selected layout editor action. */


extern int GetTouchArea(int x, int y), GetMenuStateVal(int);
extern void TouchUIPosDefaultSet(int, int), TouchUIPosL2R(void);
extern void SetMenuStateVal(int, int);

/* TouchUIEdit 0x20c84, 120 bytes */
void TouchUIEdit(int x, int y) {
    switch (GetTouchArea(x, y)) {
    case 0:
        MyOption.record.uiSide ^= 1;
        TouchUIPosDefaultSet(MyOption.record.uiLayout, MyOption.record.uiSide);
        break;
    case 1:
        MyOption.record.uiLayout = 0;
        TouchUIPosDefaultSet(0, MyOption.record.uiSide);
        break;
    case 2:
        MyOption.record.uiLayout = 1;
        TouchUIPosDefaultSet(1, MyOption.record.uiSide);
        break;
    case 3:
        TouchUIPosL2R();
        break;
    case 4:
        if (GetMenuStateVal(0) == 18) {
            SetMenuStateVal(10, 0);
        } else {
            SetMenuStateVal(11, 0);
        }
        break;
    }
}
