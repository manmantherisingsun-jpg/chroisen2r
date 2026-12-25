extern int WINE_RAND(int n);
extern int GetCashEquipKindNumber(int group, int part);
extern int GetCashEquipDetailNumber(int group, int part, int arg);
extern int getItemKind(int kind,unsigned number,int count);
/* GetCashEquipOne 0x53b64, 64 bytes */
void GetCashEquipOne(int arg) {
    int group = WINE_RAND(3);
    int part = WINE_RAND(7);
    int kind;
    int detail;
    if (group == 1) part = WINE_RAND(8);
    kind = GetCashEquipKindNumber(group, part);
    detail = GetCashEquipDetailNumber(group, part, arg);
    getItemKind(kind, detail, 1);
}
