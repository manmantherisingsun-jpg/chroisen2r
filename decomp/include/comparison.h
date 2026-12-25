#ifndef MATCHING_COMPARISON_H
#define MATCHING_COMPARISON_H

struct Comparison {
    unsigned maxMana;
    unsigned mana;
    unsigned maxHealth;
    unsigned health;
    unsigned physicalAttackMin;
    unsigned physicalAttackMax;
    unsigned magicalAttackMin;
    unsigned magicalAttackMax;
    unsigned criticalRate;
    unsigned defense;
    unsigned evasion;
    unsigned hitRate;
    unsigned short baseStats[5];
    unsigned short statPoints;
    unsigned short bonusStats[5];
    unsigned char equipmentSlots[10];
};

typedef union ComparisonStorage {
    struct Comparison record;
    unsigned words[20];
    unsigned short halves[40];
    unsigned char bytes[80];
} ComparisonStorage;

_Static_assert(sizeof(struct Comparison) == 80, "comparison record extent");
_Static_assert(sizeof(ComparisonStorage) == 80, "comparison storage extent");
_Static_assert(__builtin_offsetof(struct Comparison, baseStats) == 48, "comparison base stats");
_Static_assert(__builtin_offsetof(struct Comparison, statPoints) == 58, "comparison stat points");
_Static_assert(__builtin_offsetof(struct Comparison, bonusStats) == 60, "comparison bonus stats");
_Static_assert(__builtin_offsetof(struct Comparison, equipmentSlots) == 70, "comparison equipment slots");

extern struct Comparison CompareXion;

#endif
