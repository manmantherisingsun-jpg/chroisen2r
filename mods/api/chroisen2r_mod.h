#ifndef CHROISEN2R_MOD_H
#define CHROISEN2R_MOD_H

#include <stdint.h>
#include <stddef.h>
#include "chroisen2r_item_removal.h"
#include "chroisen2r_quest_recovery.h"

/* Public mod API, version 4. Lua and C mods register on the same list.
   A native package exports chroisen2r_mod_init. The host passes the
   function table; the mod does not link the game. */
#define CHROISEN2R_MOD_API_VERSION 4

typedef struct C2rTick {
    uint32_t frame;
} C2rTick;

/* side is 0 for a main quest and 1 for a side quest. Lua handlers get no fields for this event yet. */
typedef struct C2rQuestCompleted {
    int side;
    unsigned id;
    int first_time;
} C2rQuestCompleted;

/* kind is the actor type at +0x10f5. boss is kind 13. */
typedef struct C2rEnemyKilled {
    int enemy_id;
    int level;
    int x;
    int y;
    int boss;
    int kind;
    int player_level;
} C2rEnemyKilled;

typedef struct C2rShopBought {
    int item_id;
    int tab;
    int row;
} C2rShopBought;

/* shop_price extras: extra[0] is the item id.
   shop_can_buy extras: tab, row. Return 0 to refuse.
   death_menu_rows: bit 1 is the Recovery Book row.
   storage_file: return 1 to use exinven<slot>.dat.
   strengthen_animation: return 0 to skip the roulette.
   game_tick_period_ms: complete positive native period including FrameDelay.
   Extras: native menu, stock speed0..6, base period, signed FrameDelay,
   ordinary-field eligibility, timing-panel-closed eligibility. The host accepts
   only positive results <= native; it never edits original speed options. */
typedef void (*C2rEventFn)(void *payload, void *user);
typedef int (*C2rFilterIntFn)(int value, const int *extra, int extra_count, void *user);

/* Built-ins use the standard entry point with a unique link symbol. */
#ifdef C2R_BUILTIN_ID
#define C2R_JOIN_INNER(a, b) a##b
#define C2R_JOIN(a, b) C2R_JOIN_INNER(a, b)
#define chroisen2r_mod_init C2R_JOIN(chroisen2r_mod_init_, C2R_BUILTIN_ID)
#endif

/* Public snapshots never expose recovered objects or character-save buffers. */
typedef struct C2rImage {
    int width;
    int height;
    uint16_t *pixels;
} C2rImage;

typedef struct C2rScope {
    unsigned percent;
    int width;
    int height;
} C2rScope;

/* what the game knows about the current map. Appended to the views below, so mods built
   before it still line up; known stays 0 on a host that doesn't fill it. */
typedef struct C2rMapFacts {
    int known;
    unsigned id;
    unsigned kind;       /* the game's own kind from data/mapname.dat: 0 town, 1 field, 2 dungeon room */
    int dungeon;         /* 1 while a dungeon run is on (MyDungeon.active) */
    uint8_t sets[9];     /* image selectors: 0-1 ground, 3-5 object, 6-7 alpha object; 255 = none */
} C2rMapFacts;

typedef struct C2rGameView {
    int width;
    int height;
    int menu;
    int loaded;
    int world_loaded;
    unsigned columns;
    unsigned rows;
    unsigned camera_option;
    int option_save_request;
    C2rScope scope;
    char error[256];
    C2rMapFacts map;
} C2rGameView;

typedef enum C2rSceneOperation {
    C2R_SETTINGS_LOADED,
    C2R_SCENE_SCOPE,
    C2R_OPTIONS_CHANGED,
    C2R_SCENE_READY,
    C2R_CAMERA_CONTROL,
    C2R_SETTING_READ,
    C2R_SETTING_WRITE,
    C2R_SCENE_SCALE
} C2rSceneOperation;

typedef struct C2rSceneEvent {
    C2rSceneOperation operation;
    C2rGameView *game;
    C2rScope *scope;
    const C2rImage *source;
    C2rImage *screen;
    const char *directory;
    const char *mod_id;
    const char *setting;
    unsigned value;
    unsigned columns;
    unsigned rows;
    int width;
    int height;
    int menu;
    unsigned option;
    int refresh_map;
    int wheel;
    float notches;
    uint16_t following_pixel;
    int handled;
    int result;
    char *error;
    size_t error_size;
    C2rMapFacts map;     /* scene_scope with refresh_map: the map being loaded */
} C2rSceneEvent;

typedef struct C2rHudLayer {
    const char *name;
    int width;
    int height;
    unsigned columns;
    unsigned rows;
    int visible;
    C2rImage *screen;
    int rect[4];
    int handled;
    int result;
} C2rHudLayer;

typedef struct C2rSettingBounds {
    unsigned default_value;
    unsigned minimum;
    unsigned maximum;
    unsigned step;
} C2rSettingBounds;

/* Public frame snapshot; no recovered objects or save buffers cross the API. */
typedef struct C2rFrame {
    uint64_t now_ms;
    int loaded;
    int ended;
    int menu;
    int popup;
    int blocked;
    int fading;
    int dungeon_active;
    int saved;
} C2rFrame;

enum { C2R_DEVICE_GAMEPAD = 0 };

typedef enum C2rInputPath {
    C2R_INPUT_KEYBOARD,
    C2R_INPUT_CONTROLLER,
    C2R_INPUT_TOUCH,
    C2R_INPUT_PATHS
} C2rInputPath;

typedef struct C2rAttackInput {
    C2rInputPath path;
    int down;
    int release_all;
} C2rAttackInput;

#define C2R_INPUT_ACTION_CAPACITY 64

typedef struct C2rInputAction {
    const char *name;
    const char *label;
    const char *default_key;
} C2rInputAction;

/* Input activity excludes mouse clicks, releases, repeats and synthetic touch-mouse events.
   family: 0 unknown, 1 Xbox, 2 PlayStation, 3 Nintendo. */
typedef struct C2rInputActivity {
    C2rInputPath path;
    unsigned family;
    uint64_t now_ms;
} C2rInputActivity;

typedef struct C2rBindingPrompt {
    char action[32];
    char keyboard[64];
    char controller[32];
    int button;
    int hold;
} C2rBindingPrompt;

/* Stable HUD button tokens used by the hud_button filter. */
enum { C2R_HUD_MENU = 8, C2R_HUD_SAVE = 9, C2R_HUD_MAP = 10, C2R_HUD_SHOP = 15, C2R_HUD_SCOPE = 17 };

/* Borrowed presentation coordinates: attack, then five shared skill/item slots.
   The host clones options; this event never changes persistent HUD coordinates. */
typedef struct C2rHudActions {
    int width, height;
    unsigned percent;
    int centers[6][2];
    int sizes[6][2];
} C2rHudActions;

typedef struct C2rOverlay {
    C2rImage screen;
    uint64_t now_ms;
    int field;
    unsigned family;
    unsigned shortcut_kinds[5];
    const C2rBindingPrompt *bindings;
    size_t binding_count;
    void *context;
    void (*text)(void *context, const char *text, int x, int y, unsigned color, unsigned alpha);
    int hud_centers[5][2]; /* back, save, shop, zoom, bar-switch */
    int event_skip_visible; /* Original event Skip plate is drawn this frame. */
    int event_skip_center[2]; /* Original plate anchor, in screen pixels. */
    C2rHudActions action_layout; /* Admitted geometry of this frame, including fallback. */
} C2rOverlay;

/* "present" event, fired once per shown frame. A mod may upscale the finished frame: write
   out_width*out_height RGB565 pixels into out (capacity out_capacity pixels) and set out_width/out_height.
   linear=1 asks the host to smooth the remaining stretch to the window. target_* is the window size in pixels. */
typedef struct C2rPresent {
    const uint16_t *pixels;
    int width, height, pitch_pixels;
    int target_width, target_height;
    uint16_t *out;
    size_t out_capacity;
    int out_width, out_height;
    int linear;
    /* Version 3 fields: only access when the host API version is at least 3.
       Host sets can_prescale when it can render an integer nearest pass. A handler
       may set nearest_scale (2..4) instead of writing out; out_width/out_height
       still describe that pass. Zero capability requires the ordinary CPU output.
       The final stretch uses linear as usual. No renderer objects cross the API. */
    int can_prescale, nearest_scale;
} C2rPresent;

#include "chroisen2r_merchant.h"

typedef struct C2rModApi {
    int version;
    const char *mod_id;
    void (*c2r_on)(const char *event, C2rEventFn fn, void *user);
    void (*c2r_filter_int)(const char *name, C2rFilterIntFn fn, void *user);
    void (*c2r_game_try_pickup)(unsigned range);
    int (*c2r_game_add_chro)(int amount);
    void (*c2r_game_message)(const char *text);
    int (*c2r_enabled)(const char *id);
    unsigned (*c2r_setting)(const char *id, const char *name);
    int (*c2r_game_save)(void);
    void (*c2r_game_notice)(const char *text, unsigned color);
    int (*c2r_store_setting)(const char *id, const char *name, unsigned value, char *error, size_t size);
    int (*c2r_clear_setting)(const char *id, const char *name, char *error, size_t size);
    int (*c2r_setting_stored)(const char *id, const char *name);
    void (*c2r_import_setting)(const char *id, const char *name, unsigned value);
    int (*c2r_setting_bounds)(const char *id, const char *name, C2rSettingBounds *bounds);
    int (*c2r_game_scope)(C2rGameView *view);
    int (*c2r_game_default_scope)(C2rScope *scope, int width, int height, unsigned columns, int menu, unsigned option);
    int (*c2r_game_draw_layer)(C2rImage *target, int x, int y);
    int (*c2r_input_actions)(const char *device, const C2rInputAction *actions, size_t count);
    /* Version 4: atomically remember a package-owned profile flag in moddata. 1: first,
       0: already remembered, -1: unavailable. Keys contain only a-z, 0-9, _. */
    int (*c2r_data_once)(const char *key);
} C2rModApi;

int chroisen2r_mod_init(const C2rModApi *api);

#include "binding-hint.h"

#endif
