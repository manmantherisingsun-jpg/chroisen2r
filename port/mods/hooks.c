/* host seams of the port mod loader (host code). Each one returns its input untouched when no
   mod is enabled, so an all-off run is the vanilla run.

   - port_mods_timer: Java setTimer. TimerCB (decomp/module-02/timer-cb.c) asks for 100 - 15 * speed + FrameDelay in
     the field; "game_tick_period_ms" may shorten that period (game_speed), never lengthen it.
   - port_mods_after_tick: "tick", "frame", and "map_changed" and "level_up", which are derived by polling
     original globals after each timerCallbackN.
   - port_mods_present: "present" on the finished RGB565 framebuffer (upscaling). */
#include "port-mods.h"
#include "input-host.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int trace = -1; /* C2R_MODS_TRACE=1: print the eligibility inputs and every turbo repeat */

int port_mods_timer(int period) {
    PortGameState s;
    int extra[6], base, field, filtered;
    if (!port_mods_active() || period <= 0) return period;
    if (trace < 0) trace = getenv("C2R_MODS_TRACE") != NULL;
    port_game_state(&s);
    if (s.menu != 2 || s.speed < 0 || s.speed > 6) return period;
    base = 100 - 15 * s.speed;
    /* Only the complete field request; FrameDelay keeps its native 32-bit sum. */
    if ((unsigned)base + (unsigned)s.frameDelay != (unsigned)period) return period;
    field = s.loaded && s.ended && !s.popup && !s.fading && !s.blocked;
    if (trace) {
        static char last[160];
        char now[160];
        snprintf(now, sizeof now, "menu %d speed %d delay %d loaded %d ended %d popup %d fading %d blocked %d",
                 s.menu, s.speed, s.frameDelay, s.loaded, s.ended, s.popup, s.fading, s.blocked);
        if (strcmp(now, last)) fprintf(stderr, "mods trace: period %d %s\n", period, now), strcpy(last, now);
    }
    extra[0] = s.menu;
    extra[1] = s.speed;
    extra[2] = base;
    extra[3] = s.frameDelay;
    extra[4] = field;
    extra[5] = 1; /* the port has no timing panel */
    filtered = port_mods_filter_int("game_tick_period_ms", period, 6, extra);
    return filtered > 0 && filtered <= period ? filtered : period;
}

static uint32_t frameCount;
static int keyboardHeld, padAttackHeld;

void port_mods_input(int event, int x, int y) {
    C2rAttackInput input;
    if (!port_mods_active()) return;
    memset(&input, 0, sizeof input);
#if defined(__ANDROID__) || defined(C2R_TOUCH_HOST)
    if (event >= 23 && event <= 25) {
        extern void android_attack_input(int, int, int);
        android_attack_input(event, x, y);
    }
#endif
    if ((event == 2 || event == 3) && x == -5) {
        if ((event == 2) == keyboardHeld) return; /* key repeat and stray releases are not edges */
        keyboardHeld = event == 2;
        input.path = C2R_INPUT_KEYBOARD;
        input.down = keyboardHeld;
        if (trace > 0) fprintf(stderr, "mods trace: attack key %s at frame %u\n", keyboardHeld ? "down" : "up", frameCount);
        port_mods_event("attack_input", &input);
    }
}

void port_mods_after_event(void) {
    if (port_mods_active()) port_game_hotbar();
}

extern void port_draw_before_tick(void); /* draw-camera.c */
void port_mods_before_tick(void (*inject)(int event, int x, int y)) {
    PortGameState s;
    int extra[1], repeat;
    port_draw_before_tick(); /* camera_zoom scene_ready + option save; restores a custom zoom when off */
    if (!port_mods_active()) return;
    port_game_state(&s);
    if (s.menu != 2 || !s.loaded || !s.ended || s.popup || s.fading) {
        /* Outside an idle field every held attack is released. */
        C2rAttackInput input;
        memset(&input, 0, sizeof input);
        input.release_all = 1;
        if (trace > 0 && keyboardHeld) fprintf(stderr, "mods trace: release all at frame %u (menu %d popup %d)\n", frameCount, s.menu, s.popup);
        port_mods_event("attack_input", &input);
        keyboardHeld = padAttackHeld = 0;
        return;
    }
    /* The pad's hold is read live before every tick, so a lost release can't leave it stuck. */
    if (port_input_pad_attack_held() != padAttackHeld) {
        C2rAttackInput input;
        memset(&input, 0, sizeof input);
        padAttackHeld = !padAttackHeld;
        input.path = C2R_INPUT_CONTROLLER;
        input.down = padAttackHeld;
        port_mods_event("attack_input", &input);
    }
    extra[0] = (int)frameCount;
    repeat = port_mods_filter_int("attack_repeat", 0, 1, extra);
#if defined(__ANDROID__) || defined(C2R_TOUCH_HOST)
    if (repeat == C2R_INPUT_TOUCH + 1 && !s.blocked) {
        extern int android_attack_held(void);
        if (android_attack_held()) inject(2, -5, 0);
    }
#endif
    if (repeat == C2R_INPUT_CONTROLLER + 1 && padAttackHeld && !s.blocked) {
        if (trace > 0) fprintf(stderr, "mods trace: turbo attack (controller) at frame %u\n", frameCount);
        inject(2, -5, 0);
    }
    if (repeat == C2R_INPUT_KEYBOARD + 1 && keyboardHeld) {
        if (trace > 0) fprintf(stderr, "mods trace: turbo attack at frame %u\n", frameCount);
        inject(2, -5, 0);
    }
}

static int lastMap = -1, lastLevel = -1;

void port_mods_after_tick(uint64_t now_ms) {
    PortGameState s;
    C2rTick tick;
    C2rFrame frame;
    if (!port_mods_active()) return;
    port_game_hotbar(); /* a save written in the middle of a slide loads as one */
    port_game_state(&s);
    tick.frame = frameCount++;
    port_mods_event("tick", &tick);
    if (s.loaded && s.menu == 2) {
        if (lastMap >= 0 && s.map != lastMap) port_mods_event("map_changed", NULL);
        if (lastLevel >= 0 && s.level > lastLevel) port_mods_event("level_up", NULL);
        lastMap = s.map;
        lastLevel = s.level;
    } else if (!s.loaded) {
        lastMap = lastLevel = -1; /* title / slot screens: a reload is not a map change */
    }
    memset(&frame, 0, sizeof frame);
    frame.now_ms = now_ms;
    frame.loaded = s.loaded;
    frame.ended = s.ended;
    frame.menu = s.menu;
    frame.popup = s.popup;
    frame.blocked = s.blocked;
    frame.fading = s.fading;
    frame.dungeon_active = s.dungeon;
    port_mods_event("frame", &frame);
}

int port_mods_present(const uint16_t *pixels, int width, int height, int targetWidth, int targetHeight,
                      const uint16_t **out, int *outWidth, int *outHeight, int *linear) {
    static uint16_t *buffer;
    static size_t capacity;
    C2rPresent p;
    size_t need = (size_t)width * (size_t)height * 16; /* up to 4x per axis */
    if (!port_mods_active()) return 0;
    if (capacity < need) {
        free(buffer);
        if (!(buffer = malloc(need * sizeof *buffer))) return capacity = 0, 0;
        capacity = need;
    }
    memset(&p, 0, sizeof p);
    p.pixels = pixels;
    p.width = width;
    p.height = height;
    p.pitch_pixels = width;
    p.target_width = targetWidth;
    p.target_height = targetHeight;
    p.out = buffer;
    p.out_capacity = capacity;
    p.can_prescale = 0; /* no GPU prescale path: mods write the CPU output */
    port_mods_event("present", &p);
    if (p.out_width <= 0 || p.out_height <= 0 || (size_t)p.out_width * (size_t)p.out_height > capacity) return 0;
    *out = buffer;
    *outWidth = p.out_width;
    *outHeight = p.out_height;
    *linear = p.linear;
    return 1;
}
