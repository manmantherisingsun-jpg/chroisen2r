typedef struct {
    unsigned char unk_0000[8];
    unsigned short npc;
    unsigned char unk_000a[12];
    unsigned char kind;
    unsigned char unk_0017[16];
    unsigned char collected;
    unsigned char unk_0028;
    unsigned char required;
    unsigned char unk_002a[486];
} QuestRecord;
_Static_assert(sizeof(QuestRecord) == 528, "guest quest stride");
extern QuestRecord Quest[];
/* IsCompleteQuestCondition 0x7dd9c, 68 bytes */
/* NPC condition or collected count. */
int IsCompleteQuestCondition(int slot, int npc) {
    if (Quest[slot].kind == 1) {
        unsigned id = Quest[slot].npc;
        if (npc == id || id - 996U <= 3) {
            return 1;
        }
    }
    return Quest[slot].collected == Quest[slot].required;
}
