/* Host shortcut policy. Core navigation and controller provenance stay independent. */
#define C2R_BUILTIN_ID keyboard_shortcuts
#include "../../api/chroisen2r_mod.h"

static C2rModApi api;

static const C2rInputAction actions[] = {
    {"attack", "Attack", "A"},
    {"skill1", "Skill 1", "1"},
    {"skill2", "Skill 2", "2"},
    {"skill3", "Skill 3", "3"},
    {"skill4", "Skill 4", "4"},
    {"skill5", "Skill 5", "5"},
    {"bar-switch", "Switch skill bar", "`"},
    {"journal", "Quest journal", "J"},
    {"map", "Map", "M"},
    {"details-labels-news", "Details / map labels / skip scene", "L"},
    {"zoom-out", "Map zoom out", "-"},
    {"zoom-in", "Map zoom in", "="},
    {"menu", "Main menu", "Tab"},
    {"pause", "Pause", "P"},
    {"controls", "Controls reference", "F1"},
    {"up", "Up", "Up"},
    {"down", "Down", "Down"},
    {"left", "Left", "Left"},
    {"right", "Right", "Right"},
    {"confirm", "Confirm", "Return"},
    {"confirm-alt", "Confirm (second key)", "Space"},
    {"back", "Back (reserved)", "Escape"},
    {"back-alt", "Back (reserved)", "Backspace"},
    {"device-back", "Device Back (reserved)", "AC Back"},
    {"quit-ctrl", "Quit (with Ctrl)", "Q"},
};

/* Allow shortcuts when enabled or when the host explicitly preserves their input provenance.
   Handles "input_shortcuts", "input_accept". */
static int input_policy(int value, const int *extra, int count, void *user) {
    (void)user;
    if ((count == 1 && extra[0]) || api.c2r_enabled(api.mod_id))
        return 1;
    return value;
}

/* Publish keyboard action defaults and register shortcut acceptance filters. */
int chroisen2r_mod_init(const C2rModApi *host) {
    if (!host || host->version != CHROISEN2R_MOD_API_VERSION)
        return 1;
    api = *host;
    if (!api.c2r_input_actions("keyboard", actions, sizeof(actions) / sizeof(*actions)))
        return 1;
    api.c2r_filter_int("input_shortcuts", input_policy, NULL);
    api.c2r_filter_int("input_accept", input_policy, NULL);
    return 0;
}
