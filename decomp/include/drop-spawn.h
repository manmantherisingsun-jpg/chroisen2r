#ifndef MATCHING_DROP_SPAWN_H
#define MATCHING_DROP_SPAWN_H
/* Input record built by both original drop producers (54 bytes).
   Output pool ownership and timer interpretation remain separate. */
struct DropSpawnRecord {
    unsigned short x, y, timer;
    char name[40];
    unsigned char kind, unk_2f, number, grade;
    unsigned char unk_32, prefix, prefixValue[2];
};
_Static_assert(sizeof(struct DropSpawnRecord) == 54, "drop spawn size");
_Static_assert(__builtin_offsetof(struct DropSpawnRecord, name) == 6, "drop spawn name");
_Static_assert(__builtin_offsetof(struct DropSpawnRecord, kind) == 46, "drop spawn kind");
_Static_assert(__builtin_offsetof(struct DropSpawnRecord, number) == 48, "drop spawn number");
_Static_assert(__builtin_offsetof(struct DropSpawnRecord, grade) == 49, "drop spawn grade");
void AddDropItem(struct DropSpawnRecord *item, int x, int y);
#endif
