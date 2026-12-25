#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/item-tables.h"
#include "../include/skill.h"
#include "../include/primitive.h"
#include "../include/file.h"
#include "../include/text.h"
#include "../include/player.h"
/* LoadExtSkill (0x92c98), called when applying the extreme-skill selection.
 * The guest skill owner can change across allocation calls. */
#include <stddef.h>






extern void FreeSkill(int), MC_knlFree(void *);
extern void *MC_knlAlloc(unsigned), *getDPtr(void *allocation);
extern _Bool FileOpen(const char *path, int mode);
#ifdef C2R_PORT
extern int FileClose(void);
#else
extern int FileClose(void), sprintf(char *, const char *, ...);
#endif
#ifndef C2R_PORT
extern void *memset(void *, int, unsigned), *memcpy(void *, const void *, unsigned);
_Static_assert(sizeof(SkillRecord) == 48, "skill stride");
_Static_assert(offsetof(SkillRecord, fields) == 24, "skill byte fields");
#endif
/* LoadExtSkill 0x92c98, 640 bytes */
void LoadExtSkill(void) {
    int i;
    int count;
    int row;
    if (!Xion.bytes[0x8780]) {
        return;
    }
    for (i = 0; i < 10; i++) {
        if (ShortCutInfoKind[i] > 2) {
            ShortCutInfoKind[i] = 0;
        }
        if (ShortCutInfoKind[i] > 100) {
            ShortCutInfoKind[i] = 0;
        }
    }
    FreeSkill(3);
    gSkillCount[3] = 0;
    for (i = 0; i < 10; i++) {
        if (Xion.bytes[0x8780 + i]) {
            gSkillCount[3]++;
        }
    }
    if (pSkill.groups[3]) {
        MC_knlFree(pSkill.groups[3]);
    }
    pSkill.groups[3] = MC_knlAlloc(gSkillCount[3] * sizeof(SkillRecord));
    sprintf(TEMPchar.text, "data/jobskil%d.dat", (Byte)(Xion.bytes[0x8802] / 3));
    if (!FileOpen(TEMPchar.text, 1)) {
        return;
    }
    count = (FilePoint.data[1] + FilePoint.data[2] * 256) >> 2;
    gSkillCount[3] = 0;
    for (row = 0; row < count; row++) {
        Byte *header = FilePoint.data + row * 4;
        Byte *source = FilePoint.data + (header[1] + header[2] * 256);
        for (i = 0; i < 10; i++) {
            SkillRecord *skill;
            unsigned length;
            Byte *text;
            if (Xion.bytes[0x8780 + i] == source[1] && source[1] != 0) {
            skill = pSkill.groups[3] + i;
            skill->fields[0] = source[0];
            pSkill.groups[3][i].fields[1] = source[1];
            skill->icon = source[2] + source[3] * 256;
            skill = pSkill.groups[3] + i;
            skill->fields[2] = source[4];
            skill->fields[3] = source[5];
            skill->fields[4] = source[6];
            skill->fields[5] = source[7];
            skill->fields[6] = source[8];
            skill->fields[7] = source[9];
            skill->fields[10] = source[10];
            skill->values[0] = source[11] + source[12] * 256;
            skill->fields[13] = source[13];
            skill->fields[8] = source[14];
            skill->fields[11] = source[15];
            skill->values[1] = source[16] + source[17] * 256;
            skill->fields[14] = source[18];
            skill->fields[9] = source[19];
            skill->fields[12] = source[20];
            skill->values[2] = source[21] + source[22] * 256;
            skill->fields[15] = source[23];
            skill->fields[16] = source[24];
            skill->fields[17] = source[25];
            skill->fields[18] = source[26];
            skill->baseCooldown = source[27];
            skill = pSkill.groups[3] + i;
            skill->fields[19] = source[28];
            skill->aiKey = source[29] + source[30] * 256;
            skill->fields[20] = 0;
            length = source[31] + source[32] * 256;
            skill->name = getDPtr(MC_knlAlloc(length + 1));
            memset(pSkill.groups[3][i].name, 0, length + 1);
            memcpy(pSkill.groups[3][i].name, source + 33, length);
            text = source + length + 33;
            length = text[0] + text[1] * 256;
            skill = pSkill.groups[3] + i;
            skill->description = getDPtr(MC_knlAlloc(length + 1));
            memset(pSkill.groups[3][i].description, 0, length + 1);
            memcpy(pSkill.groups[3][i].description, text + 2, length);
            gSkillCount[3]++;
            break;
            }
        }
    }
    FileClose();
}
