/* Policy for the generic host input-device filter. SDL ownership stays in the host. */
#define C2R_BUILTIN_ID controller_support
#include "../../api/chroisen2r_mod.h"

static C2rModApi api;

/* Gate gamepad acceptance on the mod toggle while leaving other input devices unchanged. Handles
   "input_device". */
static int input_device(int value, const int *extra, int count, void *user) {
    (void)user;
    if (count != 1 || extra[0] != C2R_DEVICE_GAMEPAD)
        return value;
    return api.c2r_enabled(api.mod_id);
}

/* Register controller acceptance policy after validating the host API. */
int chroisen2r_mod_init(const C2rModApi *host) {
    if (!host || host->version != CHROISEN2R_MOD_API_VERSION)
        return 1;
    api = *host;
    api.c2r_filter_int("input_device", input_device, NULL);
    return 0;
}
