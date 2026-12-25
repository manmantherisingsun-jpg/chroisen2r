#ifndef MATCHING_SKILL_H
#define MATCHING_SKILL_H

#include "primitive.h"
#include "skill-counts.h"

typedef struct SkillRecord {
    char *name;
    char *description;
    unsigned short baseCooldown;
    unsigned short icon;
    union {
        unsigned short cooldown;
        short signedCooldown;
    };
    unsigned short totalCooldown;
    unsigned short values[3];
    unsigned short aiKey;
    union {
        Byte fields[24];
        struct {
            Byte jobClass;
            Byte family;
            Byte unk_1a[5];
            Byte kinds[3];
            Byte equations[3];
            Byte parameters[3];
            Byte unk_28[4];
            Byte level;
            Byte unk_2d[3];
        };
    };
} SkillRecord;

typedef struct SkillBank {
    SkillRecord *groups[5];
} SkillBank;

#ifndef C2R_PORT
_Static_assert(sizeof(SkillRecord) == 48, "skill record stride");
_Static_assert(sizeof(SkillBank) == 20, "skill group pointer bank");
_Static_assert(__builtin_offsetof(SkillRecord, icon) == 10, "skill icon");
_Static_assert(__builtin_offsetof(SkillRecord, cooldown) == 12, "skill cooldown");
_Static_assert(__builtin_offsetof(SkillRecord, values) == 16, "skill equation values");
_Static_assert(__builtin_offsetof(SkillRecord, fields) == 24, "skill byte fields");
_Static_assert(__builtin_offsetof(SkillRecord, family) == 25, "skill family");
_Static_assert(__builtin_offsetof(SkillRecord, kinds) == 31, "skill value kinds");
_Static_assert(__builtin_offsetof(SkillRecord, level) == 44, "skill learned level");
#endif

extern SkillBank pSkill;

#endif
