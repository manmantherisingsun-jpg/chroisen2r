/* Quest payout policy; the engine owns the atomic wallet and checkpoint transaction. */
#define C2R_BUILTIN_ID quest_chro_rewards
#include "../../api/chroisen2r_mod.h"

static C2rModApi api;

/* Choose Chro payout by main or side quest progress, clamping out-of-range quest IDs. */
static unsigned amount(int side, unsigned id) {
    if (side) {
        if (id >= 195)
            id = 194;
        return id < 30 ? 1 : id < 120 ? 3 : 5;
    }
    if (id >= 173)
        id = 172;
    return id < 20 ? 1 : id < 160 ? 3 : id < 172 ? 5 : 0;
}

/* Grant Chro only for an enabled first-time quest completion through the host wallet API. Handles
   "quest_completed". */
static void completed(void *payload, void *user) {
    (void)user;
    const C2rQuestCompleted *quest = payload;
    if (!api.c2r_enabled(api.mod_id) || !quest->first_time)
        return;
    unsigned reward = amount(quest->side, quest->id);
    if (reward)
        api.c2r_game_add_chro((int)reward);
}

/* Report quest Chro amounts, applying the mod toggle only to the reward-policy query. Handles
   "quest_chro_amount", "quest_chro_reward". */
static int query(int value, const int *extra, int count, void *user) {
    if (count != 2 || (user && !api.c2r_enabled(api.mod_id)))
        return value;
    return (int)amount(extra[0], (unsigned)extra[1]);
}

/* Register quest completion payouts and informational or enabled-only reward queries. */
int chroisen2r_mod_init(const C2rModApi *host) {
    if (!host || host->version != CHROISEN2R_MOD_API_VERSION)
        return 1;
    api = *host;
    api.c2r_on("quest_completed", completed, NULL);
    api.c2r_filter_int("quest_chro_amount", query, NULL);
    api.c2r_filter_int("quest_chro_reward", query, &api);
    return 0;
}
