extern int GetMenuStateVal(int depth);

extern void SetMenuStateVal(int value, int depth);

extern int getSubQuestCount(void);

extern void CallPopup(int kind, int first, int second);

/* KeyMainMenuQuest 0x62678, 116 bytes */
void KeyMainMenuQuest(int key)
{
    int next;
    int count;
    switch (key) {
    case -2:
        next = GetMenuStateVal(2) + 1;
        count = getSubQuestCount();
        if (next > count) next = 0;
        SetMenuStateVal(next, 2);
        break;
    case -1:
        next = GetMenuStateVal(2) - 1;
        if (next < 0) next = getSubQuestCount();
        SetMenuStateVal(next, 2);
        break;
    case -16:
        SetMenuStateVal(-1, 1);
        break;
    case 35:
        if (GetMenuStateVal(2) == 0) CallPopup(64, 0, 0);
        else CallPopup(65, 1, GetMenuStateVal(2));
        break;
    }
}
