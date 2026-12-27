/* Map notice: a small C example. One event, one setting, one message. */
#define C2R_BUILTIN_ID map_notice /* same as the folder and mod.txt */
#include "../../api/chroisen2r_mod.h"

#include <stdio.h>

static unsigned maps;

static void on_map_changed(void *payload, void *user) {
    const C2rModApi *api = user;
    unsigned every = api->c2r_setting(api->mod_id, "every");
    char text[64];
    (void)payload; /* this event carries no data */
    maps++;
    if (!every || maps % every)
        return;
    snprintf(text, sizeof text, "Maps entered: %u", maps);
    puts(text);
    api->c2r_game_message(text);
}

/* The port calls this once at start, even when switched off. Return 0 when all is well. */
int chroisen2r_mod_init(const C2rModApi *api) {
    if (!api || api->version != CHROISEN2R_MOD_API_VERSION)
        return 1;
    api->c2r_on("map_changed", on_map_changed, (void *)api);
    return 0;
}
