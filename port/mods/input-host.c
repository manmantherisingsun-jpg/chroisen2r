/* input host for the exact-source port (see input-host.h). Host code.

   What the three input mods get here (the keys and buttons behave as in 0.1.32):
   - keyboard_shortcuts: Ctrl+Q quits, F1 shows the controls screen, P pauses the field, Escape/Backspace pause
     a story scene or open the main menu from the field, Tab opens and closes the main menu, J opens the
     journal, M the map, - and = zoom the world map, L is Skip / Details / map labels (key 35), A attacks,
     1-5 use the hotbar and ` switches its page; keyboard.cfg rebinds them.
   - controller_support: the controller-bindings policy compiled in by input-pad.c, with the stick/dpad rules
     and the action routing of the gamepads section below.
   - adaptive_controls: input activity, binding prompts, the overlay payload and "hud_mask" on the field HUD.
   The original game receives the same key codes its own KeyProc handles (KeyGAMING 49/51/55/57/48 shortcuts,
   35 bar switch, 42 map, -10 save, -16 main menu, -5 attack/confirm; KeyWorldMap 51/57 zoom; EventControl 35). */
#include "input-host.h"
#include "port-mods.h"
#include "../host/backend.h"
#include "../input/controller-bindings.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>
#define C2R_PORT 1
#include "../../decomp/include/image.h"
#include "../../decomp/include/options.h"

extern int GetMenuStateVal(int which);
extern int GetMenuStateDepth(void);
extern int GetDpadFuncVal(int menu);
extern Image24 I_TouchUI[51];
extern unsigned long long port_virtual_ms(void);
extern int port_width(void); /* port/host/main.c, the canvas width */
extern const char *getDocumentFolder(void);
extern const char *port_out_dir(void);
extern const unsigned short *port_framebuffer(void);
/* port/mods/menu-title.c, the title's NEWS shortcut (weak: a build without it links). */
extern void port_menu_title_news(void) __attribute__((weak));
extern int port_menu_title_hud(int funcs) __attribute__((weak));
extern int port_menu_title_pointer(int event, int x, int y) __attribute__((weak));
extern int port_menu_title_key(int event, int code) __attribute__((weak));

enum { MODE_TOUCH = 1, MODE_CONTROLLER = 2, MODE_KEYBOARD = 3 };

static int help, paused, quitting, attackHeld, trace = -1;
static uint16_t *composed;
static size_t composedSize;

/* ---- mod switches ------------------------------------------------------------------------------- */
static int shortcuts(int controller) {
    int extra[1];
    /* keys from the controller are always admitted, with or without the keyboard mod. */
    if (controller) return 1;
    extra[0] = controller;
    return port_mods_filter_int("input_shortcuts", 0, 1, extra) != 0;
}
static int adaptive_mode(void) { return port_mods_filter_int("binding_prompt_mode", 0, 0, NULL); }
int port_input_pad_enabled(void) {
    int extra[1];
    extra[0] = C2R_DEVICE_GAMEPAD;
    return port_mods_filter_int("input_device", 0, 1, extra) != 0;
}

/* ---- keyboard schema and keyboard.cfg ------------------------------------ */
static C2rInputAction schema[C2R_INPUT_ACTION_CAPACITY];
static char bound[C2R_INPUT_ACTION_CAPACITY][32];
static size_t schemaCount;
static int configLoaded;

int port_input_actions(const char *device, const C2rInputAction *actions, size_t count) {
    size_t i;
    if (!device || strcmp(device, "keyboard") || !actions || count > C2R_INPUT_ACTION_CAPACITY) return 0;
    for (i = 0; i < count; i++) {
        schema[i] = actions[i];
        snprintf(bound[i], sizeof bound[i], "%s", actions[i].default_key);
    }
    schemaCount = count;
    configLoaded = 0;
    return 1;
}

static int same_key(const char *a, const char *b) {
    for (; *a && *b; a++, b++)
        if ((*a | 32) != (*b | 32)) return 0;
    return *a == *b;
}
static int reserved(const char *key) {
    return same_key(key, "Escape") || same_key(key, "Backspace") || same_key(key, "AC Back") || same_key(key, "F2");
}
static char *trim(char *s) {
    char *e;
    while (*s == ' ' || *s == '\t') s++;
    e = s + strlen(s);
    while (e > s && (e[-1] == ' ' || e[-1] == '\t' || e[-1] == '\n' || e[-1] == '\r')) *--e = 0;
    return s;
}
/* keyboard.cfg in the save folder: "action = Key" lines. A key taken from another action is swapped with this
   action's old key, so every action stays bound. */
static void load_keyboard_cfg(void) {
    char path[1024], line[256];
    FILE *f;
    configLoaded = 1;
    if (!schemaCount || !getDocumentFolder()) return;
    snprintf(path, sizeof path, "%s/keyboard.cfg", getDocumentFolder());
    if (!(f = fopen(path, "r"))) return;
    while (fgets(line, sizeof line, f)) {
        char *body = trim(line), *eq = strchr(body, '='), *name, *key;
        size_t row, i;
        if (!*body || *body == '#' || !eq) continue;
        *eq = 0;
        name = trim(body);
        key = trim(eq + 1);
        for (row = 0; row < schemaCount && strcmp(schema[row].name, name); row++) {}
        if (row == schemaCount || !*key || strlen(key) >= sizeof bound[row] || reserved(key) ||
            reserved(schema[row].default_key)) {
            fprintf(stderr, "keyboard.cfg: unknown or reserved binding ignored (%s)\n", name);
            continue;
        }
        for (i = 0; i < schemaCount; i++)
            if (same_key(bound[i], key)) snprintf(bound[i], sizeof bound[i], "%s", bound[row]);
        snprintf(bound[row], sizeof bound[row], "%s", key);
    }
    fclose(f);
}
/* A rebound physical key becomes its action's default key; a default key whose action
   was moved away becomes nothing (""). Other keys stay. */
static const char *translate(const char *name) {
    size_t i;
    if (!configLoaded) load_keyboard_cfg();
    for (i = 0; i < schemaCount; i++)
        if (same_key(bound[i], name)) return schema[i].default_key;
    for (i = 0; i < schemaCount; i++)
        if (same_key(schema[i].default_key, name)) return "";
    return name;
}

/* ---- the original game's input entry points ----------------------------------------------------------- */
/* KeyProc takes one key-down per frame (CantDoubleKey, cleared when the frame is flushed), as a finger on the
   device can: host keys queue their codes and port_input_tick delivers one per tick, before timerCallbackN. */
enum { QUEUE = 32 };
static int queue[QUEUE], queued;
static int tabTarget = -1, tabWait, closing;
static void key_code(int code) {
    if (queued < QUEUE) queue[queued++] = code;
}
static void game_state(PortGameState *s) { port_game_state(s); }
static int field_idle(const PortGameState *s) { return s->menu == 2 && !s->popup && s->ended; }
/* A held direction stops (KeyProc event 3 in the field) and a held attack key is released. */
static void release_movement(void) {
    PortGameState s;
    game_state(&s);
    if (s.menu == 2 && !s.popup) port_event(3, -1, 0);
    if (attackHeld) port_event(3, -5, 0), attackHeld = 0;
}
/* Open the main menu (KeyGAMING -16) on a page, or close it.
   KeyMainMenu takes page keys once its opening frames end (depth 1); port_input_tick walks the pages with -4
   (one per frame) and enters the page with -5. tab 0 closes the menu (-16 until it is gone). */
static void menu_tab(int tab) {
    PortGameState s;
    if (tabTarget >= 0 || closing) return;
    if (GetMenuStateVal(0) == 9) {
        closing = 8;
        return;
    }
    if (!tab) return;
    game_state(&s);
    if (!field_idle(&s) || s.fading || s.blocked) return;
    release_movement();
    key_code(-16);
    tabTarget = tab;
    tabWait = 100;
}
static void menu_tab_step(void) {
    if (queued) return;
    if (closing) {
        if (GetMenuStateVal(0) == 9) key_code(-16), closing--;
        else closing = 0;
        return;
    }
    if (tabTarget < 0) return;
    if (--tabWait < 0) tabTarget = -1;
    else if (GetMenuStateVal(0) == 9 && GetMenuStateDepth() == 1) {
        if (GetMenuStateVal(1) == tabTarget) key_code(-5), tabTarget = -1;
        else key_code(-4);
    }
}
int port_input_tick(void) {
    if (help || paused) return 1;
    menu_tab_step();
    if (queued) {
        int code = queue[0];
        memmove(queue, queue + 1, (size_t)--queued * sizeof *queue);
        if (trace > 0) fprintf(stderr, "input: game key %d (menu %d)\n", code, GetMenuStateVal(0));
        port_event(2, code, 0);
        port_event(3, code, 0);
    }
    return 0;
}

void port_input_vanilla(const char *name, int down) {
    int code = same_key(name, "Up") || same_key(name, "W")      ? -1
               : same_key(name, "Down") || same_key(name, "S")  ? -2
               : same_key(name, "Left") || same_key(name, "A")  ? -3
               : same_key(name, "Right") || same_key(name, "D") ? -4
               : same_key(name, "Z") || same_key(name, "Return") || same_key(name, "Space") ? -5 : 0;
    if (code) port_event(down ? 2 : 3, code, 0);
    else if (down && (same_key(name, "Escape") || same_key(name, "Backspace") || same_key(name, "AC Back"))) port_back();
}

static void freeze(int *flag) {
    if (!help && !paused) release_movement();
    *flag = 1;
}

/* One key with its provenance (controller keys are always admitted). Returns 1 when the key is used here. */
static int key_event(const char *name, int down, int repeat, int ctrl, int controller) {
    PortGameState s;
    const char *key = name;
    int code;
    if (same_key(key, "Space")) key = "Return";
    if (same_key(key, "Escape")) key = "Backspace";
    if (!shortcuts(controller)) {
        /* keyboard_shortcuts is off: help and pause are not reachable, nothing to do here. */
        return 0;
    }
    if (down && ctrl && same_key(key, "Q")) return quitting = 1;
    if (down && !repeat && same_key(key, "F1")) {
        if (help) help = 0;
        else freeze(&help);
        return 1;
    }
    if (help || paused) {
        if (down && (same_key(key, "Return") || same_key(key, "Backspace") || (!help && same_key(key, "P")))) {
            if (help) help = 0;
            else paused = 0;
        }
        return 1;
    }
    game_state(&s);
    if (repeat && !(same_key(key, "Up") || same_key(key, "Down") || same_key(key, "Left") || same_key(key, "Right")))
        return 1;
    if (down && same_key(key, "P")) {
        if (s.menu == 2) freeze(&paused);
        return 1;
    }
    if (down && same_key(key, "Backspace") && s.menu == 7 && !s.popup) return freeze(&paused), 1;
    /* Back (Escape/Backspace) opens the main menu from field control (KeyGAMING -16). */
    if (down && same_key(key, "Backspace") && s.menu == 2 && !s.popup && s.ended) {
        release_movement();
        key_code(-16);
        return 1;
    }
    if (same_key(key, "Tab")) {
        if (down && ((s.menu == 2 && !s.popup) || s.menu == 9)) {
            if (s.menu == 9) menu_tab(0);
            else release_movement(), key_code(-16);
        }
        return 1;
    }
    if (same_key(key, "J")) {
        if (down) menu_tab(4);
        return 1;
    }
    if (same_key(key, "M")) {
        if (down && ((s.menu == 2 && !s.popup) || s.menu == 13 || s.menu == 14 || s.menu == 15)) key_code(42);
        return 1;
    }
    if (same_key(key, "L")) {
        if (down && s.menu == 6 && port_menu_title_news) { /* the title's L opens News */
            port_menu_title_news();
            return 1;
        }
        if (down && (s.menu == 7 || s.menu == 9 || s.menu == 10 || s.menu == 11 || s.menu == 12 || s.menu == 13 ||
                     s.menu == 14 || s.menu == 15 || s.menu == 20))
            key_code(35);
        return s.menu != 6; /* on the title, L is only used when menu-title.c is linked (above) */
    }
    if (same_key(key, "-") || same_key(key, "=")) {
        if (down && (s.menu == 13 || s.menu == 14 || s.menu == 15)) key_code(same_key(key, "-") ? 51 : 57);
        return 1;
    }
    if (same_key(key, "A")) {
        if (down && s.menu == 2 && !s.popup && !attackHeld) port_event(2, -5, 0), attackHeld = 1;
        else if (!down && attackHeld) port_event(3, -5, 0), attackHeld = 0;
        return 1;
    }
    code = same_key(key, "1") ? 49 : same_key(key, "2") ? 51 : same_key(key, "3") ? 55 : same_key(key, "4") ? 57
           : same_key(key, "5") ? 48 : same_key(key, "`") ? 35 : 0;
    if (code) {
        if (down && s.menu == 2 && !s.popup) key_code(code);
        return 1;
    }
    return 0;
}

static int input_mods_active(void) {
    return port_mods_active() && (shortcuts(0) || port_input_pad_enabled() || adaptive_mode());
}

int port_input_key(const char *name, int down, int repeat, int ctrl, char *out, size_t size) {
    if (out && size) snprintf(out, size, "%s", name);
    if (!input_mods_active()) return 0;
    if (trace < 0) trace = getenv("C2R_INPUT_TRACE") != NULL;
    if (down && !repeat) port_input_activity(C2R_INPUT_KEYBOARD);
    if (shortcuts(0) && out && size) snprintf(out, size, "%s", translate(name));
    if (key_event(out && size ? out : name, down, repeat, ctrl, 0)) {
        if (trace) fprintf(stderr, "input: key %s %s used by the input host\n", name, down ? "down" : "up");
        return 1;
    }
    /* Help and pause own every key while they are up, even with the mod since switched off. */
    return help || paused;
}

int port_input_pointer(int event, int x, int y) {
    if (!help && !paused) return port_menu_title_pointer ? port_menu_title_pointer(event, x, y) : 0;
    if (event == 23 && help && x >= port_width() - 140 && y < 56) help = 0;
    return 1;
}

int port_input_frozen(void) { return help || paused; }
/* the title's LOAD GAME hold (port/mods/menu-title.c port_menu_title_key) for bound keys. */
int port_input_game_key(int event, int code) {
    return !help && !paused && port_menu_title_key ? port_menu_title_key(event, code) : 0;
}
int port_input_quit(void) { return quitting; }

/* ---- adaptive_controls ------------------------------------------------------------------------------ */
static unsigned padFamily;
static unsigned long long touchSince; /* when touch took over: the overlay fades out for 120 ms after that */
static const uint16_t *compose_frame(const uint16_t *frame, int width, int height, int force);
void port_input_activity(int path) {
    C2rInputActivity activity;
    int before;
    if (!port_mods_active()) return;
    before = adaptive_mode();
    memset(&activity, 0, sizeof activity);
    activity.path = (C2rInputPath)path;
    activity.family = padFamily;
    activity.now_ms = port_virtual_ms();
    port_mods_event("input_activity", &activity);
    /* The overlay times its fade from the first frame drawn in the new mode; the SDL loop draws one within a
       tick, headless replays only when they ask for a frame. Draw one now so both see the same fade. */
    if (before && adaptive_mode() != before) {
        if (adaptive_mode() == MODE_TOUCH) touchSince = port_virtual_ms();
        compose_frame(port_framebuffer(), port_width(), 480, 1);
    }
}

/* DrawUI's pad bits (PAD_MAIN 0x1, PAD_MAIN_ALT 0x4000, decomp/module-01/draw-special-popup.c): when the "hud_mask" filter (start
   value 1, extra = menu) clears bit 0, both movement pad positions are left out of the HUD. */
int C2R_GetDpadFuncValHud(int menu) {
    int funcs = GetDpadFuncVal(menu), extra[1];
    PortGameState s;
    if (menu == 6 && port_menu_title_hud) return port_menu_title_hud(funcs); /* the title as in 0.1.33 */
    if (!port_mods_active()) return funcs;
    /* With a popup open the HUD still draws the pad, as in 0.1.32. */
    game_state(&s);
    if (s.popup) return funcs;
    extra[0] = menu;
    if (!(port_mods_filter_int("hud_mask", 1, 1, extra) & 1)) funcs &= ~(0x1 | 0x4000);
    return funcs;
}

/* ---- gamepads ---------------------------------------------------------------------------------------- */
static WinePadConfig padConfig;
static WinePadState padState;
static unsigned padHeld, padNeutral = 1, padSelect;
static int padHorizontal, padVertical, padConfigured;
static uint64_t repeatAt[4];
static const char *const directionNames[4] = {"Up", "Right", "Down", "Left"};

static void pad_configure(void) {
    char path[1024], text[8192], error[256] = "";
    size_t n;
    FILE *f;
    padConfigured = 1;
    wine_pad_layout(&padConfig, WINE_PAD_LAYOUT_STANDARD);
    if (!getDocumentFolder()) return;
    snprintf(path, sizeof path, "%s/controller.cfg", getDocumentFolder());
    if (!(f = fopen(path, "rb"))) return;
    n = fread(text, 1, sizeof text - 1, f);
    fclose(f);
    text[n] = 0;
    if (!wine_pad_config_parse(&padConfig, text, error, sizeof error))
        fprintf(stderr, "Controller config %s ignored: %s\n", path, error), wine_pad_layout(&padConfig, WINE_PAD_LAYOUT_STANDARD);
}

static void pad_key(const char *name) {
    if (!key_event(name, 1, 0, 0, 1)) port_input_vanilla(name, 1);
    if (!key_event(name, 0, 0, 0, 1)) port_input_vanilla(name, 0);
}
static void pad_direction(unsigned index, int down, int repeat) {
    if (!key_event(directionNames[index], down, repeat, 0, 1)) port_input_vanilla(directionNames[index], down);
}

/* Pad actions reuse the keyboard paths; contextual ones read the current scene. */
static void pad_action(WinePadAction action) {
    PortGameState s;
    int field;
    game_state(&s);
    field = field_idle(&s);
    if (trace > 0) fprintf(stderr, "input: pad action %s (menu %d)\n", wine_pad_action_name(action), s.menu);
    port_input_activity(C2R_INPUT_CONTROLLER);
    if (help || paused) {
        if (action == WINE_PAD_CONTROLS) pad_key("F1");
        else if (action == WINE_PAD_PAUSE) pad_key("P");
        else if (action == WINE_PAD_ATTACK || action == WINE_PAD_CONFIRM || action == WINE_PAD_BACK ||
                 action == WINE_PAD_MENU || action == WINE_PAD_SKILL_3_CONTEXT)
            pad_key("Return");
        return;
    }
    /* Back and B skip a story scene (EventControl 35). */
    if (s.menu == 7 && !s.popup && (action == WINE_PAD_BACK || action == WINE_PAD_SKILL_3_CONTEXT)) {
        key_code(35);
        return;
    }
    switch (action) {
    case WINE_PAD_ATTACK:
        if (!field) pad_key("Return");
        else key_code(-5);
        break;
    case WINE_PAD_CONFIRM: pad_key("Return"); break;
    case WINE_PAD_BACK:
    case WINE_PAD_MENU: pad_key("Backspace"); break;
    case WINE_PAD_SKILL_1: case WINE_PAD_SKILL_2: case WINE_PAD_SKILL_3: case WINE_PAD_SKILL_4: case WINE_PAD_SKILL_5: {
        char digit[2] = {(char)('1' + (action - WINE_PAD_SKILL_1)), 0};
        if (field) pad_key(digit);
        break;
    }
    case WINE_PAD_SKILL_3_CONTEXT: pad_key(field ? "3" : "Backspace"); break;
    case WINE_PAD_BAR_SWITCH: if (field) pad_key("`"); break;
    case WINE_PAD_INVENTORY: case WINE_PAD_EQUIPMENT: case WINE_PAD_SKILLS: case WINE_PAD_JOURNAL:
        /* Select on the title opens News */
        if (s.menu == 6 && action == WINE_PAD_INVENTORY && port_menu_title_news) port_menu_title_news();
        else if (s.menu == 2 && s.ended && !s.blocked)
            menu_tab(action == WINE_PAD_INVENTORY ? 1 : action == WINE_PAD_EQUIPMENT ? 2 : action == WINE_PAD_SKILLS ? 3 : 4);
        break;
    case WINE_PAD_SAVE: if (field) key_code(-10); break;
    case WINE_PAD_MAP:
        if (field || s.menu == 13 || s.menu == 14 || s.menu == 15) pad_key("M");
        else if (s.menu == 2) pad_key("Backspace");
        break;
    case WINE_PAD_PAUSE: if (s.menu != 6) pad_key("P"); break;
    case WINE_PAD_CONTROLS: pad_key("F1"); break;
    default: break;
    }
}

/* 1 while a button whose press is Attack is down (feeds turbo_attack). */
int port_input_pad_attack_held(void) {
    unsigned i;
    if (padNeutral || help || paused || !port_input_pad_enabled()) return 0;
    for (i = 0; i < WINE_PAD_BUTTON_COUNT; i++)
        if ((padState.held >> i & 1) && padConfig.buttons[i].press == WINE_PAD_ATTACK) return 1;
    return 0;
}

static int axis_direction(int value, int previous, int engage, int keep) {
    if (value <= -engage || (previous < 0 && value < -keep)) return -1;
    if (value >= engage || (previous > 0 && value > keep)) return 1;
    return 0;
}

void port_input_pad_reset(void) {
    unsigned i;
    for (i = 0; i < 4; i++)
        if (padHeld & (1u << i)) pad_direction(i, 0, 0);
    padHeld = 0;
    padSelect = 0;
    padHorizontal = padVertical = 0;
    padNeutral = 1;
    wine_pad_reset(&padState);
}

/* One poll of the pad, from the raw state the backend read: directions (with key repeat outside the idle
   field), then the bound actions of the pressed buttons. */
void port_input_pad_update(unsigned buttons, unsigned dpad, int leftX, int leftY, int leftTrigger, int rightTrigger,
                           uint64_t now, unsigned family) {
    WinePadAction actions[WINE_PAD_BUTTON_COUNT];
    PortGameState s;
    unsigned held, i;
    uint16_t pressed = (uint16_t)(buttons & ~((1u << WINE_PAD_LT) | (1u << WINE_PAD_RT)));
    size_t count;
    int engage, keep, navigation;
    if (!port_mods_active() || !port_input_pad_enabled()) return;
    if (trace < 0) trace = getenv("C2R_INPUT_TRACE") != NULL;
    if (!padConfigured) pad_configure();
    padFamily = family;
    engage = wine_pad_stick_engage(&padConfig);
    keep = wine_pad_stick_release(&padConfig);
    padHorizontal = axis_direction(leftX, padHorizontal, engage, keep);
    padVertical = axis_direction(leftY, padVertical, engage, keep);
    /* The APK's priority: dpad up/down/left/right, then the stick's horizontal before vertical. */
    held = (dpad & 1) ? 1 : (dpad & 4) ? 4 : (dpad & 8) ? 8 : (dpad & 2) ? 2 : padHorizontal < 0 ? 8 : padHorizontal > 0 ? 2
           : padVertical < 0 ? 1 : padVertical > 0 ? 4 : 0;
    if (wine_pad_trigger(&padState, 0, leftTrigger)) pressed |= 1u << WINE_PAD_LT;
    if (wine_pad_trigger(&padState, 1, rightTrigger)) pressed |= 1u << WINE_PAD_RT;
    if (padNeutral) {
        if (!held && !pressed) padNeutral = 0, wine_pad_reset(&padState);
        return;
    }
    if ((held || pressed) && (held != padHeld || (pressed & ~padState.held))) port_input_activity(C2R_INPUT_CONTROLLER);
    game_state(&s);
    navigation = !field_idle(&s);
    for (i = 0; i < 4; i++)
        if ((padHeld & (1u << i)) && !(held & (1u << i))) pad_direction(i, 0, 0);
    for (i = 0; i < 4; i++) {
        if (!(held & (1u << i))) continue;
        if (!(padHeld & (1u << i))) pad_direction(i, 1, 0), repeatAt[i] = now + 350;
        else if (navigation && now >= repeatAt[i]) pad_direction(i, 1, 1), repeatAt[i] = now + 100;
    }
    padHeld = held;
    /* a button bound to Attack/Confirm (press on the edge, no hold binding) held on the title's LOAD GAME
       goes to port_menu_title_key instead of a press + release; wine_pad_step does not see it until it is let go. */
    for (i = 0; i < WINE_PAD_BUTTON_COUNT; i++) {
        unsigned bit = 1u << i;
        const WinePadBinding *b = &padConfig.buttons[i];
        if (padSelect & bit) {
            if (!(pressed & bit)) {
                padSelect &= ~bit;
                if (!port_input_game_key(3, -5)) port_event(3, -5, 0);
            }
            pressed &= (uint16_t)~bit;
        } else if ((pressed & bit) && !(padState.held & bit) && b->hold == WINE_PAD_NONE &&
                   (b->press == WINE_PAD_ATTACK || b->press == WINE_PAD_CONFIRM) && !help && !paused &&
                   port_input_game_key(2, -5)) {
            padSelect |= bit;
            pressed &= (uint16_t)~bit;
        }
    }
    count = wine_pad_step(&padConfig, &padState, pressed, now, actions, sizeof actions / sizeof *actions);
    for (i = 0; i < count; i++) pad_action(actions[i]);
}

/* ---- binding prompts and the overlay ------------------------------------------------------------------- */
static void binding_prompt(C2rBindingPrompt *prompt, const char *action) {
    size_t row;
    unsigned hold, button;
    int keys = shortcuts(0);
    const char *keyboardAction = !strcmp(action, "skip") ? "details-labels-news" : action;
    memset(prompt, 0, sizeof *prompt);
    snprintf(prompt->action, sizeof prompt->action, "%s", action);
    prompt->button = -1;
    snprintf(prompt->keyboard, sizeof prompt->keyboard, "--");
    snprintf(prompt->controller, sizeof prompt->controller, "--");
    if (keys && !configLoaded) load_keyboard_cfg();
    for (row = 0; row < schemaCount; row++) {
        const char *key = keys ? bound[row] : schema[row].default_key;
        if (strcmp(schema[row].name, keyboardAction)) continue;
        if (!keys && !(same_key(key, "Up") || same_key(key, "Down") || same_key(key, "Left") || same_key(key, "Right") ||
                       same_key(key, "Return") || same_key(key, "Space") || same_key(key, "Escape") ||
                       same_key(key, "Backspace") || same_key(key, "AC Back")))
            continue;
        snprintf(prompt->keyboard, sizeof prompt->keyboard, "%.63s", key);
    }
    if (!port_input_pad_enabled()) return;
    if (!padConfigured) pad_configure();
    for (hold = 0; hold < 2; hold++)
        for (button = 0; button < WINE_PAD_BUTTON_COUNT; button++) {
            WinePadAction b = hold ? padConfig.buttons[button].hold : padConfig.buttons[button].press;
            int match = !strcmp(wine_pad_action_name(b), action) ||
                        (!strcmp(action, "confirm") && b == WINE_PAD_ATTACK) ||
                        (!strcmp(action, "back") && (b == WINE_PAD_SKILL_3_CONTEXT || b == WINE_PAD_MENU)) ||
                        (!strcmp(action, "skip") && (b == WINE_PAD_SKILL_3_CONTEXT || b == WINE_PAD_BACK)) ||
                        (!strcmp(action, "skill3") && b == WINE_PAD_SKILL_3_CONTEXT);
            if (!match) continue;
            prompt->button = (int)button;
            prompt->hold = (int)hold;
            snprintf(prompt->controller, sizeof prompt->controller, "%s%s", hold ? "Hold " : "",
                     wine_pad_button_name((WinePadButton)button));
            return;
        }
}

static void overlay_draw(C2rImage *screen) {
    static const char *actions[] = {"attack", "skill1", "skill2", "skill3", "skill4", "skill5", "bar-switch", "confirm",
                                    "confirm-alt", "back", "back-alt", "menu", "save", "chro-shop", "zoom", "skip"};
    /* The five HUD buttons whose centres the overlay gets: touchPositions 9 12 18 16 11. */
    static const int hud[5] = {9, 12, 18, 16, 11};
    enum { ACTIONS = sizeof actions / sizeof *actions };
    C2rBindingPrompt bindings[ACTIONS];
    C2rOverlay overlay;
    PortGameState s;
    unsigned i;
    game_state(&s);
    for (i = 0; i < ACTIONS; i++) {
        binding_prompt(&bindings[i], actions[i]);
        /* EventControl (the story scene's key handler) ignores Back; story Skip has its own prompt. */
        if (s.menu == 7 && !s.ended && !s.popup && (!strcmp(actions[i], "back") || !strcmp(actions[i], "back-alt"))) {
            snprintf(bindings[i].keyboard, sizeof bindings[i].keyboard, "--");
            snprintf(bindings[i].controller, sizeof bindings[i].controller, "--");
            bindings[i].button = -1;
            bindings[i].hold = 0;
        }
    }
    memset(&overlay, 0, sizeof overlay);
    overlay.screen = *screen;
    overlay.now_ms = port_virtual_ms();
    overlay.field = field_idle(&s);
    overlay.family = padFamily;
    overlay.bindings = bindings;
    overlay.binding_count = ACTIONS;
    if (s.loaded) {
        int enlarged = MyOption.record.uiSide != 0;
        for (i = 0; i < 5; i++) {
            overlay.hud_centers[i][0] = MyOption.record.touchPositions[hud[i]][0];
            overlay.hud_centers[i][1] = MyOption.record.touchPositions[hud[i]][1];
        }
        /* The original HUD keeps its own layout on the port (no alternate anchors): attack at touchPositions[8],
           skills 1-5 at touchPositions[0..4], sizes of I_TouchUI 4/2 (44/42 enlarged). */
        overlay.action_layout.width = screen->width;
        overlay.action_layout.height = screen->height;
        overlay.action_layout.percent = 100;
        for (i = 0; i < 6; i++) {
            const Image24 *sprite = &I_TouchUI[enlarged ? (i ? 42 : 44) : (i ? 2 : 4)];
            overlay.action_layout.centers[i][0] = MyOption.record.touchPositions[i ? i - 1 : 8][0];
            overlay.action_layout.centers[i][1] = MyOption.record.touchPositions[i ? i - 1 : 8][1];
            overlay.action_layout.sizes[i][0] = sprite->width;
            overlay.action_layout.sizes[i][1] = sprite->height;
        }
    }
    port_mods_event("overlay_draw", &overlay);
}

/* The controls or pause screen: the frozen frame at half brightness with the screen's lines. */
static void draw_controls(C2rImage *screen) {
    static const char *lines[] = {"Arrow keys: walk / navigate; double-tap: dash",
                                  "Keyboard A: attack   1-5: skills   `: bar",
                                  "Enter or Space: confirm / interact",
                                  "Escape / Backspace: back / main menu; Tab: menu",
                                  "P: pause   F1: controls   J: journal   M: maps   L: labels",
                                  "Story Skip: L (Details / map labels / skip scene binding)",
                                  "Default pad layout (custom bindings may differ):",
                                  "Left stick / D-pad: walk / navigate; double-tap: dash",
                                  "Pad A: attack / confirm   B: skill 3 / back / skip",
                                  "Pad X/Y/R1/R2: skills 1/2/4/5   L1: bar   L2: unbound",
                                  "Pad Select: inventory (hold: journal)   Start: menu / hold controls",
                                  "Pad L3: save (hold: equip)   R3: map (hold: skills)",
                                  "Touch: direction pad to walk; double-tap a direction to dash",
                                  "Touch: right-hand attack / skill buttons; arrows switch skill bars",
                                  "Touch: HUD icons open menus, maps and Save; HP/MP opens Character",
                                  "Touch menus: tap to select, tap again to confirm; Back returns",
                                  "Ctrl+Q / window close: quit (does not save); Enter / Escape / Back: close"};
    static const char *pauseLines[] = {"Enter / Space / Escape: resume", "F1: controls    Ctrl+Q: quit",
                                       "Quitting does not automatically save."};
    size_t i, count = (size_t)screen->width * (size_t)screen->height;
    int x = screen->width / 2, y = screen->height / 2 - (help ? 200 : 65), dx;
    const char *title = help ? "Controls" : "Paused";
    for (i = 0; i < count; i++) screen->pixels[i] = (uint16_t)((screen->pixels[i] & 0xf7deu) >> 1);
    for (dx = 0; dx < 2; dx++) c2r_binding_letters(screen, title, x - (int)strlen(title) * 3 + dx, y, 0xffe0, 255);
    if (help) {
        for (i = 0; i < sizeof lines / sizeof *lines; i++)
            c2r_binding_letters(screen, lines[i], x - (int)strlen(lines[i]) * 3, y + 38 + (int)i * 22, 0xffff, 255);
        c2r_binding_letters(screen, "[ Back ]", screen->width - 70 - 24, 12, 0xffe0, 255);
    } else
        for (i = 0; i < 3; i++)
            c2r_binding_letters(screen, pauseLines[i], x - (int)strlen(pauseLines[i]) * 3, y + 45 + (int)i * 30, 0xffff, 255);
}

const uint16_t *port_input_compose(const uint16_t *frame, int width, int height) {
    return compose_frame(frame, width, height, 0);
}
/* force: also draw the touch mode (the overlay's fade-out runs there). */
static const uint16_t *compose_frame(const uint16_t *frame, int width, int height, int force) {
    size_t need = (size_t)width * (size_t)height;
    C2rImage screen;
    int overlay = !help && !paused && adaptive_mode() > 0 &&
                  (force || adaptive_mode() != MODE_TOUCH || port_virtual_ms() - touchSince < 150);
    if (!help && !paused && !overlay) return frame;
    if (composedSize < need) {
        free(composed);
        if (!(composed = malloc(need * sizeof *composed))) return composedSize = 0, frame;
        composedSize = need;
    }
    memcpy(composed, frame, need * sizeof *composed);
    screen.width = width;
    screen.height = height;
    screen.pixels = composed;
    if (help || paused) draw_controls(&screen);
    else overlay_draw(&screen);
    return composed;
}

/* ---- replay script commands --------------------------------------------------------------------------- */
static void put32(unsigned char *p, unsigned long v) { p[0] = v >> 24, p[1] = v >> 16, p[2] = v >> 8, p[3] = v; }
static void chunk(FILE *f, const char *type, const unsigned char *data, unsigned long n) {
    unsigned char head[8];
    unsigned long crc = crc32(crc32(0, (const Bytef *)type, 4), data, (uInt)n);
    put32(head, n);
    memcpy(head + 4, type, 4);
    fwrite(head, 1, 8, f);
    fwrite(data, 1, n, f);
    put32(head, crc);
    fwrite(head, 1, 4, f);
}
/* inputshot NAME: the presented frame (port_input_compose: pause/controls screen or adaptive hints) as
   OUT/NAME-input.png, so the host overlays can be checked in headless replays. */
static void input_shot(const char *name) {
    const int width = port_width(); /* the canvas width (800 unless --width) */
    const uint16_t *frame = port_input_compose(port_framebuffer(), width, 480);
    size_t rowBytes = 1 + (size_t)width * 3, x, y;
    unsigned char *raw = malloc(rowBytes * 480), header[13], *packed;
    uLongf packedSize = compressBound((uLong)(rowBytes * 480));
    unsigned long sum = adler32(0, NULL, 0);
    char path[1024];
    FILE *f;
    if (!raw || !(packed = malloc(packedSize))) return free(raw);
    for (y = 0; y < 480; y++) {
        raw[y * rowBytes] = 0;
        for (x = 0; x < (size_t)width; x++) {
            unsigned p = frame[y * width + x];
            unsigned char *o = raw + y * rowBytes + 1 + x * 3;
            o[0] = (unsigned char)((p >> 11) * 255 / 31), o[1] = (unsigned char)(((p >> 5) & 63) * 255 / 63),
            o[2] = (unsigned char)((p & 31) * 255 / 31);
        }
    }
    sum = adler32(sum, (const Bytef *)frame, (uInt)(width * 480 * 2));
    compress2(packed, &packedSize, raw, (uLong)(rowBytes * 480), 6);
    snprintf(path, sizeof path, "%s/%s-input.png", port_out_dir(), name);
    if ((f = fopen(path, "wb"))) {
        put32(header, (unsigned)width), put32(header + 4, 480);
        header[8] = 8, header[9] = 2, header[10] = header[11] = header[12] = 0;
        fwrite("\x89PNG\r\n\x1a\n", 1, 8, f);
        chunk(f, "IHDR", header, 13);
        chunk(f, "IDAT", packed, packedSize);
        chunk(f, "IEND", header, 0);
        fclose(f);
    }
    printf("inputshot %s adler32 %08lx composed %d\n", name, sum, frame != port_framebuffer());
    fflush(stdout);
    free(raw);
    free(packed);
}

static void script_key(const char *name, int down, int ctrl) {
    char out[64];
    if (!port_input_key(name, down, 0, ctrl, out, sizeof out) && out[0]) port_input_vanilla(out, down);
}
static int button_index(const char *name) {
    unsigned i;
    for (i = 0; i < WINE_PAD_BUTTON_COUNT; i++)
        if (!strcmp(name, wine_pad_button_name((WinePadButton)i))) return (int)i;
    if (!strcmp(name, "up")) return 100;
    if (!strcmp(name, "right")) return 101;
    if (!strcmp(name, "down")) return 102;
    if (!strcmp(name, "left")) return 103;
    return -1;
}
static int sdlBackend;
void port_input_backend(int open) { sdlBackend = open; }
static unsigned scriptButtons, scriptDpad;
static int scriptX, scriptY;
static void script_pad_update(void) {
    port_input_pad_update(scriptButtons, scriptDpad, scriptX, scriptY, scriptButtons & (1u << WINE_PAD_LT) ? 32767 : 0,
                          scriptButtons & (1u << WINE_PAD_RT) ? 32767 : 0, port_virtual_ms(), 1);
}
static void script_pad_set(int index, int down) {
    unsigned bit = index >= 100 ? 1u << (index - 100) : 1u << index;
    unsigned *set = index >= 100 ? &scriptDpad : &scriptButtons;
    if (down) *set |= bit;
    else *set &= ~bit;
    script_pad_update();
}

int port_input_script(const char *line) {
    char word[32], name[64], extra[16] = "";
    int ticks = 2, n = sscanf(line, "%31s %63s %15s", word, name, extra), index, t;
    if (n < 1) return 0;
    if (!strcmp(word, "inputstate")) {
        PortGameState s;
        game_state(&s);
        printf("inputstate menu %d slot1 %d popup %d ended %d frozen %d help %d paused %d mode %d pad %d keys %d\n",
               s.menu, GetMenuStateVal(1), s.popup, s.ended, port_input_frozen(), help, paused, adaptive_mode(),
               port_input_pad_enabled(), shortcuts(0));
        fflush(stdout);
        return 1;
    }
    if (!strcmp(word, "touchactivity")) return port_input_activity(C2R_INPUT_TOUCH), 1;
    if (!strcmp(word, "inputshot") && n >= 2) return input_shot(name), 1;
    if (n < 2) return 0;
    if (!strcmp(word, "hostkey")) {
        int ctrl = !strcmp(extra, "ctrl");
        script_key(name, 1, ctrl);
        if (!port_input_frozen()) port_tick();
        script_key(name, 0, ctrl);
        return 1;
    }
    if (!strcmp(word, "hostkeydown")) return script_key(name, 1, 0), 1;
    if (sdlBackend && !strcmp(word, "sdlkey")) {
        backend_inject(4, atoi(name), !strcmp(extra, "ctrl"));
        backend_run(2);
        backend_inject(5, atoi(name), 0);
        backend_run(1);
        return 1;
    }
    if (sdlBackend && !strcmp(word, "sdlpad")) {
        backend_inject(6, atoi(name), 1);
        backend_run(n >= 3 ? atoi(extra) : 3);
        backend_inject(6, atoi(name), 0);
        backend_run(2);
        return 1;
    }
    if (!strcmp(word, "hostkeyup")) return script_key(name, 0, 0), 1;
    if (!strcmp(word, "padaxis")) {
        scriptX = atoi(name);
        scriptY = atoi(extra);
        script_pad_update();
        return 1;
    }
    if ((!strcmp(word, "pad") || !strcmp(word, "padheld")) && (index = button_index(name)) >= 0) {
        if (!strcmp(word, "padheld")) return script_pad_set(index, atoi(extra) != 0), 1;
        if (n >= 3) ticks = atoi(extra);
        script_pad_set(index, 1);
        for (t = 0; t < ticks; t++) port_tick(), script_pad_update();
        script_pad_set(index, 0);
        return 1;
    }
    return 0;
}
