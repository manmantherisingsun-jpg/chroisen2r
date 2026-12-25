extern int getTitleNameLevel(unsigned title);
extern int GetMenuStateVal(int), GetMenuStateVal2(int);
extern void SetMenuStateVal(int, int), SetMenuStateVal2(int, int);
extern void CallPopup(int kind, int first, int second);
extern void SetTitleName(int);
extern void UpdateCharacterData(void), SetCompareXion(int);
/* KeyTitleName 0x60c0c, 312 bytes */
void KeyTitleName(int key) {
    switch (key) {
    case -16:
        SetMenuStateVal(0, 2);
        return;
    case -2:
        SetMenuStateVal(GetMenuStateVal(3) < 29 ? GetMenuStateVal(3) + 1 : 0, 3);
        goto scrollSelection;
    case -1:
        SetMenuStateVal(GetMenuStateVal(3) > 0 ? GetMenuStateVal(3) - 1 : 29, 3);
        goto scrollSelection;
    case -4:
        SetMenuStateVal(GetMenuStateVal(3) < 22 ? GetMenuStateVal(3) + 7 : 0, 3);
        goto scrollSelection;
    case -3:
        SetMenuStateVal(GetMenuStateVal(3) > 6 ? GetMenuStateVal(3) - 7 : 29, 3);
scrollSelection: {
            int selected = GetMenuStateVal(3);
            int page = GetMenuStateVal2(3);
            if (selected - page > 6) {
                SetMenuStateVal2(GetMenuStateVal(3) - 6, 3);
            }
            selected = GetMenuStateVal(3);
            page = GetMenuStateVal2(3);
            if (selected < page) {
                SetMenuStateVal2(GetMenuStateVal(3), 3);
            }
        }
        return;
    case -5:
        if (getTitleNameLevel(GetMenuStateVal(3)) <= 0) {
            CallPopup(34, 0, 0);
            return;
        }
        SetTitleName(GetMenuStateVal(3));
        CallPopup(33, 0, 0);
        SetMenuStateVal(0, 2);
        UpdateCharacterData();
        SetCompareXion(0);
        return;
    case 35:
        if (GetMenuStateVal(3) != 0) {
            int page = GetMenuStateVal2(3);
            int selected = GetMenuStateVal(3);
            CallPopup(180, page + selected, 0);
        }
        return;
    default:
        return;
    }
}
