/* Bulk sell built-in: mark equipment in the original Sell grid and sell the
   marked stacks through one host transaction.

   DRAW adds marks and the hint with
   the host's callbacks, ACTION claims the modal, marks, quotes, opens popup 11
   and commits.

   Safety: eligibility, price multiplication and stack removal stay with the
   host, so this file never writes a file or calls a game owner directly. Marks
   are dropped when the merchant session or inventory revision changes, so a
   stale slot list cannot reach a quote. The quote token is cleared before the
   commit call so a refusal needs a fresh quote and confirmation, and a refused
   commit is never retried.

   Checks: `test.ts --run` drives this file with a fake host;
   pnpm mods:check validates the package layout. */
#define C2R_BUILTIN_ID bulk_sell
#include "../../api/chroisen2r_mod.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

static C2rModApi api;
/* Original one-off delivery grants must survive before their objective loads.
   Other collection items are reserved from the live quest records below. */
static const struct { unsigned kind, id, last_main; } one_off[] = {
    {33, 149, 70}
};
/* Refuse bulk sales that remove quest hand-in quantities or the protected one-off helmet. Handles
   "item_removal_policy". */
static void policy(void *payload, void *user) {
    const C2rItemRemovalEvent *e = payload;
    (void)user;
    if (!api.c2r_enabled(api.mod_id) || !api.c2r_setting(api.mod_id, "protect_quest_items") || !e ||
        e->version != C2R_ITEM_REMOVAL_VERSION || e->size < sizeof(*e) ||
        !e->snapshot || !e->requests || !e->deny ||
        e->request_count > C2R_ITEM_REMOVAL_SLOTS ||
        e->operation != C2R_ITEM_REMOVAL_BULK_SALE ||
        (e->phase != C2R_ITEM_REMOVAL_PREVIEW && e->phase != C2R_ITEM_REMOVAL_COMMIT))
        return;
    const C2rItemRemovalSnapshot *s = e->snapshot;
    if (s->version != C2R_ITEM_REMOVAL_VERSION || s->size < sizeof(*s))
        return;
    for (unsigned slot = 0; slot < C2R_ITEM_REMOVAL_SLOTS; slot++) {
        const C2rItemRemovalItem *item = &s->items[slot];
        if (!item->unlocked || !item->kind)
            continue;
        /* Count an identity once even when several inventory slots hold it. */
        bool seen = false;
        for (unsigned before = 0; before < slot; before++)
            if (s->items[before].unlocked && s->items[before].kind == item->kind &&
                s->items[before].id == item->id)
                seen = true;
        if (seen)
            continue;
        uint64_t needed = 0, carried = 0, removed = 0;
        unsigned main = s->main_progress > 190 ? 50 : s->main_progress;
        bool future_one_off = false;
        for (size_t i = 0; i < sizeof(one_off) / sizeof(*one_off); i++)
            if (item->kind == one_off[i].kind && item->id == one_off[i].id &&
                main <= one_off[i].last_main)
                future_one_off = true;
        for (unsigned i = 0; i < C2R_ITEM_REMOVAL_QUESTS; i++) {
            const C2rItemRemovalQuest *q = &s->quests[i];
            unsigned required = q->required ? q->required : 1;
            if (q->slot != i || q->id == 65535 || q->type != 5 ||
                q->kind != item->kind || q->item_id != item->id ||
                required > 255 || q->goal != required)
                continue;
            /* Collection progress is a cached inventory count, not ownership.
               Each simultaneously active hand-in needs its own quantity. */
            needed += required;
        }
        if (!needed && !future_one_off)
            continue;
        for (unsigned i = 0; i < C2R_ITEM_REMOVAL_SLOTS; i++) {
            const C2rItemRemovalItem *row = &s->items[i];
            if (!row->unlocked || row->kind != item->kind || row->id != item->id)
                continue;
            carried += row->quantity;
            for (size_t n = 0; n < e->request_count; n++)
                if (e->requests[n].slot == i)
                    removed += e->requests[n].quantity;
        }
        if (removed && (future_one_off || removed > carried || needed > carried - removed)) {
            e->deny(e->opaque_context,
                "This item is needed for a quest. Keep the required quantity.");
            return;
        }
    }
}

static int tip_checked, tip_visible;
static uint64_t tip_until;
static struct {
    int active;
    unsigned char marks[C2R_MERCHANT_ITEMS];
    uint64_t session, revision;
    C2rSaleQuote quote;
    char refusal[96];
    unsigned refusal_slot;
    uint64_t refusal_until;
} selection;

/* Dismiss the bulk-sale popup and retire its quote through the host callbacks. */
static void cancel(C2rMerchantEvent *e) {
    if (e->popup) e->popup(e->context, 0);
    if (e->cancel) e->cancel(e->context);
    memset(&selection.quote, 0, sizeof(selection.quote));
}
/* Cancel the sale and release its modal claim before clearing all marked slots. */
static void reset(C2rMerchantEvent *e) {
    cancel(e);
    if (selection.active && e->claim_modal) e->claim_modal(e->context, 0);
    memset(&selection, 0, sizeof(selection));
}
/* Collect marked inventory indices for the merchant quote and selection display. */
static unsigned slots(uint32_t out[C2R_MERCHANT_ITEMS]) {
    unsigned count = 0;
    for (unsigned i = 0; i < C2R_MERCHANT_ITEMS; i++)
        if (selection.marks[i]) out[count++] = i;
    return count;
}
/* Show the equipped-item popup or a timed refusal beside the selected merchant item. */
static void refuse_item(C2rMerchantEvent *e, const C2rMerchantItem *item) {
    if ((item->protection & C2R_MERCHANT_EQUIPPED) && e->popup) {
        e->popup(e->context,57);
        return;
    }
    snprintf(selection.refusal,sizeof(selection.refusal),"%s",item->reason[0] ? item->reason : "Item cannot be sold");
    selection.refusal_slot = e->snapshot->active_bag * 25 + e->snapshot->cursor;
    selection.refusal_until = e->now_ms + 4000;
}
/* Drive marked sales through host snapshots, fresh quotes and one-shot confirmation tokens. Handles
   "merchant". */
static void merchant(void *payload, void *user) {
    (void)user;
    C2rMerchantEvent *e = payload;
    if (!e || e->size < sizeof(*e) || e->version != C2R_MERCHANT_VERSION) return;
    const C2rMerchantSnapshot *s = e->snapshot;
    if (!api.c2r_enabled(api.mod_id) || !s || s->size < sizeof(*s) ||
        s->version != C2R_MERCHANT_VERSION || !s->session ||
        s->active_bag >= 5 || s->cursor >= 25) { reset(e); return; }
    int lost = selection.active && selection.session && selection.session != s->session;
    if (selection.session && selection.session != s->session) reset(e);
    if (lost && e->op == C2R_MERCHANT_ACTION) { e->handled = 1; return; }
    int changed = selection.session && selection.revision != s->revision;
    if (changed) {
        memset(selection.marks, 0, sizeof(selection.marks));
        cancel(e);
    }
    selection.session = s->session;
    selection.revision = s->revision;
    if (changed || s->active_bag * 25 + s->cursor != selection.refusal_slot ||
        e->now_ms >= selection.refusal_until) selection.refusal[0] = 0;
    uint32_t marked[C2R_MERCHANT_ITEMS];
    unsigned count = slots(marked);
    if (e->op == C2R_MERCHANT_DRAW) {
        if (!tip_checked) {
            tip_checked = 1;
            tip_until = e->now_ms + 7000;
            tip_visible = api.c2r_data_once && api.c2r_data_once("selection_tip") == 1;
        }
        if(e->now_ms >= tip_until)tip_visible = 0;
        e->presentation = (selection.active ? 1u : 0u) | ((!selection.active || count) ? 2u : 0u) | (tip_visible ? 4u : 0u) | (selection.refusal[0] ? 8u : 0u);
        if (selection.active && e->mark)
            for (unsigned i = 0; i < count; i++)
                if (marked[i] / 25 == s->active_bag) e->mark(e->draw_context, marked[i] % 25);
        if (e->hint) {
            char label[160];
            uint64_t total = 0;
            for (unsigned i = 0; i < count; i++) total += s->items[marked[i]].price;
            if (selection.active) snprintf(label,sizeof(label),"Sell %u (%llu Gold)",count,(unsigned long long)total);
            else snprintf(label,sizeof(label),"Select");
            e->hint(e->draw_context, selection.refusal[0] ? selection.refusal : label);
        }
        return;
    }
    if (e->op != C2R_MERCHANT_ACTION) return;
    tip_visible = 0;
    /* A revision which cancels a dialog also consumes its pending activation. */
    if (changed && e->popup_kind) { e->handled = 1; return; }
    if (e->popup_kind) {
        if (!selection.active) return;
        if (e->key != -5 && e->key != -16) return;
        e->handled = 1;
        if (e->popup_kind == 11 && e->key == -5 && e->choice == 0 && selection.quote.id) {
            uint64_t id = selection.quote.id;
            /* Retire before the host call. Refusal requires a new quote and confirmation. */
            selection.quote.id = 0;
            C2rSaleQuote result = {.size=sizeof(result),.version=C2R_MERCHANT_VERSION};
            e->result = e->commit ? e->commit(e->context,id,&result) : C2R_MERCHANT_UNAVAILABLE;
            memset(selection.marks,0,sizeof(selection.marks));
        }
        cancel(e);
        return;
    }
    if (e->key == 36) {
        e->handled = 1;
        if (!selection.active && e->claim_modal && e->claim_modal(e->context,1) == C2R_MERCHANT_OK)
            selection.active = 1;
        if (!selection.active) return;
        /* A held cell enters and marks in one activation; never opens a sale. */
        unsigned slot = s->active_bag * 25 + s->cursor;
        const C2rMerchantItem *item = &s->items[slot];
        if (s->cursor < s->capacities[s->active_bag] && item->slot == slot &&
            item->occupied && item->eligible) selection.marks[slot] = 1;
        else refuse_item(e,item);
        return;
    }
    if (e->key == 35 || e->key == 37) {
        e->handled = 1;
        if (!selection.active) {
            if (e->claim_modal && e->claim_modal(e->context,1) == C2R_MERCHANT_OK)
                selection.active = 1;
        } else if (!count) { if (e->key == 35) reset(e); }
        else {
            C2rSaleQuote quote = {.size=sizeof(quote),.version=C2R_MERCHANT_VERSION};
            e->result = e->quote ? e->quote(e->context,s->session,s->revision,marked,count,&quote) : C2R_MERCHANT_UNAVAILABLE;
            if (e->result == C2R_MERCHANT_OK && quote.id && quote.count == count &&
                quote.version == C2R_MERCHANT_VERSION && quote.size >= sizeof(quote)) {
                selection.quote = quote;
                if (!e->popup || e->popup(e->context,11) != C2R_MERCHANT_OK) cancel(e);
            } else cancel(e);
        }
    } else if (selection.active && e->key == -16) {
        e->handled = 1;
        reset(e);
    } else if (selection.active && e->key == -5 && s->depth == 3) {
        e->handled = 1;
        unsigned slot = s->active_bag * 25 + s->cursor;
        const C2rMerchantItem *item = &s->items[slot];
        if (s->cursor < s->capacities[s->active_bag] && item->slot == slot &&
            item->occupied && item->eligible) selection.marks[slot] ^= 1;
        else refuse_item(e,item);
    }
}
/* Reset bulk-sale selection and register merchant and quest-item protection callbacks. */
int chroisen2r_mod_init(const C2rModApi *host) {
    if (!host || host->version != CHROISEN2R_MOD_API_VERSION || !host->c2r_on || !host->c2r_enabled || !host->c2r_setting) return 1;
    api = *host;
    tip_checked = tip_visible = 0;
    tip_until = 0;
    memset(&selection,0,sizeof(selection));
    api.c2r_on("merchant",merchant,NULL);
    api.c2r_on("item_removal_policy",policy,NULL);
    return 0;
}
