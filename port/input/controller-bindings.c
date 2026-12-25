/*
 * Pure controller-binding policy: layout tables, text config parsing, analog
 * trigger/stick hysteresis and press/hold resolution. No SDL and no device
 * state, so the same policy serves the SDL loop and the probes.
 *
 * Original behaviour it reproduces: the Android gamepad physical positions from
 * the APK, as on the GameSir X2s Type-C. Skill3-context keeps
 * the APK B route (skill in the field, back in menus, skip in cutscenes). This
 * is host input policy, not a recovered ELF function.
 *
 * Invariants:
 *   - The host keeps input ownership: a binding only names an action, and the
 *     SDL glue decides when it becomes an event.
 *   - Standard layout is the default; the classic layout stays opt-in.
 *   - A parsed profile must keep controls reachable (press or hold) or menu/back
 *     on a press, so the player cannot lock themselves out of the menu.
 *   - Hold fires once per press, and release does not also fire Press when Hold
 *     already fired.
 *   - Limits are enforced while parsing (hold_ms 400..1500, deadzone 20/35/50)
 *     rather than clamped silently later.
 */
#include "controller-bindings.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Config-file vocabulary. These names are part of the saved controller.cfg, so
   they are not free to change with an internal rename. */
static const char *const button_names[WINE_PAD_BUTTON_COUNT] = {
    "a", "b", "x", "y", "lb", "rb", "lt", "rt", "l3", "r3", "start", "select"};
static const char *const action_names[WINE_PAD_ACTION_COUNT] = {
    "none", "attack", "confirm", "back", "menu", "skill1", "skill2", "skill3", "skill4", "skill5",
    "skill3-context", "bar-switch", "inventory", "equipment", "skills", "journal", "save", "map", "pause",
    "controls"};

const char *wine_pad_button_name(WinePadButton button) {
    return button < WINE_PAD_BUTTON_COUNT ? button_names[button] : "?";
}
const char *wine_pad_action_name(WinePadAction action) {
    return action < WINE_PAD_ACTION_COUNT ? action_names[action] : "?";
}

void wine_pad_layout(WinePadConfig *config, WinePadLayout layout) {
    if (!config) return;
    memset(config, 0, sizeof(*config));
    config->layout = layout;
    config->hold_ms = 800;
    config->deadzone = 35;
    WinePadBinding *b = config->buttons;
    if (layout == WINE_PAD_LAYOUT_CLASSIC) {
        /* The earlier Linux layout: every button is a single press action. */
        b[WINE_PAD_A] = (WinePadBinding){WINE_PAD_CONFIRM, WINE_PAD_NONE};
        b[WINE_PAD_B] = (WinePadBinding){WINE_PAD_BACK, WINE_PAD_NONE};
        b[WINE_PAD_X] = (WinePadBinding){WINE_PAD_ATTACK, WINE_PAD_NONE};
        b[WINE_PAD_Y] = (WinePadBinding){WINE_PAD_BAR_SWITCH, WINE_PAD_NONE};
        b[WINE_PAD_LB] = (WinePadBinding){WINE_PAD_SKILL_1, WINE_PAD_NONE};
        b[WINE_PAD_RB] = (WinePadBinding){WINE_PAD_SKILL_2, WINE_PAD_NONE};
        b[WINE_PAD_LT] = (WinePadBinding){WINE_PAD_SKILL_3, WINE_PAD_NONE};
        b[WINE_PAD_RT] = (WinePadBinding){WINE_PAD_SKILL_4, WINE_PAD_NONE};
        b[WINE_PAD_R3] = (WinePadBinding){WINE_PAD_SKILL_5, WINE_PAD_NONE};
        b[WINE_PAD_L3] = (WinePadBinding){WINE_PAD_MAP, WINE_PAD_NONE};
        b[WINE_PAD_START] = (WinePadBinding){WINE_PAD_MENU, WINE_PAD_NONE};
        b[WINE_PAD_SELECT] = (WinePadBinding){WINE_PAD_PAUSE, WINE_PAD_NONE};
        return;
    }
    /* Standard Android / GameSir physical button positions. */
    b[WINE_PAD_A] = (WinePadBinding){WINE_PAD_ATTACK, WINE_PAD_NONE};
    b[WINE_PAD_B] = (WinePadBinding){WINE_PAD_SKILL_3_CONTEXT, WINE_PAD_NONE};
    b[WINE_PAD_X] = (WinePadBinding){WINE_PAD_SKILL_1, WINE_PAD_NONE};
    b[WINE_PAD_Y] = (WinePadBinding){WINE_PAD_SKILL_2, WINE_PAD_NONE};
    b[WINE_PAD_LB] = (WinePadBinding){WINE_PAD_BAR_SWITCH, WINE_PAD_NONE};
    b[WINE_PAD_RB] = (WinePadBinding){WINE_PAD_SKILL_4, WINE_PAD_NONE};
    b[WINE_PAD_LT] = (WinePadBinding){WINE_PAD_NONE, WINE_PAD_NONE};
    b[WINE_PAD_RT] = (WinePadBinding){WINE_PAD_SKILL_5, WINE_PAD_NONE};
    b[WINE_PAD_SELECT] = (WinePadBinding){WINE_PAD_INVENTORY, WINE_PAD_JOURNAL};
    b[WINE_PAD_START] = (WinePadBinding){WINE_PAD_MENU, WINE_PAD_CONTROLS};
    b[WINE_PAD_L3] = (WinePadBinding){WINE_PAD_SAVE, WINE_PAD_EQUIPMENT};
    b[WINE_PAD_R3] = (WinePadBinding){WINE_PAD_MAP, WINE_PAD_SKILLS};
}

static bool lookup(const char *const *names, unsigned count, const char *name, unsigned *index) {
    for (unsigned i = 0; i < count; i++)
        if (!strcmp(names[i], name)) { *index = i; return true; }
    return false;
}
/* Parsing and writing share the same lower-cased vocabulary, so a written
   profile parses back to the same layout. */
static char *trim(char *s) {
    while (isspace((unsigned char)*s)) s++;
    char *end = s + strlen(s);
    while (end > s && isspace((unsigned char)end[-1])) *--end = 0;
    for (char *p = s; *p; p++) *p = (char)tolower((unsigned char)*p);
    return s;
}

bool wine_pad_config_parse(WinePadConfig *config, const char *text, char *error, size_t error_size) {
    if (!config || !text) return false;
    WinePadConfig next = *config;
    unsigned line_number = 0;
    for (const char *line = text; *line;) {
        const char *end = strchr(line, '\n');
        size_t length = end ? (size_t)(end - line) : strlen(line);
        char buffer[256];
        line_number++;
        if (length >= sizeof(buffer)) { snprintf(error, error_size, "line %u is too long", line_number); return false; }
        memcpy(buffer, line, length); buffer[length] = 0;
        line = end ? end + 1 : line + length;
        char *comment = strchr(buffer, '#'); if (comment) *comment = 0;
        char *body = trim(buffer);
        if (!*body) continue;
        char *equals = strchr(body, '=');
        if (!equals) { snprintf(error, error_size, "line %u: expected name = value", line_number); return false; }
        *equals = 0;
        char *key = trim(body), *value = trim(equals + 1);
        unsigned index;
        if (!strcmp(key, "layout")) {
            if (!strcmp(value, "standard")) wine_pad_layout(&next, WINE_PAD_LAYOUT_STANDARD);
            else if (!strcmp(value, "classic")) wine_pad_layout(&next, WINE_PAD_LAYOUT_CLASSIC);
            else { snprintf(error, error_size, "line %u: unknown layout '%s'", line_number, value); return false; }
        } else if (!strcmp(key, "hold_ms")) {
            long ms = strtol(value, NULL, 10);
            if (ms < 400 || ms > 1500) { snprintf(error, error_size, "line %u: hold_ms must be 400..1500", line_number); return false; }
            next.hold_ms = (uint32_t)ms;
        } else if (!strcmp(key, "deadzone")) {
            long percent = strtol(value, NULL, 10);
            if (percent != 20 && percent != 35 && percent != 50) {
                snprintf(error, error_size, "line %u: deadzone must be 20, 35 or 50", line_number); return false;
            }
            next.deadzone = (unsigned)percent;
        } else if (lookup(button_names, WINE_PAD_BUTTON_COUNT, key, &index)) {
            char *comma = strchr(value, ',');
            if (comma) *comma = 0;
            unsigned press, hold = WINE_PAD_NONE;
            if (!lookup(action_names, WINE_PAD_ACTION_COUNT, trim(value), &press) ||
                (comma && !lookup(action_names, WINE_PAD_ACTION_COUNT, trim(comma + 1), &hold))) {
                snprintf(error, error_size, "line %u: unknown action for '%s'", line_number, key); return false;
            }
            next.buttons[index] = (WinePadBinding){(WinePadAction)press, (WinePadAction)hold};
        } else {
            snprintf(error, error_size, "line %u: unknown setting '%s'", line_number, key); return false;
        }
    }
    /* Keep the controls reference reachable, as the APK keeps one settings binding. */
    bool reachable = false;
    for (unsigned i = 0; i < WINE_PAD_BUTTON_COUNT; i++)
        reachable = reachable || next.buttons[i].press == WINE_PAD_CONTROLS || next.buttons[i].hold == WINE_PAD_CONTROLS ||
                    next.buttons[i].press == WINE_PAD_MENU || next.buttons[i].press == WINE_PAD_BACK;
    if (!reachable) { snprintf(error, error_size, "no button opens the menu, back or controls"); return false; }
    *config = next;
    return true;
}

/* Trigger hysteresis matches the stick: engage high, release low, so a finger
   resting near the threshold does not chatter. */
bool wine_pad_trigger(WinePadState *state, unsigned trigger, int value) {
    if (!state || trigger > 1) return false;
    if (state->trigger_engaged[trigger]) state->trigger_engaged[trigger] = value > 32767 / 5;          /* 20% */
    else state->trigger_engaged[trigger] = value > (32767 * 35) / 100;                                 /* 35% */
    return state->trigger_engaged[trigger];
}
int wine_pad_stick_engage(const WinePadConfig *config) {
    unsigned percent = config && config->deadzone ? config->deadzone : 35;
    return (int)((32767u * percent) / 100u);
}
int wine_pad_stick_release(const WinePadConfig *config) { return wine_pad_stick_engage(config) * 6 / 10; }

/* Press/hold resolution as a pure state machine over the pressed bits; the
   caller supplies the timestamp so the same step runs in the SDL loop and the
   deterministic probes. */
size_t wine_pad_step(const WinePadConfig *config, WinePadState *state, uint16_t pressed, uint64_t now,
                     WinePadAction *actions, size_t capacity) {
    if (!config || !state || !actions) return 0;
    size_t count = 0;
    for (unsigned i = 0; i < WINE_PAD_BUTTON_COUNT; i++) {
        uint16_t bit = (uint16_t)(1u << i);
        const WinePadBinding *b = &config->buttons[i];
        bool down = (pressed & bit) != 0, was = (state->held & bit) != 0;
        if (down && !was) {
            state->held |= bit; state->hold_fired &= (uint16_t)~bit; state->pressed_at[i] = now;
            if (b->hold == WINE_PAD_NONE && b->press != WINE_PAD_NONE && count < capacity) actions[count++] = b->press;
        } else if (down && was) {
            if (b->hold != WINE_PAD_NONE && !(state->hold_fired & bit) && now - state->pressed_at[i] >= config->hold_ms) {
                state->hold_fired |= bit;
                if (count < capacity) actions[count++] = b->hold;
            }
        } else if (!down && was) {
            state->held &= (uint16_t)~bit;
            if (b->hold != WINE_PAD_NONE && !(state->hold_fired & bit) && b->press != WINE_PAD_NONE && count < capacity)
                actions[count++] = b->press;
            state->hold_fired &= (uint16_t)~bit;
        }
    }
    return count;
}

/* Forgetting held buttons after focus loss or unplug must not emit actions. */
void wine_pad_reset(WinePadState *state) {
    if (!state) return;
    state->held = 0; state->hold_fired = 0;
    state->trigger_engaged[0] = state->trigger_engaged[1] = false;
}

/* Write a complete profile so later layout defaults cannot override a saved swap. */
bool wine_pad_config_write(const WinePadConfig *config, const char *path, char *error, size_t size) {
    char temporary[4128];
    int length = snprintf(temporary, sizeof(temporary), "%s.tmp", path);
    if (length < 0 || (size_t)length >= sizeof(temporary)) {
        snprintf(error, size, "Controller config path is too long");
        return false;
    }
    FILE *file = fopen(temporary, "wb");
    bool ok = file != NULL;
    if (file) {
        if (fprintf(file, "layout = %s\nhold_ms = %u\ndeadzone = %u\n",
                    config->layout == WINE_PAD_LAYOUT_CLASSIC ? "classic" : "standard",
                    config->hold_ms, config->deadzone) < 0)
            ok = false;
        for (unsigned i = 0; i < WINE_PAD_BUTTON_COUNT; i++) {
            if (fprintf(file, "%s = %s, %s\n", button_names[i],
                        action_names[config->buttons[i].press], action_names[config->buttons[i].hold]) < 0)
                ok = false;
        }
        if (fclose(file))
            ok = false;
    }
    if (ok && !rename(temporary, path))
        return true;
    remove(temporary);
    snprintf(error, size, "Could not save controller.cfg");
    return false;
}
