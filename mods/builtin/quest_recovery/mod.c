/* Policy only: the host owns admission, confirmation and durable publication. */
#define C2R_BUILTIN_ID quest_recovery
#include "../../api/chroisen2r_mod.h"

static C2rModApi api;

static const C2rQuestRecoveryRule vetted_rule = {
    .size = sizeof(C2rQuestRecoveryRule),
    .version = C2R_QUEST_RECOVERY_VERSION,
    .key = "ralph-helmet-main70",
    .label = "Ralph's Helmet",
    .main_progress = 70,
    .type = 5,
    .kind = 33,
    .id = 149,
    .required = 1,
    .goal = 1,
    .quantity = 1
};

/* Offer Ralph's Helmet recovery only for the exact vetted quest snapshot and event version. */
static void query(void *payload, void *user) {
    C2rQuestRecoveryEvent *event = payload;
    (void)user;
    /* A short envelope cannot safely expose the output fields. */
    if (!event || event->size != sizeof(*event))
        return;
    event->available = 0;
    event->rule = (C2rQuestRecoveryRule){0};
    if (event->version != C2R_QUEST_RECOVERY_VERSION ||
        event->phase != C2R_QUEST_RECOVERY_QUERY ||
        !api.c2r_enabled(api.mod_id))
        return;
    const C2rQuestRecoverySnapshot *snapshot = &event->snapshot;
    if (snapshot->size != sizeof(*snapshot) ||
        snapshot->version != C2R_QUEST_RECOVERY_VERSION ||
        snapshot->main_progress != vetted_rule.main_progress ||
        snapshot->type != vetted_rule.type || snapshot->kind != vetted_rule.kind ||
        snapshot->id != vetted_rule.id || snapshot->required != vetted_rule.required ||
        snapshot->goal != vetted_rule.goal)
        return;
    event->rule = vetted_rule;
    event->available = 1;
}

/* Validate required host callbacks and register the vetted quest recovery policy. */
int chroisen2r_mod_init(const C2rModApi *host) {
    if (!host || host->version != CHROISEN2R_MOD_API_VERSION ||
        !host->mod_id || !host->c2r_enabled || !host->c2r_on)
        return 1;
    api = *host;
    api.c2r_on(C2R_QUEST_RECOVERY_EVENT, query, NULL);
    return 0;
}
