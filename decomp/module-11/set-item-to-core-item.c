/* More leaves in ..0x70000. */
extern int GetItCount(const unsigned char *item);
extern int GetMenuStateVal(int slot);
extern void DrawMainMenuChar(void);
extern void DrawMainMenuInven(void);
extern void DrawMainMenuEquip(void);
extern void DrawMainMenuSkill(void);
extern void DrawMainMenuQuest(void);
extern void DrawMainMenuSubMenu(void);
extern void DrawNetMenu(void);
extern void DrawSendPresent(void);
extern void SetItCount(unsigned char *item, int count);

/* SetItemToCoreItem 0x50ee0, 68 bytes */
void SetItemToCoreItem(const unsigned char *item, unsigned char *core) {
    const unsigned char *row = item + 255;
    core[0] = row[5];
    core[3] = row[7];
    core[2] = row[6];
    core[1] = (unsigned char)*(const unsigned short *)(item + 18);
    core[8] = row[9];
    core[9] = row[10];
    core[10] = row[11];
    core[12] = row[12];
    core[13] = row[13];
    core[14] = row[14];
    core[11] = row[15];
    core[15] = row[16];
    core[16] = (unsigned char)GetItCount(item);
    core[17] = row[8];
}

/* DrawMainMenu 0x60bc4, 72 bytes */
void DrawMainMenu(void) {
    switch (GetMenuStateVal(1)) {
    case 0:
        DrawMainMenuChar();
        break;
    case 1:
        DrawMainMenuInven();
        break;
    case 2:
        DrawMainMenuEquip();
        break;
    case 3:
        DrawMainMenuSkill();
        break;
    case 4:
        DrawMainMenuQuest();
        break;
    case 5:
        DrawMainMenuSubMenu();
        break;
    case 6:
        DrawNetMenu();
        break;
    case 7:
        DrawSendPresent();
        break;
    default:
        break;
    }
}

/* SetCoreItemToItem 0x55e58, 96 bytes */
void SetCoreItemToItem(unsigned char *core, unsigned char *item) {
    unsigned char *row = item + 255;
    unsigned kind = core[0];
    row[5] = (unsigned char)kind;
    if (kind == 50) {
        *(unsigned *)item = *(unsigned *)(core + 1);
        row[6] = (unsigned char)*(unsigned *)(core + 5);
        *(unsigned short *)(item + 14) = 999;
    } else {
        row[7] = core[3];
        row[6] = core[2];
        *(unsigned short *)(item + 18) = core[1];
        row[9] = core[8];
        row[10] = core[9];
        row[11] = core[10];
        row[12] = core[12];
        row[13] = core[13];
        row[14] = core[14];
        row[15] = core[11];
        row[16] = core[15];
        SetItCount(item, core[16]);
        row[8] = core[17];
    }
}
