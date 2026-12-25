/* TouchTitleMenu (0x849dc), dispatches title-screen buttons and list selections. */
extern int GetTouchArea(int x, int y), GetMenuStateVal(int), GetMenuStateVal2(int), GetMenuStateDepth(void);
extern void WINECallMCenter(void), ViewAchieve(void), SetMenuStateVal(int, int);
extern void SetMenuStateVal2(int, int), KeyTitleMenu(int);
/* TouchTitleMenu 0x849dc, 182 bytes */
void TouchTitleMenu(int x, int y) {
    int selected = GetTouchArea(x, y);
    if (GetMenuStateVal(1) == 3 && GetMenuStateDepth() == 2 && selected == 0) {
        WINECallMCenter();
        return;
    }
    if (GetMenuStateVal(1) < 6) {
        if (selected != 7) {
            if (GetMenuStateVal(1) != selected) {
                SetMenuStateVal(selected, 1);
            } else {
                KeyTitleMenu(-5);
            }
        } else {
            ViewAchieve();
        }
    } else if (GetMenuStateVal(1) == 6 || GetMenuStateVal(1) == 7) {
        if (GetMenuStateVal(1) == selected + 6) {
            KeyTitleMenu(-5);
        } else {
            SetMenuStateVal(selected + 6, 1);
        }
    } else if (GetMenuStateVal(1) == 8 || GetMenuStateVal(1) == 9) {
        if (selected == 6) {
            KeyTitleMenu(35);
        } else if (GetMenuStateVal2(1) == selected) {
            KeyTitleMenu(-5);
        } else {
            SetMenuStateVal2(selected, 1);
        }
    } else if (GetMenuStateVal(1) == 10) {
        if (selected == 10) {
            KeyTitleMenu(35);
        } else if (GetMenuStateVal2(1) == selected) {
            KeyTitleMenu(-5);
        } else {
            SetMenuStateVal2(selected, 1);
        }
    }
}
