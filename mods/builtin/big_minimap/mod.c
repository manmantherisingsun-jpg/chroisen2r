/* Enlarged grid rendering and hit geometry; the original renderer stays in the host. */
#define C2R_BUILTIN_ID big_minimap
#include "../../api/chroisen2r_mod.h"
#include <stdbool.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static C2rModApi api;
static unsigned percent;

/* Check the minimap percentage against the public setting range and step. */
static bool valid(unsigned value) {
    C2rSettingBounds bounds;
    return api.c2r_setting_bounds(api.mod_id, "percent", &bounds) && value >= bounds.minimum &&
        value <= bounds.maximum && (value - bounds.minimum) % bounds.step == 0;
}

/* Load minimap scale, importing the legacy sidecar only when no current setting exists. */
static bool open_settings(const char *directory) {
    percent = api.c2r_setting(api.mod_id, "percent");
    if (api.c2r_setting_stored(api.mod_id, "percent"))
        return true;
    if (!directory || !directory[0])
        return false;
    char path[4096];
    int length = snprintf(path, sizeof(path), "%s/big-minimap.dat", directory);
    if (length < 0 || (size_t)length >= sizeof(path))
        return false;
    FILE *file = fopen(path, "rb");
    if (!file)
        return errno == ENOENT;
    char header[80], tail;
    unsigned stored;
    if (fgets(header, sizeof(header), file) && !strcmp(header, "chroisen2r-big-minimap-v1\n") &&
        fscanf(file, "percent %u %c", &stored, &tail) == 1 && valid(stored)) {
        percent = stored;
        api.c2r_import_setting(api.mod_id, "percent", percent);
    }
    fclose(file);
    return true;
}

/* Fit the enlarged dungeon map around the status strip and gameplay controls. */
static bool rectangle(const C2rHudLayer *layer, int rect[4]) {
    if (!layer->visible || !api.c2r_enabled(api.mod_id))
        return false;
    int width = (int)layer->columns * 8 + 1;
    int height = (int)layer->rows * 8 + 1;
    unsigned scale = percent;
    /* The status strip, movement controls and right action column remain clear. */
    if (width * (int)scale / 100 > layer->width / 3)
        scale = (unsigned)(layer->width / 3 * 100 / width);
    if (height * (int)scale / 100 > layer->height - 220)
        scale = (unsigned)((layer->height - 220) * 100 / height);
    rect[0] = 16;
    rect[1] = 100;
    rect[2] = width * (int)scale / 100;
    rect[3] = height * (int)scale / 100;
    return rect[2] > 0 && rect[3] > 0;
}

/* Resample the host's dungeon-map layer into the enlarged translucent minimap. Handles "hud_draw". */
static void draw(void *payload, void *user) {
    (void)user;
    C2rHudLayer *layer = payload;
    int rect[4];
    if (strcmp(layer->name, "dungeon_map") || !rectangle(layer, rect))
        return;
    layer->handled = 1;
    const C2rImage *screen = layer->screen;
    size_t count = (size_t)screen->width * (size_t)screen->height;
    uint16_t *pixels = calloc(count, sizeof(*pixels));
    if (!pixels)
        return;
    C2rImage isolated = {screen->width, screen->height, pixels};
    /* The original anchor has a 40-pixel inset; (48,48) rasterizes at (8,8). */
    bool ok = api.c2r_game_draw_layer(&isolated, 48, 48);
    int width = (int)layer->columns * 8 + 1;
    int height = (int)layer->rows * 8 + 1;
    if (ok) {
        for (int y = 0; y < rect[3]; y++) {
            for (int x = 0; x < rect[2]; x++) {
                uint16_t color = pixels[(size_t)(8 + y * height / rect[3]) * (size_t)screen->width + 8 + x * width / rect[2]];
                uint16_t *target = screen->pixels + (size_t)(rect[1] + y) * (size_t)screen->width + rect[0] + x;
                unsigned red = ((color >> 11) * 25 + (*target >> 11) * 7) / 32;
                unsigned green = (((color >> 5) & 63) * 25 + ((*target >> 5) & 63) * 7) / 32;
                unsigned blue = ((color & 31) * 25 + (*target & 31) * 7) / 32;
                *target = (uint16_t)(red << 11 | green << 5 | blue);
            }
        }
    }
    free(pixels);
    layer->result = ok;
}

/* Expose the same enlarged dungeon-map rectangle to the host's HUD hit testing. Handles
   "hud_layout". */
static void layout(void *payload, void *user) {
    (void)user;
    C2rHudLayer *layer = payload;
    if (!strcmp(layer->name, "dungeon_map") && rectangle(layer, layer->rect))
        layer->handled = 1;
}

/* Load, read or persist minimap scale through the host's settings events. Handles
   "settings_loaded", "setting". */
static void scene(void *payload, void *user) {
    (void)user;
    C2rSceneEvent *event = payload;
    if (event->operation == C2R_SETTINGS_LOADED) {
        event->handled = 1;
        event->result = open_settings(event->directory) && event->result;
        return;
    }
    if (!event->mod_id || strcmp(event->mod_id, api.mod_id) || !event->setting || strcmp(event->setting, "percent"))
        return;
    event->handled = 1;
    if (event->operation == C2R_SETTING_READ) {
        event->value = percent;
        event->result = 1;
    } else if (event->operation == C2R_SETTING_WRITE && valid(event->value)) {
        event->result = api.c2r_store_setting(api.mod_id, "percent", event->value, event->error, event->error_size);
        if (event->result)
            percent = event->value;
    }
}

/* Register minimap settings, rendering and layout callbacks after validating the host API. */
int chroisen2r_mod_init(const C2rModApi *host) {
    if (!host || host->version != CHROISEN2R_MOD_API_VERSION)
        return 1;
    api = *host;
    percent = api.c2r_setting(api.mod_id, "percent");
    api.c2r_on("settings_loaded", scene, NULL);
    api.c2r_on("setting", scene, NULL);
    api.c2r_on("hud_draw", draw, NULL);
    api.c2r_on("hud_layout", layout, NULL);
    return 0;
}
