#include "../include/wine-drawing.h"
#include "../include/derivative.h"
#include "../include/png.h"
#include "../include/skill.h"
#include "../include/quest.h"
#include "../include/player.h"
/* Thumb functions at 0x70000 and above. Callees and globals stay extern so
   relocations resolve against the original defined symbols. */



extern unsigned char SuddenQuestData[];


extern int IsCompleteSubQuest(int);
extern int GetIdleSlotCount(void);
extern void png_read_data(void *, void *, unsigned);
extern unsigned png_get_uint_32(const void *);




/* getItemEquipKind 0x924e2, 86 bytes */
int getItemEquipKind(int kind) {
    unsigned span = (unsigned)kind - 1u;
    if (span <= 11u) return 3;
    span -= 12u;
    if (span <= 3u) return 4;
    span -= 4u;
    if (span <= 3u) return 6;
    span -= 4u;
    if (span <= 3u) return 7;
    if (kind == 25) return 5;
    if (kind == 26) return 1;
    span -= 6u;
    if (span <= 2u) return 8;
    if (kind == 30) return 0;
    if (kind == 31) return 2;
    return (unsigned)(kind - 33) < 1u ? 10 : -1;
}

/* IsCorrectQuestNPC 0x7dde0, 56 bytes */
int IsCorrectQuestNPC(unsigned char *npc, int kind, int id) {
    if (kind == npc[0x10dc] && id == npc[0x10de]) return 1;
    if (kind == 100) return (*(unsigned *)(npc + 24) >> 2) & 1u;
    if (kind == 101) return (*(unsigned *)(npc + 24) >> 5) & 1u;
    return 0;
}

/* GetDerivativeCount 0x7a27c, 64 bytes */
int GetDerivativeCount(int kind, int level) {
    int count = 0;
    DerivativeRecord *record = gDerivative.records;
    DerivativeRecord *end = gDerivative.records + 20;
    do {
        if (record->active > 0 && record->kind == kind) count += record->variant == level;
        record++;
    } while (record != end);
    return count;
}

/* GetDerivativeNumber 0x7a2bc, 64 bytes */
int GetDerivativeNumber(int kind, int level) {
    int index = 0;
    do {
        DerivativeRecord *record = &gDerivative.records[index];
        if (record->active > 0 && record->kind == kind && record->variant == level)
            return index;
        index++;
    } while (index != 20);
    return -1;
}

/* DrawReverse 0x788f4, 68 bytes */
void DrawReverse(short *image) {
    int *pixels = *(int **)image;
    if (Xion.bytes[0x882a] & 1) {
        int index = 0;
        int count;
        do {
            count = (image[4] * image[5]) / 2;
            if (index >= count) break;
            int value = pixels[1];
            index++;
            *pixels++ = ~value;
        } while (1);
    }
    Xion.bytes[0x882a]--;
}

/* getSkillIndexInAll 0x92f30, 84 bytes */
int getSkillIndexInAll(int id, int start) {
    int group = 0;
    do {
        int count = gSkillCount[group];
        int slot = 0;
        while (slot < count) {
            if (pSkill.groups[group][slot].family == id) return start + slot + (group << 16);
            slot++;
        }
        group++;
    } while (group != 4);
    return -1;
}



/* png_crc_error 0x7d154, 80 bytes */
int png_crc_error(PngState *png) {
    int need = 1;
    unsigned char name = png->chunkName[0];
    if (name & 0x20) {
        if ((png->flags & 0x300u) == 0x300u) need = 0;
    } else if (png->flags & 0x800u)
        need = 0;
    unsigned char bytes[4];
    png_read_data(png, bytes, 4);
    if (need == 0) return 0;
    return png_get_uint_32(bytes) != png->crc;
}

/* IsCompleteQuestCondition 0x7dd9c, 68 bytes */
int IsCompleteQuestCondition(int index, int value) {
    int scaled = (index << 4) + (index << 9);
    unsigned char *record = Quest.bytes + scaled;
    if (record[22] == 1) {
        unsigned id = *(unsigned short *)(record + 8);
        if (value == id || (unsigned)(id - 996u) <= 3u) return 1;
    }
    return Quest.bytes[scaled + 39] == Quest.bytes[scaled + 41];
}

/* CorrectSuddenQuest 0x80b68, 76 bytes */
void CorrectSuddenQuest(void) {
    int index = 1;
    do {
        unsigned char *record = SuddenQuestData + (index << 2);
        if (record[-4] == 2) {
            unsigned char *flag = Xion.bytes + 0x87de + index;
            if (*flag != 0 && IsCompleteSubQuest(record[-1]) == 0) *flag = 0;
        }
        index++;
    } while (index != 31);
}

/* QuestInvenCheck 0x7f978, 76 bytes */
int QuestInvenCheck(int index) {
    int slots = GetIdleSlotCount();
    unsigned kind = Quest.bytes[((index << 4) + (index << 9)) + 32];
    unsigned span = kind - 1u;
    if (span <= 32u || kind - 50u <= 1u) return slots != 0;
    if (kind == 52) return slots > 2;
    if (kind == 53) return slots > 3;
    return 1;
}

/* CanEquipable 0x92546, 146 bytes */
int CanEquipable(int kind, int job) {
    if (kind == 33) return 1;
    if ((unsigned)(job + 2) <= 4u) {
        if ((unsigned)(kind - 1) <= 2u) return 1;
        if (kind == 15) return 1;
        if ((kind & ~4) == 19) return 1;
    } else if ((unsigned)(job - 3) <= 2u) {
        if (kind == 25) return 1;
        if ((unsigned)(kind - 4) <= 2u) return 1;
        if ((kind & ~4) == 16) return 1;
        if (kind == 24) return 1;
    } else if ((unsigned)(job - 6) <= 2u) {
        if ((unsigned)(kind - 7) <= 2u) return 1;
        if (kind == 14) return 1;
        if ((kind & ~4) == 18) return 1;
    } else if ((unsigned)(job - 9) > 2u) {
        return 0;
    } else {
        if ((unsigned)(kind - 10) <= 3u) return 1;
        if ((kind & ~4) == 17) return 1;
    }
    return (unsigned)(kind - 26) <= 5u;
}
