/* SDL2 backend (window, real-time pacing, touch/keys, WAV sound from the APK). Host code.
   The Android app always uses this backend. On the desktop it is the fallback: the build links it when the
   target has no SDL3 runtime but an SDL2 one (/usr/lib32/libSDL2-2.0.so* for i386, /usr/lib/libSDL2-2.0.so* for
   --arch x86_64), and then there is no launcher window. backend-sdl3.c is the desktop's first choice.

   Input: the left mouse button is the finger (events 23 press, 25 drag, 24 release, as Android touch);
   by default arrows / WASD are the keypad directions (-1 up, -2 down, -3 left, -4 right), Z / Enter / Space
   the attack key (-5), Escape / Backspace the Android back button (TouchBackBtnN); --bindings FILE rebinds them
   and --window/--fullscreen/--scale-mode/--volume set the window and mixer (host-settings.c). Key down is event 2, key up
   event 3 (KeyProc). SDL_RenderSetLogicalSize maps window mouse coordinates back to the canvas.
   Sound: GamePlaySound("NNN", loop, _) plays res/raw/soundNNN.wav; loop 1 is the music channel.
   --sdl-shot FILE writes the renderer's last frame (read back from the window) as a BMP before exit. */
#include "backend.h"
#include "viewport.h"
#if C2R_HOST_SDL == 2
#include "apk.h"
#include "../mods/input-host.h"
#include <SDL2/SDL.h>
#ifdef __ANDROID__
#include "../app/app-overlay.h" /* the game-styled in-game menu (port/app/app-overlay.c) */
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { VOICES = 8 };
typedef struct { Uint8 *data; Uint32 size; char name[16]; } Clip;
typedef struct { const Clip *clip; Uint32 at; int loop; } Voice;

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;
static SDL_AudioDeviceID audio;
static SDL_AudioSpec spec;
static Clip clips[256];
static int nclips;
static Voice voices[VOICES + 1]; /* voices[0] is music */
static SDL_Keycode bindings[BIND_ACTIONS][BIND_KEYS]; /* from hostSettings (--bindings) */
static SDL_GameController *gamepad; /* controller_support, opened only while the mod is on */
static int width, height;

static const Clip *clip(const char *name) {
    char path[64];
    long size;
    unsigned char *bytes;
    SDL_AudioSpec in;
    SDL_AudioCVT cvt;
    Uint8 *pcm;
    Uint32 length;
    int i;
    for (i = 0; i < nclips; i++) if (!strcmp(clips[i].name, name)) return clips[i].data ? &clips[i] : NULL;
    if (nclips == 256) return NULL;
    snprintf(clips[nclips].name, sizeof clips[nclips].name, "%s", name);
    snprintf(path, sizeof path, "res/raw/sound%s.wav", name);
    if (!(bytes = apk_read(path, &size))) return nclips++, NULL;
    if (!SDL_LoadWAV_RW(SDL_RWFromConstMem(bytes, (int)size), 1, &in, &pcm, &length)) {
        free(bytes);
        return nclips++, NULL;
    }
    free(bytes);
    if (SDL_BuildAudioCVT(&cvt, in.format, in.channels, in.freq, spec.format, spec.channels, spec.freq) > 0) {
        cvt.len = (int)length;
        cvt.buf = SDL_malloc((size_t)length * (size_t)cvt.len_mult);
        memcpy(cvt.buf, pcm, length);
        SDL_FreeWAV(pcm);
        SDL_ConvertAudio(&cvt);
        clips[nclips].data = cvt.buf;
        clips[nclips].size = (Uint32)cvt.len_cvt;
    } else {
        clips[nclips].data = pcm;
        clips[nclips].size = length;
    }
    return &clips[nclips++];
}

static void mix(void *unused, Uint8 *out, int n) {
    Sint16 *dst = (Sint16 *)out;
    int i, v, samples = n / 2;
    (void)unused;
    memset(out, 0, (size_t)n);
    for (v = 0; v <= VOICES; v++) {
        Voice *voice = &voices[v];
        for (i = 0; voice->clip && i < samples; i++) {
            int s;
            if (voice->at + 2 > voice->clip->size) {
                if (!voice->loop) { voice->clip = NULL; break; }
                voice->at = 0;
            }
            s = dst[i] + *(const Sint16 *)(voice->clip->data + voice->at) * (v ? hostSettings.effects : hostSettings.music) /
                                  (v ? 200 : 300);
            dst[i] = (Sint16)(s > 32767 ? 32767 : s < -32768 ? -32768 : s);
            voice->at += 2;
        }
    }
}

void backend_sound(const char *name, int loop, int unused) {
    const Clip *c;
    int v;
    (void)unused;
    if (!audio) return;
    SDL_LockAudioDevice(audio);
    if (!name) voices[0].clip = NULL;
    else if ((c = clip(name)) != NULL) {
        if (loop == 1) voices[0].clip = c, voices[0].at = 0, voices[0].loop = 1;
        else {
            for (v = 1; v < VOICES && voices[v].clip; v++) {}
            voices[v].clip = c, voices[v].at = 0, voices[v].loop = 0;
        }
    }
    SDL_UnlockAudioDevice(audio);
}

int backend_open(int w, int h, const char *apk) {
    SDL_AudioSpec want;
    (void)apk;
    width = w;
    height = h;
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS |
                 (port_input_pad_enabled() ? SDL_INIT_GAMECONTROLLER : 0))) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 0;
    }
    if (backend_no_input) SDL_SetHint(SDL_HINT_WINDOW_NO_ACTIVATION_WHEN_SHOWN, "1");
    {
        char names[BIND_ACTIONS][BIND_KEYS][32];
        int a, k;
        if (!host_bindings(hostSettings.bindings, names)) return 0;
        for (a = 0; a < BIND_ACTIONS; a++)
            for (k = 0; k < BIND_KEYS; k++)
                if (names[a][k][0] && (bindings[a][k] = SDL_GetKeyFromName(names[a][k])) == SDLK_UNKNOWN)
                    fprintf(stderr, "--bindings: unknown SDL key name \"%s\" (ignored)\n", names[a][k]);
    }
    if (hostSettings.linear) SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
    window = SDL_CreateWindow("Chroisen2R", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, hostSettings.windowW,
                              hostSettings.windowH,
                              SDL_WINDOW_RESIZABLE | (hostSettings.fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0));
    renderer = window ? SDL_CreateRenderer(window, -1, backend_no_input ? 0 : SDL_RENDERER_PRESENTVSYNC) : NULL;
    if (renderer && !w) {
        int ww = 0, wh = 0;
        if (SDL_GetRendererOutputSize(renderer, &ww, &wh) || ww <= 0 || wh <= 0) SDL_GetWindowSize(window, &ww, &wh);
        w = port_viewport_width(ww, wh);
        if (!w) w = PORT_DEFAULT_WIDTH;
        fprintf(stderr, "canvas auto: window %dx%d -> %dx%d\n", ww, wh, w, h);
        width = w;
    }
    texture = renderer ? SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB565, SDL_TEXTUREACCESS_STREAMING, w, h) : NULL;
    if (!texture) {
        fprintf(stderr, "SDL window: %s\n", SDL_GetError());
        return 0;
    }
    /* SDL2 has no stretch presentation that keeps the mouse mapping: stretch falls back to letterbox. */
    SDL_RenderSetLogicalSize(renderer, w, h);
    SDL_RenderSetIntegerScale(renderer, hostSettings.scaleMode == SCALE_INTEGER);
    if (hostSettings.scaleMode == SCALE_STRETCH) fprintf(stderr, "--scale-mode stretch: SDL2 backend uses letterbox\n");
    fprintf(stderr, "SDL2 %s video\n", SDL_GetCurrentVideoDriver());
    SDL_zero(want);
    want.freq = 22050;
    want.format = AUDIO_S16SYS;
    want.channels = 1;
    want.samples = 1024;
    want.callback = mix;
    audio = SDL_OpenAudioDevice(NULL, 0, &want, &spec, 0);
    if (audio) SDL_PauseAudioDevice(audio, 0);
    fprintf(stderr, "SDL2 audio %s\n", audio ? "on" : "off");
    return w; /* the canvas width the window was made for */
}

/* Bound action of a key: BIND_UP..BIND_BACK, or -1. */
static int action(SDL_Keycode key) {
    int a, k;
    for (a = 0; a < BIND_ACTIONS; a++)
        for (k = 0; k < BIND_KEYS; k++)
            if (bindings[a][k] && bindings[a][k] == key) return a;
    return -1;
}

/* Keypad code of a key (-1 up, -2 down, -3 left, -4 right, -5 attack), or 0. */
static int keypad(SDL_Keycode key) {
    int a = action(key);
    return a >= BIND_UP && a <= BIND_ATTACK ? -1 - a : 0;
}

/* Read the frame back from the renderer (what the window shows, at its output size) and save it as BMP.
   The logical size is lifted for the read so the NULL rectangle is the whole output, which the surface is
   sized for (the window manager may have resized the window). */
static void save_shot(void) {
    SDL_Surface *surface;
    int w = 0, h = 0, failed;
    if (!backend_shot_path) return;
    SDL_RenderSetLogicalSize(renderer, 0, 0);
    SDL_RenderSetViewport(renderer, NULL);
    SDL_GetRendererOutputSize(renderer, &w, &h);
    surface = w > 0 && h > 0 ? SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_ARGB8888) : NULL;
    failed = !surface || SDL_RenderReadPixels(renderer, NULL, SDL_PIXELFORMAT_ARGB8888, surface->pixels, surface->pitch) ||
             SDL_SaveBMP(surface, backend_shot_path);
    if (failed) fprintf(stderr, "SDL screenshot: %s\n", SDL_GetError());
    else fprintf(stderr, "SDL screenshot %s (%dx%d)\n", backend_shot_path, w, h);
    SDL_FreeSurface(surface);
    SDL_RenderSetLogicalSize(renderer, width, height);
    SDL_RenderSetIntegerScale(renderer, hostSettings.scaleMode == SCALE_INTEGER);
}

/* Synthetic events (--sdl-script) carry this device id, so --sdl-no-input still lets them through. */
enum { SCRIPT_DEVICE = 0xc2c2 };
static Uint32 next;
static int ticks, down, running = 1, inputs, ignored, injected, started;
static int shotArmed, shotAt; /* save the readback at tick shotAt, or at the next frame when shotAt is 0 */

void backend_shot_next(void) { shotArmed = 1, shotAt = 0; }

void backend_inject(int event, int x, int y) {
    SDL_Event e;
    SDL_zero(e);
    if (event >= 23 && event <= 25) {
        int wx, wy;
        /* The renderer's event watch maps window coordinates back to the logical canvas size on push. */
        SDL_RenderLogicalToWindow(renderer, (float)x + 0.5f, (float)y + 0.5f, &wx, &wy);
        if (event == 25) {
            e.type = SDL_MOUSEMOTION;
            e.motion.which = SCRIPT_DEVICE;
            e.motion.x = wx, e.motion.y = wy;
        } else {
            e.type = event == 23 ? SDL_MOUSEBUTTONDOWN : SDL_MOUSEBUTTONUP;
            e.button.which = SCRIPT_DEVICE;
            e.button.button = SDL_BUTTON_LEFT;
            e.button.state = event == 23 ? SDL_PRESSED : SDL_RELEASED;
            e.button.x = wx, e.button.y = wy;
        }
    } else if (event == 2 || event == 3 || event == -1) {
        /* Scripts name actions, not keys: send the action's first bound key. */
        e.type = event == 3 ? SDL_KEYUP : SDL_KEYDOWN;
        e.key.state = event == 3 ? SDL_RELEASED : SDL_PRESSED;
        e.key.keysym.sym = event == -1 ? bindings[BIND_BACK][0] : x <= -1 && x >= -5 ? bindings[-x - 1][0] : SDLK_UNKNOWN;
        e.key.windowID = SCRIPT_DEVICE; /* SDL2 key events have no device id */
    } else return;
    if (e.type == SDL_MOUSEMOTION) e.motion.windowID = SDL_GetWindowID(window);
    else if (e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_MOUSEBUTTONUP) e.button.windowID = SDL_GetWindowID(window);
    if (SDL_PushEvent(&e) == 1) injected++;
}

/* Upload and draw this tick's frame: a "present" mod's image when one produced it, else the game's. */
static void draw_frame(void) {
    static SDL_Texture *modTexture;
    static int modW, modH;
    const unsigned short *pixels;
    int w, h, linear, tw = 0, th = 0;
    SDL_GetRendererOutputSize(renderer, &tw, &th);
    if (port_present(&pixels, &w, &h, &linear, tw, th)) {
        if (!modTexture || w != modW || h != modH) {
            if (modTexture) SDL_DestroyTexture(modTexture);
            modTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB565, SDL_TEXTUREACCESS_STREAMING, w, h);
            modW = w, modH = h;
        }
        if (modTexture) {
            SDL_SetTextureScaleMode(modTexture, linear ? SDL_ScaleModeLinear : SDL_ScaleModeNearest);
            SDL_UpdateTexture(modTexture, NULL, pixels, w * 2);
            SDL_RenderClear(renderer);
            SDL_RenderCopy(renderer, modTexture, NULL, NULL);
            return;
        }
    }
    SDL_UpdateTexture(texture, NULL, port_framebuffer(), width * 2);
    SDL_RenderClear(renderer);
    SDL_RenderCopy(renderer, texture, NULL, NULL);
}

/* controller_support uses the first game controller, polled every loop. Its family (1 Xbox,
   2 PlayStation, 3 Nintendo, 0 unknown) comes from SDL's controller type, else from the device name. */
static unsigned pad_family(SDL_GameController *pad) {
    const char *name = SDL_GameControllerName(pad);
    switch (SDL_GameControllerGetType(pad)) {
    case SDL_CONTROLLER_TYPE_XBOX360: case SDL_CONTROLLER_TYPE_XBOXONE: return 1;
    case SDL_CONTROLLER_TYPE_PS3: case SDL_CONTROLLER_TYPE_PS4: case SDL_CONTROLLER_TYPE_PS5: return 2;
    case SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO: return 3;
    default: break;
    }
    if (name && (SDL_strcasestr(name, "playstation") || SDL_strcasestr(name, "dualshock") || SDL_strcasestr(name, "dualsense")))
        return 2;
    if (name && (SDL_strcasestr(name, "nintendo") || SDL_strcasestr(name, "switch"))) return 3;
    if (name && SDL_strcasestr(name, "xbox")) return 1;
    return 0;
}
static void pad_open(void) {
    int i;
    if (gamepad || !port_input_pad_enabled() || backend_no_input || !SDL_WasInit(SDL_INIT_GAMECONTROLLER)) return;
    for (i = 0; i < SDL_NumJoysticks() && !gamepad; i++)
        if (SDL_IsGameController(i)) gamepad = SDL_GameControllerOpen(i);
    if (gamepad) fprintf(stderr, "Controller connected: %s\n", SDL_GameControllerName(gamepad));
}
static void pad_poll(void) {
    static const SDL_GameControllerButton order[] = {
        SDL_CONTROLLER_BUTTON_A, SDL_CONTROLLER_BUTTON_B, SDL_CONTROLLER_BUTTON_X, SDL_CONTROLLER_BUTTON_Y,
        SDL_CONTROLLER_BUTTON_LEFTSHOULDER, SDL_CONTROLLER_BUTTON_RIGHTSHOULDER, SDL_CONTROLLER_BUTTON_INVALID,
        SDL_CONTROLLER_BUTTON_INVALID, SDL_CONTROLLER_BUTTON_LEFTSTICK, SDL_CONTROLLER_BUTTON_RIGHTSTICK,
        SDL_CONTROLLER_BUTTON_START, SDL_CONTROLLER_BUTTON_BACK};
    unsigned buttons = 0, dpad, i;
    if (!gamepad) return;
    SDL_GameControllerUpdate();
    for (i = 0; i < sizeof order / sizeof *order; i++)
        if (order[i] != SDL_CONTROLLER_BUTTON_INVALID && SDL_GameControllerGetButton(gamepad, order[i])) buttons |= 1u << i;
    dpad = (SDL_GameControllerGetButton(gamepad, SDL_CONTROLLER_BUTTON_DPAD_UP) ? 1u : 0) |
           (SDL_GameControllerGetButton(gamepad, SDL_CONTROLLER_BUTTON_DPAD_RIGHT) ? 2u : 0) |
           (SDL_GameControllerGetButton(gamepad, SDL_CONTROLLER_BUTTON_DPAD_DOWN) ? 4u : 0) |
           (SDL_GameControllerGetButton(gamepad, SDL_CONTROLLER_BUTTON_DPAD_LEFT) ? 8u : 0);
    port_input_pad_update(buttons, dpad, SDL_GameControllerGetAxis(gamepad, SDL_CONTROLLER_AXIS_LEFTX),
                          SDL_GameControllerGetAxis(gamepad, SDL_CONTROLLER_AXIS_LEFTY),
                          SDL_GameControllerGetAxis(gamepad, SDL_CONTROLLER_AXIS_TRIGGERLEFT),
                          SDL_GameControllerGetAxis(gamepad, SDL_CONTROLLER_AXIS_TRIGGERRIGHT), SDL_GetTicks(),
                          pad_family(gamepad));
}

int backend_run(int count) {
    int target = ticks + count;
    if (!started) next = SDL_GetTicks(), started = 1;
    while (running && ticks < target) {
        SDL_Event e;
        int delay;
        while (SDL_PollEvent(&e)) {
            int script = (e.type == SDL_MOUSEMOTION && e.motion.which == SCRIPT_DEVICE) ||
                         ((e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_MOUSEBUTTONUP) &&
                          e.button.which == SCRIPT_DEVICE) ||
                         ((e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) && e.key.windowID == SCRIPT_DEVICE);
            if (!script && (e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_MOUSEBUTTONUP || e.type == SDL_KEYDOWN ||
                            e.type == SDL_KEYUP)) {
                if (backend_no_input) { ignored++; continue; }
                inputs++;
            }
            if (!script && backend_no_input && e.type == SDL_MOUSEMOTION) continue;
#ifdef __ANDROID__
            if (!script && app_overlay_event(&e)) continue; /* the in-game menu (SYSTEM > Mods, title) */
#endif
            if (e.type == SDL_QUIT) running = 0;
            /* hot-plug, true touch (adaptive_controls; android-main.c marks fingers SDL_TOUCH_MOUSEID), and
               the pause/controls screens' pointer. */
            else if (e.type == SDL_CONTROLLERDEVICEADDED) pad_open();
            else if (e.type == SDL_CONTROLLERDEVICEREMOVED && gamepad &&
                     e.cdevice.which == SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(gamepad)))
                SDL_GameControllerClose(gamepad), gamepad = NULL, port_input_pad_reset(), pad_open();
            else if ((e.type == SDL_MOUSEBUTTONDOWN || e.type == SDL_MOUSEBUTTONUP) && e.button.button == SDL_BUTTON_LEFT &&
                     (e.type != SDL_MOUSEBUTTONDOWN || e.button.which != SDL_TOUCH_MOUSEID ||
                      (port_input_activity(C2R_INPUT_TOUCH), 1)) &&
                     port_input_pointer(e.type == SDL_MOUSEBUTTONDOWN ? 23 : 24, e.button.x, e.button.y))
                down = 0;
            else if (e.type == SDL_MOUSEMOTION && down && port_input_pointer(25, e.motion.x, e.motion.y)) {}
            /* `down` counts presses: on Android (port/android/jni/android-main.c) every finger is a left-button
               press, as the original sent ACTION_POINTER_DOWN/UP, and the first finger keeps moving (25) after a
               second one lifts. A desktop mouse only ever counts 0 or 1. */
            else if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT)
                down++, port_event(23, e.button.x, e.button.y);
            else if (e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT)
                down -= down > 0, port_event(24, e.button.x, e.button.y);
            else if (e.type == SDL_MOUSEMOTION && down) port_event(25, e.motion.x, e.motion.y);
            else if (e.type == SDL_KEYDOWN || e.type == SDL_KEYUP) {
                /* keyboard_shortcuts first (host keys, keyboard.cfg); its translation feeds the bindings. */
                char name[64];
                SDL_Keycode key;
                int code;
                if (port_input_key(SDL_GetKeyName(e.key.keysym.sym), e.type == SDL_KEYDOWN, e.key.repeat,
                                   (e.key.keysym.mod & KMOD_CTRL) != 0, name, sizeof name)) {
                    if (port_input_quit()) running = 0;
                    continue;
                }
                if (e.key.repeat || !name[0]) continue;
                key = strcmp(name, SDL_GetKeyName(e.key.keysym.sym)) ? SDL_GetKeyFromName(name) : e.key.keysym.sym;
                code = keypad(key);
                if (code) {
                    if (!port_input_game_key(e.type == SDL_KEYDOWN ? 2 : 3, code))
                        port_event(e.type == SDL_KEYDOWN ? 2 : 3, code, 0);
                } else if (e.type == SDL_KEYDOWN && action(key) == BIND_BACK) port_back();
            }
        }
#ifdef __ANDROID__
        if (app_overlay_active()) { /* the game is paused under the menu */
            draw_frame();
            app_overlay_draw(renderer);
            SDL_RenderPresent(renderer);
            SDL_Delay(16);
            next = SDL_GetTicks();
            continue;
        }
#endif
        pad_poll();
        if (SDL_TICKS_PASSED(SDL_GetTicks(), next)) {
            /* the period runs from the tick's START, as in the original (java.util.Timer.schedule(task,
               0, interval): fixed delay from each run's start, which also drew the frame) and in 0.1.32.
               Timing from the tick's end made every tick cost
               work + delay, so busy fights and a wide camera ran slower. A late tick starts at once; no catch-up. */
            Uint32 start = SDL_GetTicks();
            port_tick();
            ticks++;
            delay = port_timer_delay();
            next = start + (Uint32)(delay > 0 ? delay : 10);
            draw_frame();
            if (shotArmed && (!shotAt || ticks == shotAt)) save_shot(), shotArmed = 0;
            SDL_RenderPresent(renderer);
        } else SDL_Delay(1);
    }
    return running;
}

void backend_close(void) {
    fprintf(stderr, "SDL2 loop: %d ticks, %d button/key events used, %d ignored, %d injected\n", ticks, inputs,
            ignored, injected);
    if (audio) SDL_CloseAudioDevice(audio);
    if (gamepad) SDL_GameControllerClose(gamepad), gamepad = NULL;
    SDL_Quit();
}

void backend_loop(int maxTicks) {
    if (maxTicks) shotArmed = 1, shotAt = ticks + maxTicks;
    backend_run(maxTicks ? maxTicks : 0x7fffffff);
    backend_close();
}
#endif
