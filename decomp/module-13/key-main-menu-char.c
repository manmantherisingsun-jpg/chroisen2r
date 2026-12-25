extern int GetMenuStateDepth(void),GetMenuStateVal(int),CompareXionStatCompare(void);
extern void CallPopup(int kind, int first, int second);
extern void KeyTitleName(int), SetMenuStateVal(int,int), UpdateCharacterData(void);
extern unsigned short CompareXion[];
#define ADD_STAT(index) do { if(CompareXion[29]){ CompareXion[29]--;CompareXion[index]++;UpdateCharacterData();if(!CompareXion[29])CallPopup(4,0,0); }else if(CompareXionStatCompare()==1)CallPopup(4,0,0);else CallPopup(8,0,0); } while(0)
/* KeyMainMenuChar 0x60d44, 388 bytes */
void KeyMainMenuChar(int key) {
    if(GetMenuStateDepth()==3){KeyTitleName(key);return;}
    if(key==-16){if(CompareXionStatCompare()==1)CallPopup(4,0,0);else SetMenuStateVal(0,1);}
    switch(GetMenuStateVal(2)) {
    case 0:
        if(key==-3 || key==-2)SetMenuStateVal(1,2);
        else if(key==-1){if(CompareXionStatCompare()==1)CallPopup(4,0,0);else SetMenuStateVal(0,1);}
        else if(key==-5)SetMenuStateVal(0,3);
        break;
    case 1:
        if(key==-4 || key==-3)SetMenuStateVal(2,2);
        else if(key==-2)SetMenuStateVal(3,2);
        else if(key==-1)SetMenuStateVal(0,2);
        else if(key==-5)ADD_STAT(24);
        break;
    case 2:
        if(key==-4 || key==-3)SetMenuStateVal(1,2);
        else if(key==-2)SetMenuStateVal(4,2);
        else if(key==-1)SetMenuStateVal(0,2);
        else if(key==-5)ADD_STAT(25);
        break;
    case 3:
        if(key==-4 || key==-3)SetMenuStateVal(4,2);
        else if(key==-2)SetMenuStateVal(5,2);
        else if(key==-1)SetMenuStateVal(1,2);
        else if(key==-5)ADD_STAT(26);
        break;
    case 4:
        if(key==-4 || key==-3)SetMenuStateVal(3,2);
        else if(key==-2)SetMenuStateVal(5,2);
        else if(key==-1)SetMenuStateVal(2,2);
        else if(key==-5)ADD_STAT(27);
        break;
    case 5:
        if(key==-1)SetMenuStateVal(3,2);
        else if(key==-4)SetMenuStateVal(4,2);
        else if(key==-5)ADD_STAT(28);
        break;
    }
}
