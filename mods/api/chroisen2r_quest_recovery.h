#ifndef CHROISEN2R_QUEST_RECOVERY_H
#define CHROISEN2R_QUEST_RECOVERY_H

#include <stdint.h>

#define C2R_QUEST_RECOVERY_VERSION 1u
#define C2R_QUEST_RECOVERY_EVENT "quest_recovery"

typedef enum C2rQuestRecoveryPhase {
    C2R_QUEST_RECOVERY_QUERY = 1
} C2rQuestRecoveryPhase;

/* Normalized copies only; main_progress is the main identity, not record+12. */
typedef struct C2rQuestRecoverySnapshot {
    uint32_t size, version;
    uint32_t main_progress;
    uint32_t type, kind, id, required, goal;
} C2rQuestRecoverySnapshot;

typedef struct C2rQuestRecoveryRule {
    uint32_t size, version;
    char key[96];
    char label[160];
    uint32_t main_progress;
    uint32_t type, kind, id, required, goal, quantity;
} C2rQuestRecoveryRule;

/* Borrowed only during dispatch. The host supplies a copied snapshot and zeroed
 * output. QUERY supplies policy only, including during confirm revalidation.
 * available=1 describes a rule, never ownership, grant admission or success.
 * The host must copy and validate output and enforce the trusted enabled owner. */
typedef struct C2rQuestRecoveryEvent {
    uint32_t size, version;
    uint32_t phase;
    C2rQuestRecoverySnapshot snapshot;
    uint32_t available;
    C2rQuestRecoveryRule rule;
} C2rQuestRecoveryEvent;

#endif
