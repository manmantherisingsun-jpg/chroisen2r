#ifndef CHROISEN2R_MERCHANT_H
#define CHROISEN2R_MERCHANT_H

#include <stddef.h>
#include <stdint.h>

/* Included after C2rImage and C2rBindingPrompt by chroisen2r_mod.h. */
#define C2R_MERCHANT_VERSION 5u
#define C2R_MERCHANT_ITEMS 125u
#define C2R_MERCHANT_BAGS 5u

typedef enum C2rMerchantStatus {
    C2R_MERCHANT_OK = 0,
    C2R_MERCHANT_UNAVAILABLE,
    C2R_MERCHANT_STALE,
    C2R_MERCHANT_PROTECTED,
    C2R_MERCHANT_PENDING,
    C2R_MERCHANT_GOLD_LIMIT,
    C2R_MERCHANT_BUSY,
    C2R_MERCHANT_INVALID,
    C2R_MERCHANT_REFUSED,
    C2R_MERCHANT_USED,
    C2R_MERCHANT_OWNER
} C2rMerchantStatus;

typedef enum C2rMerchantProtection {
    C2R_MERCHANT_EMPTY = 1u << 0,
    C2R_MERCHANT_LOCKED = 1u << 1,
    C2R_MERCHANT_KIND = 1u << 2,
    C2R_MERCHANT_GRADE = 1u << 3,
    C2R_MERCHANT_EQUIPPED = 1u << 4,
    C2R_MERCHANT_STRENGTH = 1u << 5,
    C2R_MERCHANT_ENCHANT = 1u << 6,
    C2R_MERCHANT_PREFIX = 1u << 7,
    C2R_MERCHANT_SET = 1u << 8,
    C2R_MERCHANT_UNKNOWN = 1u << 9,
    C2R_MERCHANT_NAME = 1u << 10,
    C2R_MERCHANT_PRICE = 1u << 11
} C2rMerchantProtection;

#define C2R_MERCHANT_VALUABLE (C2R_MERCHANT_GRADE | C2R_MERCHANT_STRENGTH | \
    C2R_MERCHANT_ENCHANT | C2R_MERCHANT_PREFIX | C2R_MERCHANT_SET)

typedef struct C2rMerchantItem {
    uint32_t slot, bag, kind, id, grade, level, strength;
    /* Protection includes warning bits; eligible is the authoritative refusal verdict. */
    uint32_t occupied, eligible, protection, quantity;
    uint64_t price;
    char name[41];
    char reason[96];
} C2rMerchantItem;

typedef struct C2rMerchantSnapshot {
    uint32_t size, version;
    uint64_t session, revision, gold;
    uint32_t capacities[C2R_MERCHANT_BAGS];
    C2rMerchantItem items[C2R_MERCHANT_ITEMS];
    uint32_t active_bag, cursor, depth;
} C2rMerchantSnapshot;

typedef struct C2rSaleQuote {
    uint32_t size, version;
    uint64_t id;
    uint32_t count, valuable_count, stack_count, stack_quantity;
    uint64_t total;
} C2rSaleQuote;

typedef enum C2rMerchantOp {
    C2R_MERCHANT_SYNC = 0,
    C2R_MERCHANT_KEY,
    C2R_MERCHANT_POINTER,
    C2R_MERCHANT_DRAW,
    C2R_MERCHANT_ACTION /* Original Sell/confirmation owner, one fresh activation. */
} C2rMerchantOp;

typedef enum C2rMerchantPointerPhase {
    C2R_MERCHANT_POINTER_DOWN = 0,
    C2R_MERCHANT_POINTER_MOVE,
    C2R_MERCHANT_POINTER_UP,
    C2R_MERCHANT_POINTER_WHEEL
} C2rMerchantPointerPhase;

/* All pointers and callbacks are borrowed for this handler only. The host binds
   callback authority to the currently dispatched enabled package. Copy display
   rows/quote values if needed; never retain context, image or callbacks. */
typedef struct C2rMerchantEvent {
    uint32_t size, version;
    C2rMerchantOp op;
    int width, height;
    uint64_t resize_generation;
    int key, down, up, repeat;
    C2rMerchantPointerPhase pointer_phase;
    int x, y, wheel;
    C2rImage *image;
    const C2rBindingPrompt *bindings;
    size_t binding_count;
    void *text_context;
    void (*text)(void *, const char *, int x, int y, unsigned color, unsigned alpha);
    const C2rMerchantSnapshot *snapshot;
    void *context;
    C2rMerchantStatus (*quote)(void *, uint64_t session, uint64_t revision,
                               const uint32_t *slots, size_t count, C2rSaleQuote *out);
    C2rMerchantStatus (*commit)(void *, uint64_t id, C2rSaleQuote *out);
    C2rMerchantStatus (*cancel)(void *);
    C2rMerchantStatus (*claim_modal)(void *, int claim);
    int handled;
    C2rMerchantStatus result;
    /* Version 2: original UI adapters. popup: 0 closes, 11 confirms the current
       host quote, 57 gives the original equipped-item refusal.
       Version 5: quantities are whole-stack counts; price is the full slot sale price.
       Quotes include stack counts and pieces.
       Version 4: warning bits do not prevent eligibility; quotes count valuable items. */
    unsigned popup_kind, choice;
    C2rMerchantStatus (*popup)(void *, unsigned kind);
    void *draw_context;
    void (*mark)(void *, unsigned cell);
    void (*hint)(void *, const char *text);
    /* Draw presentation: bit 0 selection active, bit 1 action enabled,
       bit 2 first-use tip, bit 3 refusal hint. Action keys 36: hold/focus mark, 37: button. */
    unsigned presentation;
    uint64_t now_ms;

} C2rMerchantEvent;

#endif
