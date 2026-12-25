#include "../include/dungeon.h"
#include "../include/entity.h"
/* Dungeon death counters. */






/* EnemyDeadIndungeon 0x2b220, 104 bytes */
void EnemyDeadIndungeon(int slot) {
    unsigned char kind = gEntity.entities[slot].type;
    if (kind == 3) {
        MyDungeon.kind12Dead++;
    } else if ((unsigned)(kind - 4) <= 3) {
        MyDungeon.kind5Dead++;
    } else if (kind == 8) {
        MyDungeon.kind3Dead++;
    } else if (kind == 13) {
        MyDungeon.bossesDead++;
    }
    MyDungeon.enemiesDead++;
}
