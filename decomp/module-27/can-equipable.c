/* CanEquipable (0x92546), checks item kinds for each character job family. */
/* CanEquipable 0x92546, 146 bytes */
/* Kind 33 fits every job. Each job family has its own weapon range and single
 * kinds, and every family also takes kinds 26..31. Jobs outside -2..11 can
 * equip nothing else. */
_Bool CanEquipable(int kind, int job) {
    if (kind == 33) return 1;
    if (job >= -2 && job <= 2) {
        if ((kind >= 1 && kind <= 3) || kind == 15 || kind == 19 || kind == 23) return 1;
        return kind >= 26 && kind <= 31;
    }
    if (job >= 3 && job <= 5) {
        if (kind == 25 || (kind >= 4 && kind <= 6) || kind == 16 || kind == 20 || kind == 24) return 1;
        return kind >= 26 && kind <= 31;
    }
    if (job >= 6 && job <= 8) {
        if ((kind >= 7 && kind <= 9) || kind == 14 || kind == 18 || kind == 22) return 1;
        return kind >= 26 && kind <= 31;
    }
    if (job >= 9 && job <= 11) {
        if ((kind >= 10 && kind <= 13) || kind == 17 || kind == 21) return 1;
        return kind >= 26 && kind <= 31;
    }
    return 0;
}
