/* TouchNetMenu (0x5ef84), dispatches network-menu touch selections. */
extern int GetTouchArea(int x, int y), GetMenuStateDepth(void), GetMenuStateVal(int);
extern void SetMenuStateVal(int, int), TouchPresentBox(int), TouchDungeonRecordSearch(int);
extern void KeyNetMenu(int);
/* TouchNetMenu 0x5ef84, 104 bytes */
void TouchNetMenu(int x, int y) {
    int selected = GetTouchArea(x, y);
    int depth = GetMenuStateDepth();
    if (depth == 2) {
        if (selected == GetMenuStateVal(2)) {
            KeyNetMenu(-5);
        } else {
            SetMenuStateVal(selected, 2);
        }
    } else {
        int menu;
        if (GetMenuStateDepth() < 3) {
            return;
        }
        menu = GetMenuStateVal(2);
        if (menu == 2) {
            goto present;
        }
        if (menu == 3) {
            goto record;
        }
        if (menu != 1) {
            return;
        }
        if (selected == GetMenuStateVal(3)) {
            KeyNetMenu(-5);
        } else {
            SetMenuStateVal(selected, 3);
        }
    }
    return;
present:
    TouchPresentBox(selected);
    return;
record:
    TouchDungeonRecordSearch(selected);
}
