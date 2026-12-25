#ifndef MATCHING_SUB_QUEST_H
#define MATCHING_SUB_QUEST_H

/* One sub-quest an NPC offers: its quest id and display name (52 bytes). */
struct SubQuest {
    unsigned short id;
    char name[50];
};

_Static_assert(sizeof(struct SubQuest) == 52, "npc sub-quest stride");

extern struct SubQuest NPCSubQuest[];

#endif
