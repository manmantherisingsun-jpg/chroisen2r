/* Reconstructed from the original game. Not covered by the MIT license: see port/recovered/README.md. */
/* HUD guest byte layouts, option coordinate initialization and mirroring.
 * Original: TouchUIPosDefaultSet;
 * TouchUIPosL2R.
 */
#ifndef CHROISEN_HUD_LAYOUT_H
#define CHROISEN_HUD_LAYOUT_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Byte arrays describe the guest ABI without assuming host alignment or endianness.
 * Keep the bytewise LE readers: callbacks can mutate borrowed owners between reads. */
typedef struct {
    uint8_t unknown_0000[8];
    uint8_t width[2];
    uint8_t height[2];
    uint8_t unknown_000c[4];
} WineHudImageLayout;

typedef struct {
    uint8_t duration[2];
    uint8_t remaining[2];
    uint8_t value[2];
    uint8_t unknown_0006[6];
    uint8_t kind;
    uint8_t unknown_000d[2];
    uint8_t tooltip;
} WineHudBuffLayout;

typedef struct {
    uint8_t unknown_0000[12];
    uint8_t remaining[2];
    uint8_t duration[2];
    uint8_t unknown_0010[32];
} WineHudSkillLayout;

typedef struct {
    uint8_t unknown_0000;
    uint8_t timer;
    uint8_t unknown_0002;
    uint8_t color;
    uint8_t text[100];
} WineHudMessageLayout;

typedef struct {
    uint8_t shortcuts[5][4];
    uint8_t dungeon[4];
    uint8_t pad[4];
    uint8_t joystick[4];
    uint8_t attack[4];
    uint8_t menu[4];
    uint8_t status[4];
    uint8_t page[4];
    uint8_t save[4];
    uint8_t messages[4];
    uint8_t unknown_0038[4];
    uint8_t unknown_003c[4];
    uint8_t unknown_0040[4];
    uint8_t unknown_0044[4];
    uint8_t shop[4];
    uint8_t alternate_pad[4];
    uint8_t alternate_attack[4];
    uint8_t alternate_menu[4];
} WineHudAnchorLayout;

_Static_assert(sizeof(WineHudAnchorLayout) == 0x58, "HUD coordinate prefix");
_Static_assert(offsetof(WineHudAnchorLayout, shortcuts) == 0, "HUD shortcuts");
_Static_assert(offsetof(WineHudAnchorLayout, dungeon) == 0x14, "HUD dungeon anchor");
_Static_assert(offsetof(WineHudAnchorLayout, pad) == 0x18, "HUD pad anchor");
_Static_assert(offsetof(WineHudAnchorLayout, joystick) == 0x1c, "HUD joystick anchor");
_Static_assert(offsetof(WineHudAnchorLayout, attack) == 0x20, "HUD attack anchor");
_Static_assert(offsetof(WineHudAnchorLayout, menu) == 0x24, "HUD menu anchor");
_Static_assert(offsetof(WineHudAnchorLayout, status) == 0x28, "HUD status anchor");
_Static_assert(offsetof(WineHudAnchorLayout, page) == 0x2c, "HUD page anchor");
_Static_assert(offsetof(WineHudAnchorLayout, save) == 0x30, "HUD save anchor");
_Static_assert(offsetof(WineHudAnchorLayout, messages) == 0x34, "HUD messages anchor");
_Static_assert(offsetof(WineHudAnchorLayout, unknown_0038) == 0x38, "HUD unknown_0038 anchor");
_Static_assert(offsetof(WineHudAnchorLayout, unknown_003c) == 0x3c, "HUD unknown_003c anchor");
_Static_assert(offsetof(WineHudAnchorLayout, unknown_0040) == 0x40, "HUD unknown_0040 anchor");
_Static_assert(offsetof(WineHudAnchorLayout, unknown_0044) == 0x44, "HUD unknown_0044 anchor");
_Static_assert(offsetof(WineHudAnchorLayout, shop) == 0x48, "HUD shop anchor");
_Static_assert(offsetof(WineHudAnchorLayout, alternate_pad) == 0x4c, "HUD alternate_pad anchor");
_Static_assert(offsetof(WineHudAnchorLayout, alternate_attack) == 0x50,
               "HUD alternate_attack anchor");
_Static_assert(offsetof(WineHudAnchorLayout, alternate_menu) == 0x54, "HUD alternate_menu anchor");

enum {
    WINE_HUD_OPTION_DUNGEON_X = offsetof(WineHudAnchorLayout, dungeon),
    WINE_HUD_OPTION_DUNGEON_Y = offsetof(WineHudAnchorLayout, dungeon) + 2,
    WINE_HUD_OPTION_PAD_X = offsetof(WineHudAnchorLayout, pad),
    WINE_HUD_OPTION_PAD_Y = offsetof(WineHudAnchorLayout, pad) + 2,
    WINE_HUD_OPTION_JOYSTICK_X = offsetof(WineHudAnchorLayout, joystick),
    WINE_HUD_OPTION_JOYSTICK_Y = offsetof(WineHudAnchorLayout, joystick) + 2,
    WINE_HUD_OPTION_ATTACK_X = offsetof(WineHudAnchorLayout, attack),
    WINE_HUD_OPTION_ATTACK_Y = offsetof(WineHudAnchorLayout, attack) + 2,
    WINE_HUD_OPTION_MENU_X = offsetof(WineHudAnchorLayout, menu),
    WINE_HUD_OPTION_MENU_Y = offsetof(WineHudAnchorLayout, menu) + 2,
    WINE_HUD_OPTION_STATUS_X = offsetof(WineHudAnchorLayout, status),
    WINE_HUD_OPTION_STATUS_Y = offsetof(WineHudAnchorLayout, status) + 2,
    WINE_HUD_OPTION_PAGE_X = offsetof(WineHudAnchorLayout, page),
    WINE_HUD_OPTION_PAGE_Y = offsetof(WineHudAnchorLayout, page) + 2,
    WINE_HUD_OPTION_SAVE_X = offsetof(WineHudAnchorLayout, save),
    WINE_HUD_OPTION_SAVE_Y = offsetof(WineHudAnchorLayout, save) + 2,
    WINE_HUD_OPTION_MESSAGES_X = offsetof(WineHudAnchorLayout, messages),
    WINE_HUD_OPTION_MESSAGES_Y = offsetof(WineHudAnchorLayout, messages) + 2,
    WINE_HUD_OPTION_UNKNOWN_0038_X = offsetof(WineHudAnchorLayout, unknown_0038),
    WINE_HUD_OPTION_UNKNOWN_0038_Y = offsetof(WineHudAnchorLayout, unknown_0038) + 2,
    WINE_HUD_OPTION_UNKNOWN_003C_X = offsetof(WineHudAnchorLayout, unknown_003c),
    WINE_HUD_OPTION_UNKNOWN_003C_Y = offsetof(WineHudAnchorLayout, unknown_003c) + 2,
    WINE_HUD_OPTION_UNKNOWN_0040_X = offsetof(WineHudAnchorLayout, unknown_0040),
    WINE_HUD_OPTION_UNKNOWN_0040_Y = offsetof(WineHudAnchorLayout, unknown_0040) + 2,
    WINE_HUD_OPTION_UNKNOWN_0044_X = offsetof(WineHudAnchorLayout, unknown_0044),
    WINE_HUD_OPTION_UNKNOWN_0044_Y = offsetof(WineHudAnchorLayout, unknown_0044) + 2,
    WINE_HUD_OPTION_SHOP_X = offsetof(WineHudAnchorLayout, shop),
    WINE_HUD_OPTION_SHOP_Y = offsetof(WineHudAnchorLayout, shop) + 2,
    WINE_HUD_OPTION_ALTERNATE_PAD_X = offsetof(WineHudAnchorLayout, alternate_pad),
    WINE_HUD_OPTION_ALTERNATE_PAD_Y = offsetof(WineHudAnchorLayout, alternate_pad) + 2,
    WINE_HUD_OPTION_ALTERNATE_ATTACK_X = offsetof(WineHudAnchorLayout, alternate_attack),
    WINE_HUD_OPTION_ALTERNATE_ATTACK_Y = offsetof(WineHudAnchorLayout, alternate_attack) + 2,
    WINE_HUD_OPTION_ALTERNATE_MENU_X = offsetof(WineHudAnchorLayout, alternate_menu),
    WINE_HUD_OPTION_ALTERNATE_MENU_Y = offsetof(WineHudAnchorLayout, alternate_menu) + 2,
};

typedef struct {
    uint8_t unknown_0000[0x1c];
    uint8_t maximum_hp[4];
    uint8_t current_hp[4];
    uint8_t unknown_0024[0xfd8];
    uint8_t level[2];
} WineHudActorStatusLayout;

typedef struct {
    uint8_t unknown_0000[4];
    uint8_t experience[4];
    uint8_t maximum_experience[4];
    uint8_t unknown_000c[4];
    uint8_t maximum_mp[4];
    uint8_t current_mp[4];
} WineHudPlayerStatusLayout;

_Static_assert(sizeof(WineHudActorStatusLayout) == 0xffe, "HUD actor status prefix");
_Static_assert(offsetof(WineHudActorStatusLayout, maximum_hp) == 0x1c, "HUD maximum HP");
_Static_assert(offsetof(WineHudActorStatusLayout, current_hp) == 0x20, "HUD current HP");
_Static_assert(offsetof(WineHudActorStatusLayout, level) == 0xffc, "HUD level");
_Static_assert(sizeof(WineHudPlayerStatusLayout) == 0x18, "HUD player status prefix");
_Static_assert(offsetof(WineHudPlayerStatusLayout, experience) == 4, "HUD experience");
_Static_assert(offsetof(WineHudPlayerStatusLayout, maximum_experience) == 8,
               "HUD experience target");
_Static_assert(offsetof(WineHudPlayerStatusLayout, maximum_mp) == 0x10, "HUD maximum MP");
_Static_assert(offsetof(WineHudPlayerStatusLayout, current_mp) == 0x14, "HUD current MP");

enum {
    WINE_HUD_ACTOR_MAXIMUM_HP = offsetof(WineHudActorStatusLayout, maximum_hp),
    WINE_HUD_ACTOR_CURRENT_HP = offsetof(WineHudActorStatusLayout, current_hp),
    WINE_HUD_ACTOR_LEVEL = offsetof(WineHudActorStatusLayout, level),
    WINE_HUD_PLAYER_EXPERIENCE = offsetof(WineHudPlayerStatusLayout, experience),
    WINE_HUD_PLAYER_MAXIMUM_EXPERIENCE = offsetof(WineHudPlayerStatusLayout, maximum_experience),
    WINE_HUD_PLAYER_MAXIMUM_MP = offsetof(WineHudPlayerStatusLayout, maximum_mp),
    WINE_HUD_PLAYER_CURRENT_MP = offsetof(WineHudPlayerStatusLayout, current_mp)
};

typedef struct {
    uint8_t coordinates[0x58];
    uint8_t unknown_0058[0x0f];
    uint8_t rotated;
    uint8_t unknown_0068[2];
    uint8_t pad_mode;
    uint8_t unknown_006b[4];
    uint8_t enlarged;
} WineHudOptionsLayout;

_Static_assert(sizeof(WineHudImageLayout) == 16, "HUD image descriptor stride");
_Static_assert(offsetof(WineHudImageLayout, width) == 8, "HUD image width");
_Static_assert(offsetof(WineHudImageLayout, height) == 10, "HUD image height");
_Static_assert(sizeof(WineHudBuffLayout) == 16, "HUD buff stride");
_Static_assert(offsetof(WineHudBuffLayout, duration) == 0, "HUD buff duration");
_Static_assert(offsetof(WineHudBuffLayout, remaining) == 2, "HUD buff remaining");
_Static_assert(offsetof(WineHudBuffLayout, value) == 4, "HUD buff value");
_Static_assert(offsetof(WineHudBuffLayout, kind) == 12, "HUD buff kind");
_Static_assert(offsetof(WineHudBuffLayout, tooltip) == 15, "HUD buff tooltip");
_Static_assert(sizeof(WineHudSkillLayout) == 48, "HUD skill stride");
_Static_assert(offsetof(WineHudSkillLayout, remaining) == 12, "HUD skill remaining");
_Static_assert(offsetof(WineHudSkillLayout, duration) == 14, "HUD skill duration");
_Static_assert(sizeof(WineHudMessageLayout) == 0x68, "HUD message stride");
_Static_assert(offsetof(WineHudMessageLayout, timer) == 1, "HUD message timer");
_Static_assert(offsetof(WineHudMessageLayout, color) == 3, "HUD message color");
_Static_assert(offsetof(WineHudMessageLayout, text) == 4, "HUD message text");
_Static_assert(offsetof(WineHudOptionsLayout, rotated) == 0x67, "HUD rotated input");
_Static_assert(sizeof(WineHudOptionsLayout) == 0x70, "HUD options prefix");
_Static_assert(offsetof(WineHudOptionsLayout, coordinates) == 0, "HUD coordinates");
_Static_assert(offsetof(WineHudOptionsLayout, pad_mode) == 0x6a, "HUD pad mode");
_Static_assert(offsetof(WineHudOptionsLayout, enlarged) == 0x6f, "HUD enlarged flag");

enum {
    /* Inventory cell frame. */
    WINE_HUD_MAIN_ITEM_CELL_FRAME = 108,
    /* Selected-cell overlay. */
    WINE_HUD_MAIN_ITEM_SELECTION_FRAME = 109,
    WINE_HUD_IMAGE_STRIDE = sizeof(WineHudImageLayout),
    /* Default box descriptor of the equipment recipe and prefix reset views. */
    WINE_HUD_DEFAULT_BOX_IMAGE_OFFSET = 10 * WINE_HUD_IMAGE_STRIDE,
    WINE_HUD_IMAGE_WIDTH = offsetof(WineHudImageLayout, width),
    WINE_HUD_IMAGE_HEIGHT = offsetof(WineHudImageLayout, height),
    WINE_HUD_BUFF_STRIDE = sizeof(WineHudBuffLayout),
    WINE_HUD_BUFF_DURATION = offsetof(WineHudBuffLayout, duration),
    WINE_HUD_BUFF_REMAINING = offsetof(WineHudBuffLayout, remaining),
    WINE_HUD_BUFF_VALUE = offsetof(WineHudBuffLayout, value),
    WINE_HUD_BUFF_KIND = offsetof(WineHudBuffLayout, kind),
    WINE_HUD_BUFF_TOOLTIP = offsetof(WineHudBuffLayout, tooltip),
    WINE_HUD_SKILL_STRIDE = sizeof(WineHudSkillLayout),
    WINE_HUD_SKILL_REMAINING = offsetof(WineHudSkillLayout, remaining),
    WINE_HUD_SKILL_DURATION = offsetof(WineHudSkillLayout, duration),
    WINE_HUD_MESSAGE_STRIDE = sizeof(WineHudMessageLayout),
    WINE_HUD_MESSAGE_TIMER = offsetof(WineHudMessageLayout, timer),
    WINE_HUD_MESSAGE_COLOR = offsetof(WineHudMessageLayout, color),
    WINE_HUD_MESSAGE_TEXT = offsetof(WineHudMessageLayout, text),
    WINE_HUD_ROTATED = offsetof(WineHudOptionsLayout, rotated),
    WINE_HUD_PAD_MODE = offsetof(WineHudOptionsLayout, pad_mode),
    WINE_HUD_ENLARGED = offsetof(WineHudOptionsLayout, enlarged)
};

typedef struct {
    uint8_t **options;
    size_t options_size;
    const int32_t **scale;
    void *context;
    int32_t (*screen_x)(void *context);
    int32_t (*screen_y)(void *context);
    int32_t (*half_x)(void *context);
} WineHudLayoutOwner;

/* TouchUIPosDefaultSet, preserving captured option/scale owners and signed
   32-bit multiplication followed by division before each LE16 coordinate. */
bool wine_hud_layout(WineHudLayoutOwner *owner, int32_t arrangement, int32_t enlarged);
/* TouchUIPosL2R mirrors the existing layout; it does not change the option flags. */
bool wine_hud_mirror(WineHudLayoutOwner *owner);
#endif
