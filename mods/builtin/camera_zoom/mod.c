/* Camera policy and resampling through public scene snapshots. */
#define C2R_BUILTIN_ID camera_zoom
#include "../../api/chroisen2r_mod.h"
#include <stdbool.h>

#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define WINE_MOD_CAMERA_FIT_MAX_PERCENT 150u
static C2rModApi api;

#define SIDECAR_HEADER "chroisen2r-camera-zoom-v2\n"
static char sidecar[4096];
/* Zero means no valid sidecar: derive the first percent from options.dat. */
static unsigned percent;
static unsigned map_fit;
static bool scope_selected;
static int applied_enabled = -1;
static float wheel;
static const unsigned presets[] = {200, 175, 150, 125, 100};

/* Translate the original camera option into its 200, 150 or 100 percent distance. */
static unsigned option_percent(unsigned option) {
    return option == 0 ? 200 : option == 1 ? 150 : 100;
}

/* Prefer the selected mod distance unless an original Options change is pending. */
static unsigned desired_percent(unsigned option) {
    return !percent || scope_selected ? option_percent(option) : percent;
}

/* Map custom camera distances back to the nearest original option band. */
static unsigned original_option(unsigned value) {
    return value >= 175 ? 0 : value >= 125 ? 1 : 2;
}

/* Check zoom against the public percentage setting range and step. */
static bool wine_mod_camera_percent_valid(unsigned value) {
    C2rSettingBounds bounds;
    return api.c2r_setting_bounds(api.mod_id, "percent", &bounds) && value >= bounds.minimum &&
        value <= bounds.maximum && (value - bounds.minimum) % bounds.step == 0;
}

/* Persist the custom zoom or clear its override when the original option should supply it. */
static bool save_level(void) {
    if (!sidecar[0])
        return true;
    if (!percent)
        return api.c2r_clear_setting(api.mod_id, "percent", NULL, 0);
    return api.c2r_store_setting(api.mod_id, "percent", percent, NULL, 0);
}

/* Reset camera policy and import a legacy zoom sidecar only without a stored override. */
static bool wine_mod_camera_open(const char *directory) {
    char line[128], extra;
    unsigned stored;
    percent = 0;
    map_fit = 0;
    scope_selected = false;
    wheel = 0;
    sidecar[0] = 0;
    if (!directory || !directory[0])
        return false;
    int written = snprintf(sidecar, sizeof(sidecar), "%s/camera-zoom.dat", directory);
    if (written < 0 || (size_t)written >= sizeof(sidecar)) {
        sidecar[0] = 0;
        return false;
    }
    if (api.c2r_setting_stored(api.mod_id, "percent")) {
        percent = api.c2r_setting(api.mod_id, "percent");
        return true;
    }
    FILE *file = fopen(sidecar, "rb");
    if (!file)
        return errno == ENOENT;
    if (fgets(line, sizeof(line), file)) {
        bool legacy = !strcmp(line, "chroisen2r-camera-zoom-v1\n");
        bool current = !strcmp(line, SIDECAR_HEADER);
        if (fgets(line, sizeof(line), file)) {
            if (legacy && sscanf(line, "level %u %c", &stored, &extra) == 1 && stored == 1)
                percent = 100;
            if (current && sscanf(line, "percent %u %c", &stored, &extra) == 1 && wine_mod_camera_percent_valid(stored))
                percent = stored;
        }
    }
    fclose(file);
    if (percent)
        api.c2r_import_setting(api.mod_id, "percent", percent);
    return true;
}

/* Report the requested zoom, deriving it from the original option when needed. */
static unsigned wine_mod_camera_get_percent(const struct C2rGameView *host) {
    return desired_percent(host ? host->camera_option : 0);
}

/* Persist a valid zoom before requesting the corresponding original option save. */
static bool wine_mod_camera_set_percent(struct C2rGameView *host, unsigned value, char *error, size_t size) {
    if (!host || !wine_mod_camera_percent_valid(value)) {
        if (error && size)
            snprintf(error, size, "Zoom must be 50-200%% in steps of 5%%");
        return false;
    }
    unsigned previous = percent;
    percent = value;
    if (!save_level()) {
        percent = previous;
        if (error && size)
            snprintf(error, size, "Could not save mods.dat: %s", strerror(errno));
        return false;
    }
    scope_selected = false;
    unsigned option = original_option(value);
    host->camera_option = (uint8_t)option;
    host->option_save_request = true;
    return true;
}

/* Is this map a room: a house, castle, mansion, cave or a dungeon room built from those? The game
   has no indoor flag (mapname.dat only says town, field or dungeon, and plenty of dungeon rooms are
   forest or desert outside), so we go by the first object set, the walls and furniture the map
   loads: 6 castle, basement and catacomb walls, 9 cave walls, 14 and 16 house furniture, 18 castle
   rooms. Forests, grass, desert, swamp and ruins use the other sets and count as outdoors. A host
   that doesn't send map facts keeps the old behaviour (every small map counts as a room). */
static bool wine_mod_camera_room(const C2rMapFacts *map) {
    if (!map || !map->known)
        return true;
    switch (map->sets[3]) {
    case 6:
    case 9:
    case 14:
    case 16:
    case 18:
        return true;
    default:
        return false;
    }
}

/* Calculate the map-fill zoom, preserving chosen distance in small maps unless Fill small rooms is
   on and the map is a room. */
static unsigned wine_mod_camera_fit_percent(int width, int height, unsigned columns, unsigned rows, bool room) {
    if (width < 1 || height < 1 || !columns || !rows)
        return 0;
    uint64_t map_width = (uint64_t)columns * 20;
    uint64_t map_height = (uint64_t)rows * 20;
    unsigned horizontal = (unsigned)(((uint64_t)width * 100 + map_width - 1) / map_width);
    unsigned vertical = (unsigned)(((uint64_t)height * 100 + map_height - 1) / map_height);
    unsigned fit = horizontal > vertical ? horizontal : vertical;
    /* Rooms and dungeon cells are often far smaller than a wide phone view;
       filling them would force a close zoom on every step and undo the
       player's choice. Past the original's own 150% fallback, keep the
       chosen distance and centre the room with empty edges instead, unless
       the player turned on the Fill small rooms sub-option. Outdoors (a 30x30 forest, say) Fill
       changes nothing: you get the side bars, same as with it off. */
    if (fit <= WINE_MOD_CAMERA_FIT_MAX_PERCENT)
        return fit;
    if (!room || !(api.c2r_enabled(api.mod_id) && api.c2r_setting(api.mod_id, "fill_rooms")))
        return 0;
    C2rSettingBounds bounds;
    if (!api.c2r_setting_bounds(api.mod_id, "percent", &bounds))
        return 0;
    return fit < bounds.maximum ? fit : bounds.maximum;
}

/* Clamp the requested camera distance to the current map's fill requirement. */
static unsigned effective_percent(const C2rGameView *host, unsigned value) {
    unsigned fit = wine_mod_camera_fit_percent(host->width, host->height,
        host->columns, host->rows, wine_mod_camera_room(&host->map));
    return value > fit ? value : fit;
}

/* Set the field view size from custom zoom and the remembered map clamp. */
static void wine_mod_camera_adjust(C2rScope *scope, int width, int height, int menu, unsigned option) {
    if (!scope || !api.c2r_enabled(api.mod_id) || menu != 2)
        return;
    unsigned value = desired_percent(option);
    if (value < map_fit)
        value = map_fit;
    scope->percent = value;
    scope->width = (width * 100 + (int)value - 1) / (int)value;
    scope->height = (height * 100 + (int)value - 1) / (int)value;
}

/* Refresh during map loading so the first draw cannot use the previous
   map's clamp. Sync also refreshes it when field control resumes. */
static void wine_mod_camera_adjust_map(C2rScope *scope, int width, int height, int menu, unsigned option,
                               unsigned columns, unsigned rows, const C2rMapFacts *map) {
    map_fit = wine_mod_camera_fit_percent(width, height, columns, rows, wine_mod_camera_room(map));
    wine_mod_camera_adjust(scope, width, height, menu, option);
}

/* The Scope callback has no option argument. Sync observes the newly written
   option byte after the Options owner returns, before field control resumes. */
static bool wine_mod_camera_forget(void) {
    if (api.c2r_enabled(api.mod_id))
        scope_selected = true;
    return true;
}

/* Reconcile field camera policy and original options without an extra first-observation tick. */
static bool wine_mod_camera_sync(struct C2rGameView *host) {
    if (!host || !host->loaded || !host->world_loaded)
        return true;
    bool enabled = api.c2r_enabled(api.mod_id);
    if (enabled && scope_selected && !wine_mod_camera_set_percent(host, option_percent(host->camera_option), host->error, sizeof(host->error)))
        return false;
    /* First observation must not run the original camera tick (and its RNG). */
    if (applied_enabled < 0)
        applied_enabled = (int)enabled;
    bool toggled = (int)enabled != applied_enabled && host->menu == 2;
    if (toggled)
        applied_enabled = (int)enabled;
    bool original = host->scope.percent == 100 || host->scope.percent == 150 || host->scope.percent == 200;
    if (!enabled) {
        if (!original)
            return api.c2r_game_scope(host);
        if (toggled) {
            C2rScope vanilla = host->scope;
            if (!api.c2r_game_default_scope(&vanilla, host->width, host->height, host->columns,
                                  (int)host->menu, host->camera_option))
                return false;
            if (vanilla.percent != host->scope.percent)
                return api.c2r_game_scope(host);
        }
        return true;
    }
    if (enabled && host->menu == 2) {
        map_fit = wine_mod_camera_fit_percent(host->width, host->height,
            host->columns, host->rows, wine_mod_camera_room(&host->map));
        unsigned desired = desired_percent(host->camera_option);
        unsigned option = original_option(desired);
        if (host->camera_option != option) {
            host->camera_option = (uint8_t)option;
            host->option_save_request = true;
        }
        if (host->scope.percent != effective_percent(host, desired))
            return api.c2r_game_scope(host);
    }
    return true;
}

/* Apply a zoom selection and restore prior settings if the host scope update refuses it. */
static bool select_percent(C2rGameView *host, unsigned value) {
    unsigned previous = percent;
    uint8_t previous_option = host->camera_option;
    bool previous_request = host->option_save_request;
    if (!wine_mod_camera_set_percent(host, value, host->error, sizeof(host->error)))
        return false;
    if (api.c2r_game_scope(host))
        return true;
    percent = previous;
    host->camera_option = previous_option;
    host->option_save_request = previous_request;
    save_level();
    return false;
}

/* Cycle field zoom presets, skipping distances with the same effective map clamp. */
static bool wine_mod_camera_zoom_button(struct C2rGameView *host) {
    if (!host)
        return false;
    if (!api.c2r_enabled(api.mod_id) || host->menu != 2)
        return false;
    unsigned current = wine_mod_camera_get_percent(host);
    for (size_t i = 0; i < sizeof(presets) / sizeof(*presets); i++) {
        if (presets[i] < current && effective_percent(host, presets[i]) != effective_percent(host, current))
            return select_percent(host, presets[i]);
    }
    return select_percent(host, presets[0]);
}

/* Accumulate wheel input before selecting the next field zoom preset. */
static bool wine_mod_camera_wheel(struct C2rGameView *host, float notches) {
    if (!host || !api.c2r_enabled(api.mod_id) || host->menu != 2)
        return true;
    wheel += notches;
    if (wheel < 0.99f && wheel > -0.99f)
        return true;
    int direction = wheel < 0 ? 1 : -1;
    wheel = 0;
    unsigned current = wine_mod_camera_get_percent(host);
    if (direction > 0) {
        for (size_t i = 0; i < sizeof(presets) / sizeof(*presets); i++) {
            if (presets[i] < current)
                return select_percent(host, presets[i]);
        }
    } else {
        for (size_t i = sizeof(presets) / sizeof(*presets); i > 0; i--) {
            if (presets[i - 1] > current)
                return select_percent(host, presets[i - 1]);
        }
    }
    return true;
}

/* Interpolate one color channel with the scaler's fixed 8-bit fractional weight. */
static unsigned blend(unsigned a, unsigned b, unsigned weight) {
    return (a * (256 - weight) + b * weight) >> 8;
}

/* Bilinear blend of four RGB565 pixels with 8-bit weights. */
static uint16_t sample(uint16_t top_left, uint16_t top_right, uint16_t bottom_left, uint16_t bottom_right,
                       unsigned fx, unsigned fy) {
    unsigned red = blend(blend(top_left >> 11, top_right >> 11, fx), blend(bottom_left >> 11, bottom_right >> 11, fx), fy);
    unsigned green = blend(blend(top_left >> 5 & 63, top_right >> 5 & 63, fx),
                           blend(bottom_left >> 5 & 63, bottom_right >> 5 & 63, fx), fy);
    unsigned blue = blend(blend(top_left & 31, top_right & 31, fx), blend(bottom_left & 31, bottom_right & 31, fx), fy);
    return (uint16_t)(red << 11 | green << 5 | blue);
}

/* Resample custom camera distances while leaving the three original distances to the host. */
static bool wine_mod_camera_scale(const C2rImage *source, C2rImage *screen, unsigned percent, uint16_t following_pixel) {
    (void)following_pixel;
    /* The original scaler draws only its own three distances. Every other
       percent comes from this mod (even for the one frame after it is turned
       off) and uses the bilinear scaler below, up or down. */
    if (percent == 100 || percent == 150 || percent == 200)
        return false;
    if (!source || !screen || !source->pixels || !screen->pixels || source->width < 1 || source->height < 1 ||
        screen->width < 1 || screen->height < 1)
        return false;
    /* The horizontal sample positions are the same on every row: compute them once per frame instead of a
       64-bit division per pixel. Same samples and weights, so the same output. This scaler runs on every
       drawn frame at custom distances; its cost used to show up as game speed changing with the zoom. */
    static int column[4096], column_next[4096];
    static uint8_t column_weight[4096];
    if (screen->width <= (int)(sizeof(column) / sizeof(*column))) {
        for (int x = 0; x < screen->width; x++) {
            int64_t u = (((int64_t)x * 2 + 1) * source->width * 128) / screen->width - 128;
            int sx = u < 0 ? 0 : (int)(u >> 8);
            column[x] = sx;
            column_next[x] = sx + 1 < source->width ? sx + 1 : sx;
            column_weight[x] = (uint8_t)(u < 0 ? 0 : (unsigned)(u & 255));
        }
        for (int y = 0; y < screen->height; y++) {
            int64_t v = (((int64_t)y * 2 + 1) * source->height * 128) / screen->height - 128;
            int sy = v < 0 ? 0 : (int)(v >> 8);
            unsigned fy = v < 0 ? 0 : (unsigned)(v & 255);
            int sy_next = sy + 1 < source->height ? sy + 1 : sy;
            const uint16_t *top = source->pixels + (size_t)sy * (size_t)source->width;
            const uint16_t *bottom = source->pixels + (size_t)sy_next * (size_t)source->width;
            uint16_t *out = screen->pixels + (size_t)y * (size_t)screen->width;
            for (int x = 0; x < screen->width; x++)
                out[x] = sample(top[column[x]], top[column_next[x]], bottom[column[x]], bottom[column_next[x]],
                                column_weight[x], fy);
        }
        return true;
    }
    for (int y = 0; y < screen->height; y++) {
        /* Sample at the pixel centre, in 1/256 source pixels. */
        int64_t v = (((int64_t)y * 2 + 1) * source->height * 128) / screen->height - 128;
        int sy = v < 0 ? 0 : (int)(v >> 8);
        unsigned fy = v < 0 ? 0 : (unsigned)(v & 255);
        int sy_next = sy + 1 < source->height ? sy + 1 : sy;
        const uint16_t *top = source->pixels + (size_t)sy * (size_t)source->width;
        const uint16_t *bottom = source->pixels + (size_t)sy_next * (size_t)source->width;
        uint16_t *out = screen->pixels + (size_t)y * (size_t)screen->width;
        for (int x = 0; x < screen->width; x++) {
            int64_t u = (((int64_t)x * 2 + 1) * source->width * 128) / screen->width - 128;
            int sx = u < 0 ? 0 : (int)(u >> 8);
            unsigned fx = u < 0 ? 0 : (unsigned)(u & 255);
            int sx_next = sx + 1 < source->width ? sx + 1 : sx;
            out[x] = sample(top[sx], top[sx_next], bottom[sx], bottom[sx_next], fx, fy);
        }
    }
    return true;
}

/* Provide map-fit percentage through the host's camera filter: width, height, columns, rows and,
   optionally, a fifth extra that is 1 for a room and 0 outdoors (without it, the old behaviour).
   Handles "camera_fit". */
static int camera_fit(int value, const int *extra, int count, void *user) {
    (void)user;
    if (count != 4 && count != 5)
        return value;
    return (int)wine_mod_camera_fit_percent(extra[0], extra[1], (unsigned)extra[2], (unsigned)extra[3],
                                            count == 4 || extra[4] != 0);
}

/* Keep original option writes enabled while custom camera policy is active. Handles
   "options_write". */
static int options_write(int value, const int *extra, int count, void *user) {
    (void)extra;
    (void)count;
    (void)user;
    return api.c2r_enabled(api.mod_id) ? 1 : value;
}

/* Provide the adjusted field percentage through the host camera-scale filter. Handles
   "camera_scale". */
static int camera_scale(int value, const int *extra, int count, void *user) {
    (void)user;
    if (count != 4)
        return value;
    C2rScope scope = {(unsigned)value, 0, 0};
    wine_mod_camera_adjust(&scope, extra[0], extra[1], extra[2], (unsigned)extra[3]);
    return (int)scope.percent;
}

/* Route settings, field camera changes and custom resampling through public scene events. */
static void scene_event(void *payload, void *user) {
    (void)user;
    C2rSceneEvent *event = payload;
    switch (event->operation) {
    case C2R_SETTINGS_LOADED:
        event->handled = 1;
        event->result = event->result && wine_mod_camera_open(event->directory);
        break;
    case C2R_SCENE_SCOPE:
        if (event->refresh_map)
            wine_mod_camera_adjust_map(event->scope, event->width, event->height, event->menu, event->option,
                                       event->columns, event->rows, &event->map);
        else
            wine_mod_camera_adjust(event->scope, event->width, event->height, event->menu, event->option);
        break;
    case C2R_OPTIONS_CHANGED:
        event->result = wine_mod_camera_forget();
        break;
    case C2R_SCENE_READY:
        if (event->value == 1 && (!api.c2r_enabled(api.mod_id) || !event->game || event->game->menu != 2))
            break;
        event->handled = 1;
        event->result = wine_mod_camera_sync(event->game);
        break;
    case C2R_CAMERA_CONTROL:
        if (!api.c2r_enabled(api.mod_id) || event->game->menu != 2)
            break;
        event->handled = 1;
        event->result = event->wheel ? wine_mod_camera_wheel(event->game, event->notches) : wine_mod_camera_zoom_button(event->game);
        break;
    case C2R_SETTING_READ:
    case C2R_SETTING_WRITE:
        if (!event->mod_id || strcmp(event->mod_id, api.mod_id) || !event->setting || strcmp(event->setting, "percent"))
            break;
        event->handled = 1;
        if (event->operation == C2R_SETTING_WRITE)
            event->result = wine_mod_camera_set_percent(event->game, event->value, event->error, event->error_size);
        else {
            event->value = wine_mod_camera_get_percent(event->game);
            event->result = 1;
        }
        break;
    case C2R_SCENE_SCALE:
        if (event->value == 100 || event->value == 150 || event->value == 200)
            break;
        event->handled = 1;
        event->result = wine_mod_camera_scale(event->source, event->screen, event->value, event->following_pixel);
        break;
    }
}

/* Register camera scene callbacks and fit, scale and option-write filters. */
int chroisen2r_mod_init(const C2rModApi *host) {
    if (!host || host->version != CHROISEN2R_MOD_API_VERSION)
        return 1;
    api = *host;
    const char *const events[] = {"settings_loaded", "scene_scope", "options_changed", "scene_ready", "camera_control", "setting", "scene_scale"};
    for (unsigned i = 0; i < sizeof(events) / sizeof(*events); i++)
        api.c2r_on(events[i], scene_event, NULL);
    api.c2r_filter_int("camera_fit", camera_fit, NULL);
    api.c2r_filter_int("camera_scale", camera_scale, NULL);
    api.c2r_filter_int("options_write", options_write, NULL);
    return 0;
}
