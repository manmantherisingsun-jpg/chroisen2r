/* Input-dependent HUD presentation. Game actions and bindings remain host-owned. */
#define C2R_BUILTIN_ID adaptive_controls
#include "../../api/chroisen2r_mod.h"
#include <stdio.h>
#include <string.h>

static C2rModApi api;
/* phones start in touch mode, so the title doesn't show ENTER / SPACE / ESC before the first tap. */
#ifdef __ANDROID__
#define START_MODE 1
#else
#define START_MODE 3
#endif
static unsigned last_mode = START_MODE;
static unsigned drawn_mode = START_MODE;
static unsigned target_mode = START_MODE;
static uint64_t changed_at;
static unsigned opacity;

/* Choose forced HUD prompt mode or the last observed input path. */
static unsigned mode(void) {
    unsigned forced = api.c2r_setting(api.mod_id, "mode");
    return forced ? forced : last_mode;
}

/* Track touch, controller or keyboard activity while the adaptive HUD is enabled. Handles
   "input_activity". */
static void activity(void *payload, void *user) {
    (void)user;
    if (!api.c2r_enabled(api.mod_id))
        return;
    C2rInputActivity *event = payload;
    if (event->path != C2R_INPUT_TOUCH && event->path != C2R_INPUT_CONTROLLER && event->path != C2R_INPUT_KEYBOARD)
        return;
#ifdef __ANDROID__
    /* the phone's Back button comes in as a key (Escape), so on Android a key never switches to keyboard
       hints; touch and controller still do. Picking "keyboard" in the mod's settings still forces them. */
    if (event->path == C2R_INPUT_KEYBOARD)
        return;
#endif
    unsigned next = event->path == C2R_INPUT_TOUCH ? 1 : event->path == C2R_INPUT_CONTROLLER ? 2 : 3;
    if (next != last_mode) {
        last_mode = next;
    }
}

/* Select adaptive prompt mode through the host's binding_prompt_mode filter. Handles
   "binding_prompt_mode". */
static int binding_display(int value, const int *extra, int count, void *user) {
    (void)extra; (void)count; (void)user;
    return api.c2r_enabled(api.mod_id) ? (int)mode() : value;
}
/* Override controller glyph family only when the player explicitly selects one. Handles
   "binding_prompt_family". */
static int binding_glyphs(int value, const int *extra, int count, void *user) {
    (void)extra; (void)count; (void)user;
    unsigned forced = api.c2r_setting(api.mod_id, "glyphs");
    return api.c2r_enabled(api.mod_id) && forced ? (int)forced : value;
}

/* Hide the movement HUD for non-touch input while preserving host-owned action controls. Handles
   "hud_mask". */
static int hud_mask(int value, const int *extra, int count, void *user) {
    (void)user;
    if (!api.c2r_enabled(api.mod_id) || mode() == 1 || count != 1 || extra[0] != 2)
        return value;
    /* The original action pipeline still owns every button and overlay. */
    return value & ~1;
}

/* Lay out smaller field actions for non-touch input while retaining their original indices. Handles
   "hud_actions". */
static void layout(void *payload, void *user) {
    (void)user;
    if (!api.c2r_enabled(api.mod_id) || mode() == 1)
        return;
    C2rHudActions *hud = payload;
    hud->percent = 75;
    int right = hud->width - 12;
    for (int position = 0; position < 6; position++) {
        /* Preserve action indices while placing skills 1..5 from left to right. */
        int i = position ? 6 - position : 0;
        int w = (hud->sizes[i][0] + 2) * 75 / 100;
        int h = (hud->sizes[i][1] + 2) * 75 / 100;
        hud->centers[i][0] = right - w / 2;
        hud->centers[i][1] = hud->height - 14 - h / 2;
        right -= w + 10;
    }
}

/* Choose the player's glyph override or the host-provided controller family. */
static unsigned glyph_family(const C2rOverlay *overlay) {
    unsigned glyphs = api.c2r_setting(api.mod_id, "glyphs");
    return glyphs ? glyphs : overlay->family;
}

/* Measure a bound action hint using the selected controller glyph family. */
static int prompt_width(const C2rOverlay *overlay, const C2rBindingPrompt *bound, unsigned current) {
    return c2r_binding_prompt_width(overlay, bound, current, glyph_family(overlay));
}
/* Draw one bound action hint with the current fade opacity and width limit. */
static void hint(C2rOverlay *overlay, const C2rBindingPrompt *bound, unsigned current, int x, int y, int limit) {
    c2r_binding_hint(overlay, bound, current, x, y, limit, glyph_family(overlay), opacity);
}
/* Draw the available binding for an action, retaining the last match as fallback. */
static void action_hint(C2rOverlay *overlay, const char *action, unsigned current, int x, int y) {
    const C2rBindingPrompt *fallback = NULL;
    for (size_t i = 0; i < overlay->binding_count; i++)
        if (!strcmp(overlay->bindings[i].action, action)) {
            fallback = &overlay->bindings[i];
            if (c2r_binding_available(fallback, current)) {
                hint(overlay, fallback, current, x, y, overlay->screen.width - 16);
                return;
            }
        }
    if (fallback) hint(overlay, fallback, current, x, y, overlay->screen.width - 16);
}

#if !defined(__ANDROID__) && !defined(CHROISEN_IOS) && !defined(__EMSCRIPTEN__)
/* The original button center is not a badge anchor: its artwork occupies the
   surrounding 80-pixel box. Reserve a separate row outside that box. */
static void outside_hint(C2rOverlay *overlay,const char *action,unsigned current,int x,int y,int radius) {
    int next=y+radius+16;
    if(next+16>=overlay->screen.height)next=y-radius-16;
    if(next<16 || next+16>=overlay->screen.height)return;
    action_hint(overlay,action,current,x,next);
}
#endif

/* Group confirm and back actions for menu hint placement. */
static int menu_action(const char *action, unsigned group) {
    return group ? !strcmp(action, "back") || !strcmp(action, "back-alt") || !strcmp(action, "device-back") :
                   !strcmp(action, "confirm") || !strcmp(action, "confirm-alt");
}

/* Select available menu bindings while suppressing duplicate physical prompts. */
static int menu_binding(const C2rOverlay *overlay, size_t index, unsigned group, unsigned current) {
    const C2rBindingPrompt *bound = &overlay->bindings[index];
    if (!menu_action(bound->action, group) || !c2r_binding_available(bound, current)) return 0;
    for (size_t i = 0; i < index; i++) {
        const C2rBindingPrompt *other = &overlay->bindings[i];
        if (!menu_action(other->action, group) || !c2r_binding_available(other, current)) continue;
        if (current == 3 ? !strcmp(other->keyboard, bound->keyboard) :
            other->button == bound->button && other->hold == bound->hold && !strcmp(other->controller, bound->controller))
            return 0;
    }
    return 1;
}

/* Reserve the lower strip for the title version label and original menu artwork. */
static void menu_prompts(C2rOverlay *overlay, unsigned current) {
    const int inset = 12, gap = 8, row = 30;
    int right = overlay->screen.width - inset;
    int y = overlay->screen.height - inset - 14 - 42;
    if (right - inset < 72) return;
    for (int group = 1; group >= 0; group--) {
        int x = right;
        int any = 0;
        for (size_t i = 0; i < overlay->binding_count; i++)
            any |= menu_binding(overlay, i, (unsigned)group, current);
        if (!any) continue;
        if (y < inset + 10) return;
        const char *label = group ? "BACK" : "CONFIRM";
        int label_width = (int)strlen(label) * 6;
        c2r_binding_letters(&overlay->screen, label, x - label_width, y - 3, 0xffff, opacity);
        x -= label_width + gap;
        /* Traverse backwards so payload order is also the left-to-right order. */
        for (size_t i = overlay->binding_count; i-- > 0;) {
            if (!menu_binding(overlay, i, (unsigned)group, current)) continue;
            const C2rBindingPrompt *bound = &overlay->bindings[i];
            int width = prompt_width(overlay, bound, current);
            if (x - width < inset) {
                x = right;
                y -= row;
            }
            if (y < inset + 10) return;
            int limit = x - inset;
            if (width > limit) width = limit;
            hint(overlay, bound, current, x - width + width / 2, y, width);
            x -= width + gap;
        }
        y -= row;
    }
}

/* Fade and draw contextual action hints without changing the host's gameplay bindings. Handles
   "overlay_draw". */
static void draw(void *payload, void *user) {
    (void)user;
    if (!api.c2r_enabled(api.mod_id))
        return;
    C2rOverlay *overlay = payload;
    unsigned current = mode();
    if (current != target_mode) {
        target_mode = current;
        if (current != 1)
            drawn_mode = current;
        changed_at = overlay->now_ms;
    }
    unsigned elapsed = overlay->now_ms >= changed_at ? (unsigned)(overlay->now_ms - changed_at) : 0;
    unsigned fade = elapsed >= 120 ? 255 : elapsed * 255 / 120;
    if (current == 1) {
        opacity = 255 - fade;
        if (fade == 255)
            drawn_mode = 1;
    } else {
        opacity = fade;
    }
    if (!opacity || current == 1 || drawn_mode == 1)
        return;
    if (overlay->event_skip_visible) {
        /* Place a binding cap below the original plate, keeping its art uncovered. */
        action_hint(overlay, "skip", drawn_mode, overlay->event_skip_center[0], overlay->event_skip_center[1] + 36);
    }
    if (!overlay->field) {
        if (api.c2r_setting(api.mod_id, "show_menu_prompts"))
            menu_prompts(overlay, drawn_mode);
        return;
    }
    C2rHudActions action_layout = overlay->action_layout;
    if (action_layout.width == overlay->screen.width && action_layout.height == overlay->screen.height)
        for (unsigned i = 0; i < 6; i++) {
            char action[16];
            if (i) snprintf(action, sizeof(action), "skill%u", i);
            else snprintf(action, sizeof(action), "attack");
            int w = action_layout.sizes[i][0] * (int)action_layout.percent / 100;
            int h = action_layout.sizes[i][1] * (int)action_layout.percent / 100;
#if !defined(__ANDROID__) && !defined(CHROISEN_IOS) && !defined(__EMSCRIPTEN__)
            (void)w;
            outside_hint(overlay,action,drawn_mode,action_layout.centers[i][0],action_layout.centers[i][1],(h+1)/2);
#else
            action_hint(overlay, action, drawn_mode, action_layout.centers[i][0] + w / 2 - 8,
                 action_layout.centers[i][1] - h / 2 + 8);
#endif
        }
    static const char *actions[] = {"menu", "save", "chro-shop", "zoom", "bar-switch"};
    for (unsigned i = 0; i < 5; i++) {
        int x = overlay->hud_centers[i][0], y = overlay->hud_centers[i][1];
        if (x <= 0 || y <= 0) continue;
#if !defined(__ANDROID__) && !defined(CHROISEN_IOS) && !defined(__EMSCRIPTEN__)
        outside_hint(overlay,actions[i],drawn_mode,x,y,40);
#else
        if (x + 25 >= overlay->screen.width) x = overlay->screen.width - 26;
        action_hint(overlay, actions[i], drawn_mode, x + 16, y + 15);
#endif
    }
}

/* Register adaptive HUD events and prompt filters after validating the host API. */
int chroisen2r_mod_init(const C2rModApi *host) {
    if (!host || host->version != CHROISEN2R_MOD_API_VERSION)
        return 1;
    api = *host;
    last_mode = drawn_mode = target_mode = START_MODE;
    changed_at = 0;
    opacity = 0;
    api.c2r_on("input_activity", activity, NULL);
    api.c2r_on("overlay_draw", draw, NULL);
    api.c2r_filter_int("hud_mask", hud_mask, NULL);
    api.c2r_filter_int("binding_prompt_mode", binding_display, NULL);
    api.c2r_filter_int("binding_prompt_family", binding_glyphs, NULL);
    api.c2r_on("hud_actions", layout, NULL);
    return 0;
}
