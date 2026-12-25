#ifdef C2R_PORT
#include <stdio.h>
#include <string.h>
#endif

#include "../include/skill.h"

#include "../include/file.h"
#include "../include/text.h"
#include "../include/language.h"
#include "../include/allocation-pointer-api.h"

#ifndef C2R_PORT
typedef unsigned int size_t;
#endif

extern void FreeSkill(int group);
extern _Bool FileOpen(const char *path, int mode);
extern void FileClose(void);
extern void *MC_knlAlloc(unsigned size);
extern void MC_knlFree(void *allocation);
#ifndef C2R_PORT
extern void *memcpy(void *destination, const void *source, size_t size);
extern void *memset(void *destination, int value, size_t size);
extern int sprintf(char *destination, const char *format, ...);
#endif

enum {
    SKILL_SOURCE_LIMIT = 125,
    SKILL_SOURCE_UNUSED = 9999,
    SKILL_TEXT_START = 33
};

/* LoadSkill 0x9280c, 1164 bytes */
void LoadSkill(int job, int sourceGroup, unsigned char group) {
    int sourceRows[SKILL_SOURCE_LIMIT];
    int row;
    int family;
    int jobTier;
    int rowCount;
    int selected;
    Byte *data;
    Byte *record;
    unsigned nameLength;
    unsigned descriptionLength;
    Byte *description;
    int textRows;
    int columns;
    int textStride;
    int textStart;
    int skill;
    int column;
    int precedingLength;
    int length;
    int offset;

    FreeSkill(group);
    for (row = 0; row < SKILL_SOURCE_LIMIT; row++) {
        sourceRows[row] = SKILL_SOURCE_UNUSED;
    }
    family = job / 3;
    sprintf(TEMPchar.text, "data/jobskil%d.dat", family);
    if (!FileOpen(TEMPchar.text, 1)) {
        return;
    }
    jobTier = job % 3;
    data = FilePoint.data;
    rowCount = (data[1] + data[2] * 256) >> 2;
    gSkillCount[group] = 0;
    for (row = 0; row < rowCount; row++) {
        record = data + (data[row * 4 + 1] + data[row * 4 + 2] * 256);
        if (record[0] == sourceGroup &&
            (record[1] < 10 || (record[1] + 10) / 20 == jobTier + 1)) {
            gSkillCount[group]++;
        }
    }
    if (pSkill.groups[group]) {
        MC_knlFree(pSkill.groups[group]);
    }
    pSkill.groups[group] = MC_knlAlloc(gSkillCount[group] * sizeof(SkillRecord));
    selected = 0;
    for (row = 0; row < rowCount; row++) {
        data = FilePoint.data + (FilePoint.data[row * 4 + 1] + FilePoint.data[row * 4 + 2] * 256);
        if (data[0] == sourceGroup &&
            (data[1] < 10 || (data[1] + 10) / 20 == jobTier + 1)) {
            sourceRows[selected] = row;
            pSkill.groups[group][selected].jobClass = data[0];
            pSkill.groups[group][selected].family = data[1];
            pSkill.groups[group][selected].icon = data[2] + data[3] * 256;
            pSkill.groups[group][selected].unk_1a[0] = data[4];
            pSkill.groups[group][selected].unk_1a[1] = data[5];
            pSkill.groups[group][selected].unk_1a[2] = data[6];
            pSkill.groups[group][selected].unk_1a[3] = data[7];
            pSkill.groups[group][selected].unk_1a[4] = data[8];
            pSkill.groups[group][selected].kinds[0] = data[9];
            pSkill.groups[group][selected].equations[0] = data[10];
            pSkill.groups[group][selected].values[0] = data[11] + data[12] * 256;
            pSkill.groups[group][selected].parameters[0] = data[13];
            pSkill.groups[group][selected].kinds[1] = data[14];
            pSkill.groups[group][selected].equations[1] = data[15];
            pSkill.groups[group][selected].values[1] = data[16] + data[17] * 256;
            pSkill.groups[group][selected].parameters[1] = data[18];
            pSkill.groups[group][selected].kinds[2] = data[19];
            pSkill.groups[group][selected].equations[2] = data[20];
            pSkill.groups[group][selected].values[2] = data[21] + data[22] * 256;
            pSkill.groups[group][selected].parameters[2] = data[23];
            pSkill.groups[group][selected].unk_28[0] = data[24];
            pSkill.groups[group][selected].unk_28[1] = data[25];
            pSkill.groups[group][selected].unk_28[2] = data[26];
            pSkill.groups[group][selected].baseCooldown = data[27];
            pSkill.groups[group][selected].unk_28[3] = data[28];
            pSkill.groups[group][selected].aiKey = data[29] + data[30] * 256;
            pSkill.groups[group][selected].level = 0;
            nameLength = data[31] + data[32] * 256;
            if (nLanguage == 0) {
                pSkill.groups[group][selected].name = getDPtr(MC_knlAlloc(nameLength + 1));
                memset(pSkill.groups[group][selected].name, 0, nameLength + 1);
                memcpy(pSkill.groups[group][selected].name, data + SKILL_TEXT_START, nameLength);
            }
            description = data + nameLength + SKILL_TEXT_START;
            descriptionLength = description[0] + description[1] * 256;
            if (nLanguage == 0) {
                pSkill.groups[group][selected].description = getDPtr(MC_knlAlloc(descriptionLength + 1));
                memset(pSkill.groups[group][selected].description, 0, descriptionLength + 1);
                memcpy(pSkill.groups[group][selected].description, description + 2, descriptionLength);
            }
            selected++;
        }
    }
    FileClose();
    if (nLanguage == 0) {
        return;
    }
    textRows = 0;
    if (nLanguage == 1) {
        sprintf(TEMPchar.text, "data/ko/jobskill%d.dat", family);
    } else if (nLanguage == 2) {
        sprintf(TEMPchar.text, "data/jp/jobskill%d.dat", family);
    } else if (nLanguage == 4) {
        sprintf(TEMPchar.text, "data/ch1/jobskill%d.dat", family);
    } else if (nLanguage == 5) {
        sprintf(TEMPchar.text, "data/ch2/jobskill%d.dat", family);
    } else if (nLanguage == 3) {
        sprintf(TEMPchar.text, "data/tha/jobskill%d.dat", family);
    }
    /* The original continues with the open result unchecked, even for an unknown language. */
    FileOpen(TEMPchar.text, 1);
    data = FilePoint.data;
    memcpy(&textRows, data, 4);
    columns = data[4];
    textStride = (columns + 1) * 4;
    textStart = textStride * textRows + 5;
    for (skill = 0; skill < selected; skill++) {
        if (sourceRows[skill] != SKILL_SOURCE_UNUSED) {
            precedingLength = 0;
            for (column = 0; column < columns; column++) {
                data = FilePoint.data;
                memcpy(&length, data + sourceRows[skill] * textStride + 9 + column * 4, 4);
                memcpy(&offset, data + sourceRows[skill] * textStride + 5, 4);
                offset = textStart + offset + precedingLength;
                if (column == 0) {
                    pSkill.groups[group][skill].name = getDPtr(MC_knlAlloc(length + 1));
                    memset(pSkill.groups[group][skill].name, 0, length + 1);
                    memcpy(pSkill.groups[group][skill].name, FilePoint.data + offset, length);
                } else if (column == 1) {
                    pSkill.groups[group][skill].description = getDPtr(MC_knlAlloc(length + 1));
                    memset(pSkill.groups[group][skill].description, 0, length + 1);
                    memcpy(pSkill.groups[group][skill].description, FilePoint.data + offset, length);
                }
                precedingLength += length;
            }
        }
    }
    FileClose();
}
