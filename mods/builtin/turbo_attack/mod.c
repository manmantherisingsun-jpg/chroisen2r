/* Held attack policy. The engine owns input sampling and the original attack transaction. */
#define C2R_BUILTIN_ID turbo_attack
#include "../../api/chroisen2r_mod.h"
#include <stdbool.h>
#include <string.h>

static C2rModApi api;
static bool held[C2R_INPUT_PATHS];
static bool active;
static uint32_t start;
static const unsigned cadence[] = {10, 6, 3};
static const char *const paths[] = {"keyboard", "controller", "touch"};

/* Read the current turbo-attack toggle from the host. */
static bool enabled(void) {
    return api.c2r_enabled(api.mod_id);
}

/* Track held attack per input path and clear all repeats on a release-all event. Handles
   "attack_input". */
static void attack_input(void *payload, void *user) {
    (void)user;
    const C2rAttackInput *input = payload;
    if (input->release_all) {
        memset(held, 0, sizeof(held));
        active = false;
    } else if ((unsigned)input->path < C2R_INPUT_PATHS) {
        held[input->path] = input->down && enabled() && api.c2r_setting(api.mod_id, paths[input->path]);
    }
}

/* Report a valid input path's held-attack flag through the host filter. Handles "attack_held". */
static int attack_held(int value, const int *extra, int count, void *user) {
    (void)user;
    if (count != 1 || (unsigned)extra[0] >= C2R_INPUT_PATHS)
        return value;
    return held[extra[0]];
}

/* Request repeats on the selected frame cadence, retaining the first held path's priority. Handles
   "attack_repeat". */
static int attack_repeat(int value, const int *extra, int count, void *user) {
    (void)user;
    if (count != 1)
        return value;
    if (!enabled()) {
        memset(held, 0, sizeof(held));
        active = false;
        return value;
    }
    unsigned first = C2R_INPUT_PATHS;
    for (unsigned i = 0; i < C2R_INPUT_PATHS; i++) {
        if (held[i] && !api.c2r_setting(api.mod_id, paths[i]))
            held[i] = false;
        if (held[i]) {
            first = i;
            break;
        }
    }
    if (first == C2R_INPUT_PATHS) {
        active = false;
        return value;
    }
    uint32_t frame = (uint32_t)extra[0];
    if (!active) {
        active = true;
        start = frame;
        return value;
    }
    unsigned period = cadence[api.c2r_setting(api.mod_id, "rate") % 3];
    return (frame - start) % period == 0 ? (int)first + 1 : value;
}

/* Register held-attack tracking and repeat filters after validating the host API. */
int chroisen2r_mod_init(const C2rModApi *host) {
    if (!host || host->version != CHROISEN2R_MOD_API_VERSION)
        return 1;
    api = *host;
    api.c2r_on("attack_input", attack_input, NULL);
    api.c2r_filter_int("attack_held", attack_held, NULL);
    api.c2r_filter_int("attack_repeat", attack_repeat, NULL);
    return 0;
}
