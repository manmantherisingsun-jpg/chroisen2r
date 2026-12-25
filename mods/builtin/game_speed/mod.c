/* Scale complete native requests once; never edit simulation state. */
#define C2R_BUILTIN_ID game_speed
#include "../../api/chroisen2r_mod.h"
#include <stdint.h>
#include <string.h>

static C2rModApi api;

/* Scale a complete eligible field tick request, preserving the original 32-bit delay sum. Handles
   "game_tick_period_ms". */
static int tick_period(int value, const int *extra, int count, void *user) {
    (void)user;
    if (!api.c2r_enabled(api.mod_id) || !extra || count != 6 || value <= 0)
        return value;
    if (extra[0] != 2 || extra[1] < 0 || extra[1] > 6 ||
        extra[2] != 100 - 15 * extra[1] || extra[4] != 1 || extra[5] != 1)
        return value;
    /* Native addition wraps at 32 bits, including signed FrameDelay. */
    if ((uint32_t)extra[2] + (uint32_t)extra[3] != (uint32_t)value)
        return value;
    unsigned percent = api.c2r_setting(api.mod_id, "percent");
    if (percent < 100 || percent > 200 || percent == 100)
        return value;
    uint64_t scaled = ((uint64_t)value * 100 + percent / 2) / percent;
    return scaled < 1 ? 1 : (int)scaled;
}

/* Read or persist game speed only within both the public bounds and 100-200 percent. Handles
   "setting". */
static void setting(void *payload, void *user) {
    (void)user;
    C2rSceneEvent *event = payload;
    if (!event || !event->mod_id || strcmp(event->mod_id, api.mod_id) ||
        !event->setting || strcmp(event->setting, "percent"))
        return;
    if (event->operation == C2R_SETTING_READ) {
        event->handled = 1;
        event->value = api.c2r_setting(api.mod_id, "percent");
        event->result = 1;
    } else if (event->operation == C2R_SETTING_WRITE) {
        event->handled = 1;
        event->result = 0;
        C2rSettingBounds bounds;
        if (api.c2r_setting_bounds(api.mod_id, "percent", &bounds) && bounds.step &&
            event->value >= 100 && event->value <= 200 &&
            event->value >= bounds.minimum && event->value <= bounds.maximum &&
            (event->value - bounds.minimum) % bounds.step == 0)
            event->result = api.c2r_store_setting(api.mod_id, "percent", event->value,
                event->error, event->error_size);
    }
}

/* Register speed settings and the native tick-period filter after validating the host API. */
int chroisen2r_mod_init(const C2rModApi *host) {
    if (!host || host->version != CHROISEN2R_MOD_API_VERSION)
        return 1;
    api = *host;
    api.c2r_on("setting", setting, NULL);
    api.c2r_filter_int("game_tick_period_ms", tick_period, NULL);
    return 0;
}
