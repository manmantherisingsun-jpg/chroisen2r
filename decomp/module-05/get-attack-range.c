#include "../include/entity.h"

/* enmkinda is 66 rows of 30 bytes. From +10 a row holds ten attack ranges as
 * {reach, span} byte pairs; the ten leading bytes are not read by any matched
 * function. Retail indexes the pair as a two-element array and re-reads the
 * entity between the two stores, because the reach output may alias the entity
 * bytes. */
enum AttackRangeByte {
    ATTACK_RANGE_REACH,
    ATTACK_RANGE_SPAN,
    ATTACK_RANGE_BYTE_COUNT
};

typedef struct EnemyKindRow {
    unsigned char unk_0[10];
    unsigned char attackRange[10][ATTACK_RANGE_BYTE_COUNT];
} EnemyKindRow;

_Static_assert(ATTACK_RANGE_BYTE_COUNT == 2, "reach/span pair width");
_Static_assert(sizeof(EnemyKindRow) == 30, "enemy kind row stride");
_Static_assert(__builtin_offsetof(EnemyKindRow, attackRange) == 10,
               "enemy attack range table offset");

/* Row view of the kind table, as enmkinda stores it. The shared header still
 * carries `unsigned char EnemyKindData[]` for the loader's memcpy. */
extern EnemyKindRow EnemyKindData[];

/* getAttackRange 0x33ce4, 108 bytes */
void getAttackRange(int slot, unsigned short *reach, unsigned short *span) {
    Entity *entity = &gEntity.entities[slot];

    *reach = EnemyKindData[entity->kind].attackRange[entity->selectedAttack][ATTACK_RANGE_REACH];
    *span = EnemyKindData[entity->kind].attackRange[entity->selectedAttack][ATTACK_RANGE_SPAN];
    if (*reach == 255) {
        *reach = 0;
    }
}
