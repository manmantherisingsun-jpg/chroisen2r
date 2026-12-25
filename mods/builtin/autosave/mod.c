/* Debounced save policy. Commands use the engine's SAVE transaction and refusal rules. */
#define C2R_BUILTIN_ID autosave
#include "../../api/chroisen2r_mod.h"
#include <stdbool.h>
#include <stddef.h>

static C2rModApi api;
static bool pending;
static bool saved_once;
static uint64_t last_saved_ms;
static uint64_t timer_base_ms;
static bool dungeon_was_active;

/* Require both the autosave mod and the named trigger setting to be enabled. */
static bool setting(const char *name) {
    return api.c2r_enabled(api.mod_id) && api.c2r_setting(api.mod_id, name);
}

/* Queue an autosave for an enabled map, level or quest trigger. Handles "map_changed", "level_up",
   "quest_rewarded". */
static void request(void *payload, void *user) {
    (void)payload;
    if (setting(user))
        pending = true;
}

/* Run queued saves only in an unblocked field frame, preserving the ten-second debounce. Handles
   "frame". */
static void frame(void *payload, void *user) {
    (void)user;
    C2rFrame *tick = payload;
    uint64_t now = tick->now_ms;
    if (dungeon_was_active && !tick->dungeon_active && setting("dungeon"))
        pending = true;
    dungeon_was_active = tick->dungeon_active;
    if (!setting("timer"))
        timer_base_ms = now;
    if (!api.c2r_enabled(api.mod_id))
        return;
    static const unsigned minutes[] = {5, 10, 15};
    unsigned interval = api.c2r_setting(api.mod_id, "interval");
    uint64_t duration = (uint64_t)minutes[interval < 3 ? interval : 0] * 60000u;
    if (setting("timer") && now >= timer_base_ms && now - timer_base_ms >= duration) {
        timer_base_ms = now;
        pending = true;
    }
    if (!pending || !tick->loaded || !tick->ended || tick->menu != 2 || tick->popup || tick->blocked || tick->fading)
        return;
    if (saved_once && now >= last_saved_ms && now - last_saved_ms < 10000u)
        return;
    pending = false;
    if (!api.c2r_game_save())
        return;
    saved_once = true;
    last_saved_ms = now;
    timer_base_ms = now;
    tick->saved = 1;
    if (setting("notify"))
        api.c2r_game_notice("Autosaved", 2);
}

/* Register autosave frame processing and the map, level and quest triggers. */
int chroisen2r_mod_init(const C2rModApi *host) {
    if (!host || host->version != CHROISEN2R_MOD_API_VERSION)
        return 1;
    api = *host;
    api.c2r_on("frame", frame, NULL);
    api.c2r_on("map_changed", request, "map");
    api.c2r_on("level_up", request, "levelup");
    api.c2r_on("quest_rewarded", request, "quest");
    return 0;
}
