#ifndef MATCHING_DROP_TABLES_H
#define MATCHING_DROP_TABLES_H

/* The three drop tables InitDropRate loads (data/ndrop1.dat, ndrop2.dat, mdrop.dat) and DropItemInEnemyDead rolls
   against: per drop group a chance and weights over equipment and item grades, and the material table. */
enum {
    DROP_GROUPS = 6,
    MATERIAL_KINDS = 50
};

typedef struct EquipmentDropRow {
    unsigned char chance;
    unsigned char weights[15];
} EquipmentDropRow;

typedef struct ItemDropRow {
    unsigned char chance;
    unsigned char weights[11];
} ItemDropRow;

typedef struct MaterialDropBank {
    unsigned char chance[DROP_GROUPS];
    unsigned char firstItem[MATERIAL_KINDS];
    unsigned char count[MATERIAL_KINDS];
} MaterialDropBank;

_Static_assert(sizeof(EquipmentDropRow) == 16, "equipment drop stride");
_Static_assert(sizeof(ItemDropRow) == 12, "item drop stride");
_Static_assert(sizeof(MaterialDropBank) == 106, "material drop bank");

extern EquipmentDropRow NDrop1[DROP_GROUPS];
extern ItemDropRow NDrop2[DROP_GROUPS];
extern MaterialDropBank MDrop;

#endif
