/* GetMagicGiveCount. Grade above 4 is a separate unsigned
   compare so the addend is sbc/neg rather than a folded subtract. */
/* GetMagicGiveCount 0x4b602, 34 bytes */
int GetMagicGiveCount(const unsigned char *item) {
    unsigned char *row = (unsigned char *)item + 255;
    unsigned kind = row[5];
    unsigned grade;
    unsigned extra;
    if (kind > 26) return 0;
    grade = row[6];
    if (grade <= 2) return 1;
    extra = grade > 4;
    return extra + 2;
}
