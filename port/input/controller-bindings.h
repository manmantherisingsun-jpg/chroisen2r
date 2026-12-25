#ifndef WINE_LINUX_CONTROLLER_BINDINGS_H
#define WINE_LINUX_CONTROLLER_BINDINGS_H
/* Controller button bindings for the desktop input patch. Pure logic (no SDL): physical buttons are mapped to
   named game actions through a layout, each button can carry a Press and a Hold action, and an optional text
   config rebinds any of them. */
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Physical positions (SDL game-controller names): south A, east B, west X, north Y. */
typedef enum {
    WINE_PAD_A, WINE_PAD_B, WINE_PAD_X, WINE_PAD_Y,
    WINE_PAD_LB, WINE_PAD_RB, WINE_PAD_LT, WINE_PAD_RT,
    WINE_PAD_L3, WINE_PAD_R3, WINE_PAD_START, WINE_PAD_SELECT,
    WINE_PAD_BUTTON_COUNT
} WinePadButton;

typedef enum {
    WINE_PAD_NONE,
    WINE_PAD_ATTACK,        /* attack in the field (confirms a nearby NPC/loot first); confirm elsewhere */
    WINE_PAD_CONFIRM,       /* confirm / advance dialogue */
    WINE_PAD_BACK,          /* back / cancel; opens the main menu from the field */
    WINE_PAD_MENU,          /* open or back out of the main menu */
    WINE_PAD_SKILL_1, WINE_PAD_SKILL_2, WINE_PAD_SKILL_3, WINE_PAD_SKILL_4, WINE_PAD_SKILL_5,
    WINE_PAD_SKILL_3_CONTEXT, /* skill 3 in the field, back in menus, skip in cutscenes (APK B) */
    WINE_PAD_BAR_SWITCH,    /* switch the visible skill bar */
    WINE_PAD_INVENTORY, WINE_PAD_EQUIPMENT, WINE_PAD_SKILLS, WINE_PAD_JOURNAL,
    WINE_PAD_SAVE,          /* the HUD Save action */
    WINE_PAD_MAP,           /* field map; back in menus */
    WINE_PAD_PAUSE,
    WINE_PAD_CONTROLS,      /* the controls reference (the APK opens its controller settings here) */
    WINE_PAD_ACTION_COUNT
} WinePadAction;

typedef enum { WINE_PAD_LAYOUT_STANDARD, WINE_PAD_LAYOUT_CLASSIC } WinePadLayout;

typedef struct { WinePadAction press, hold; } WinePadBinding;

typedef struct {
    WinePadLayout layout;
    WinePadBinding buttons[WINE_PAD_BUTTON_COUNT];
    uint32_t hold_ms;        /* 400..1500, default 800 */
    unsigned deadzone;       /* stick engage threshold in percent: 20, 35 (default) or 50 */
} WinePadConfig;

/* Per-button runtime state for press/hold resolution. */
typedef struct {
    uint64_t pressed_at[WINE_PAD_BUTTON_COUNT];
    uint16_t held;           /* bit per WinePadButton */
    uint16_t hold_fired;     /* the Hold action already fired for this press */
    bool trigger_engaged[2]; /* LT, RT analog hysteresis */
} WinePadState;

void wine_pad_layout(WinePadConfig *config, WinePadLayout layout);
/* Applies a text config over the current layout: "layout = standard|classic", "hold_ms = N", "deadzone = N" and
   "<button> = <press>[, <hold>]" lines ('#' comments). Unknown names fail with a message naming the line. */
bool wine_pad_config_parse(WinePadConfig *config, const char *text, char *error, size_t error_size);
bool wine_pad_config_write(const WinePadConfig *, const char *path, char *error, size_t size);
const char *wine_pad_button_name(WinePadButton button);
const char *wine_pad_action_name(WinePadAction action);

/* Analog trigger to a button state: engages above 35%, releases below 20%. value is 0..32767. */
bool wine_pad_trigger(WinePadState *state, unsigned trigger, int value);
/* Stick threshold for the configured deadzone; release uses 60% of it. */
int wine_pad_stick_engage(const WinePadConfig *config);
int wine_pad_stick_release(const WinePadConfig *config);

/* Advances press/hold resolution for the current physical state (bit per WinePadButton) at time now (ms).
   Without a Hold binding, Press fires on the press edge. With one, Hold fires once the button has been held
   for hold_ms, and Press fires on release only if Hold did not. Returns how many actions were written. */
size_t wine_pad_step(const WinePadConfig *config, WinePadState *state, uint16_t pressed, uint64_t now,
                     WinePadAction *actions, size_t capacity);
/* Forgets held buttons without firing anything (focus loss, unplug). */
void wine_pad_reset(WinePadState *state);
#endif
