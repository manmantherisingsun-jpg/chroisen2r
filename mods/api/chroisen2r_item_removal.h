#ifndef CHROISEN2R_ITEM_REMOVAL_H
#define CHROISEN2R_ITEM_REMOVAL_H
#include <stddef.h>
#include <stdint.h>

#define C2R_ITEM_REMOVAL_VERSION 1
#define C2R_ITEM_REMOVAL_SLOTS 125
#define C2R_ITEM_REMOVAL_QUESTS 8
#define C2R_ITEM_REMOVAL_REASON_SIZE 160

typedef enum C2rItemRemovalOperation {
    C2R_ITEM_REMOVAL_SALE = 1,
    C2R_ITEM_REMOVAL_DISCARD = 2,
    C2R_ITEM_REMOVAL_BULK_SALE = 3
} C2rItemRemovalOperation;
typedef enum C2rItemRemovalPhase {
    C2R_ITEM_REMOVAL_PREVIEW = 1,
    C2R_ITEM_REMOVAL_COMMIT = 2
} C2rItemRemovalPhase;

typedef struct C2rItemRemovalItem {
    uint32_t slot, kind, id, quantity, unlocked;
} C2rItemRemovalItem;
typedef struct C2rItemRemovalQuest {
    uint32_t slot, id, type, kind, item_id, required, goal, progress;
} C2rItemRemovalQuest;
typedef struct C2rItemRemovalRequest {
    uint32_t slot, quantity;
} C2rItemRemovalRequest;
typedef struct C2rItemRemovalSnapshot {
    uint32_t size, version, main_progress;
    C2rItemRemovalItem items[C2R_ITEM_REMOVAL_SLOTS];
    C2rItemRemovalQuest quests[C2R_ITEM_REMOVAL_QUESTS];
} C2rItemRemovalSnapshot;

/* "item_removal_policy": synchronous, borrowed read-only views. Never retain any
   pointer, including deny/context. Native C is trusted, not sandboxed. deny only
   latches refusal; there is no allow/reset operation. The first reason is copied
   into bounded private host storage. Lua receives informational copied values,
   without a veto callback or a closure referring to this event. */
typedef struct C2rItemRemovalEvent {
    uint32_t size, version, operation, phase;
    const C2rItemRemovalSnapshot *snapshot;
    const C2rItemRemovalRequest *requests;
    size_t request_count;
    void *opaque_context;
    void (*deny)(void *opaque_context, const char *reason);
} C2rItemRemovalEvent;
#endif
