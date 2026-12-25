#include "../include/combat-feedback.h"
/* OperateAniDigit, Thumb, 120 bytes.
 * Twenty animated-digit records; the owner layout is the producer's
 * (SetAniDigit): number +0, age +4, x/y/kind, flag +12, +13..15 unobserved.
 * `flag` selects the age lifetime group: 1..4 use the digit count,
 * 5..8 a sixteen tick lifetime, and values above 9 a ten tick lifetime.
 * Flags 1..4 store the increment before getChiper, then reload age and
 * store again only when clamping to zero. Flags 5..8 and values above 9
 * keep the increment local until the lifetime check, then write it once. */
extern int getChiper(int number);

void OperateAniDigit(void) {
    int i;
    unsigned short age;
    int limit;
    for (i = 0; i < 20; i++) {
        if (AniDigit[i].age == 0) continue;
        if (AniDigit[i].flag == 1) {
            AniDigit[i].age++;
            limit = getChiper(AniDigit[i].number) + 5;
            if (AniDigit[i].age > limit) AniDigit[i].age = 0;
        } else if (AniDigit[i].flag == 3 || AniDigit[i].flag == 4) {
            AniDigit[i].age++;
            limit = getChiper(AniDigit[i].number) + 5;
            if (AniDigit[i].age > limit) AniDigit[i].age = 0;
        } else if (AniDigit[i].flag == 2) {
            AniDigit[i].age++;
            limit = getChiper(AniDigit[i].number) + 5;
            if (AniDigit[i].age > limit) AniDigit[i].age = 0;
        } else if (AniDigit[i].flag == 5) {
            age = (unsigned short)(AniDigit[i].age + 1);
            if (age <= 16) AniDigit[i].age = age;
            else AniDigit[i].age = 0;
        } else if (AniDigit[i].flag == 6) {
            age = (unsigned short)(AniDigit[i].age + 1);
            if (age <= 16) AniDigit[i].age = age;
            else AniDigit[i].age = 0;
        } else if (AniDigit[i].flag == 7) {
            age = (unsigned short)(AniDigit[i].age + 1);
            if (age <= 16) AniDigit[i].age = age;
            else AniDigit[i].age = 0;
        } else if (AniDigit[i].flag == 8) {
            age = (unsigned short)(AniDigit[i].age + 1);
            if (age <= 16) AniDigit[i].age = age;
            else AniDigit[i].age = 0;
        } else if (AniDigit[i].flag > 9) {
            age = (unsigned short)(AniDigit[i].age + 1);
            if (age <= 10) AniDigit[i].age = age;
            else AniDigit[i].age = 0;
        }
    }
}
