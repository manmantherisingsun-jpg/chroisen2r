#if defined(C2R_ONLINE_SERVICES) && !defined(C2R_OFFLINE_BUILD)
#define C2R_BUILTIN_ID online_services
#include "../../api/chroisen2r_mod.h"

static C2rModApi api;
/* Allow the optional title service entry only for the zero-argument enabled-mod query. Handles
   "title_online_access". */
static int online_access(int value, const int *extra, int count, void *user) {
    (void)extra; (void)user;
    return count == 0 && api.c2r_enabled(api.mod_id) ? 1 : value;
}
/* Register the optional title-entry policy after validating the host API. */
int chroisen2r_mod_init(const C2rModApi *host) {
    if (!host || host->version != CHROISEN2R_MOD_API_VERSION) return 1;
    api = *host;
    api.c2r_filter_int("title_online_access", online_access, NULL);
    return 0;
}
#endif
