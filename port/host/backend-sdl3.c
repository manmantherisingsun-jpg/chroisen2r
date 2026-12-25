/* SDL3 backend, the same window, pacing, input and sound as backend-sdl.c (SDL2). Host code.
   The desktop build's first choice: linked whenever the target's SDL3 runtime exists (/usr/lib32/libSDL3.so* for
   the i386 build: `sudo pacman -S lib32-sdl3`). The launcher window and the web and iOS builds need it.

   Input: the left mouse button is the finger (events 23 press, 25 drag, 24 release, as Android touch);
   by default arrows / WASD are the keypad directions (-1 up, -2 down, -3 left, -4 right), Z / Enter / Space the
   attack key (-5), Escape / Backspace the Android back button (TouchBackBtnN); --bindings FILE rebinds them
   (host-settings.c). F11 or Alt+Enter toggles fullscreen. --window, --fullscreen, --scale-mode and
   --volume set the window, presentation and mixer. Key down is event 2, key up
   event 3 (KeyProc). Logical presentation maps window mouse coordinates back to the canvas.
   Sound: GamePlaySound("NNN", loop, _) plays res/raw/soundNNN.wav; loop 1 is the music channel.
   --sdl-shot FILE writes the renderer's last frame (read back from the window) as a BMP before exit. */
#include "backend.h"
#include "viewport.h"
#if C2R_HOST_SDL == 3
#include "apk.h"
#include "../mods/input-host.h"
int port_draw_camera_wheel(float notches); /* port/mods/draw-camera.c */
#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { VOICES = 8 };
typedef struct { Uint8 *data; Uint32 size; char name[16]; } Clip;
typedef struct { const Clip *clip; Uint32 at; int loop; } Voice;

static SDL_Window *window;
static SDL_Renderer *renderer;
static SDL_Texture *texture;
static SDL_AudioStream *audio;
static const SDL_AudioSpec spec = {SDL_AUDIO_S16, 1, 22050};
static Clip clips[256];
static int nclips;
static Voice voices[VOICES + 1]; /* voices[0] is music */
static int width, height;
static SDL_Keycode bindings[BIND_ACTIONS][BIND_KEYS]; /* from hostSettings (--bindings) */
static SDL_Gamepad *gamepad; /* controller_support, opened only while the mod is on */

static const Clip *clip(const char *name) {
    char path[64];
    long size;
    unsigned char *bytes;
    SDL_AudioSpec in;
    Uint8 *pcm, *converted;
    Uint32 length;
    int convertedLength, i;
    for (i = 0; i < nclips; i++) if (!strcmp(clips[i].name, name)) return clips[i].data ? &clips[i] : NULL;
    if (nclips == 256) return NULL;
    snprintf(clips[nclips].name, sizeof clips[nclips].name, "%s", name);
    snprintf(path, sizeof path, "res/raw/sound%s.wav", name);
    if (!(bytes = apk_read(path, &size))) return nclips++, NULL;
    if (!SDL_LoadWAV_IO(SDL_IOFromConstMem(bytes, (size_t)size), true, &in, &pcm, &length)) {
        free(bytes);
        return nclips++, NULL;
    }
    free(bytes);
    if (!SDL_ConvertAudioSamples(&in, pcm, (int)length, &spec, &converted, &convertedLength)) {
        SDL_free(pcm);
        return nclips++, NULL;
    }
    SDL_free(pcm);
    clips[nclips].data = converted;
    clips[nclips].size = (Uint32)convertedLength;
    return &clips[nclips++];
}

/* Stream callback: mix `additional` more bytes of mono S16 into the device stream. */
static void mix(void *unused, SDL_AudioStream *stream, int additional, int total) {
    Sint16 buffer[1024];
    (void)unused;
    (void)total;
    while (additional > 0) {
        int n = additional < (int)sizeof buffer ? additional : (int)sizeof buffer;
        int i, v, samples = n / 2;
        memset(buffer, 0, sizeof buffer);
        for (v = 0; v <= VOICES; v++) {
            Voice *voice = &voices[v];
            for (i = 0; voice->clip && i < samples; i++) {
                int s;
                if (voice->at + 2 > voice->clip->size) {
                    if (!voice->loop) { voice->clip = NULL; break; }
                    voice->at = 0;
                }
                s = buffer[i] + *(const Sint16 *)(voice->clip->data + voice->at) * (v ? hostSettings.effects : hostSettings.music) /
                                     (v ? 200 : 300);
                buffer[i] = (Sint16)(s > 32767 ? 32767 : s < -32768 ? -32768 : s);
                voice->at += 2;
            }
        }
        SDL_PutAudioStreamData(stream, buffer, samples * 2);
        additional -= samples * 2;
        if (samples == 0) break;
    }
}

void backend_sound(const char *name, int loop, int unused) {
    const Clip *c;
    int v;
    (void)unused;
    if (!audio) return;
    SDL_LockAudioStream(audio);
    if (!name) voices[0].clip = NULL;
    else if ((c = clip(name)) != NULL) {
        if (loop == 1) voices[0].clip = c, voices[0].at = 0, voices[0].loop = 1;
        else {
            for (v = 1; v < VOICES && voices[v].clip; v++) {}
            voices[v].clip = c, voices[v].at = 0, voices[v].loop = 0;
        }
    }
    SDL_UnlockAudioStream(audio);
}

int backend_open(int w, int h, const char *apk) {
    (void)apk;
    width = w;
    height = h;
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS |
                  (port_input_pad_enabled() ? SDL_INIT_GAMEPAD : 0))) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 0;
    }
    if (backend_no_input) SDL_SetHint(SDL_HINT_WINDOW_ACTIVATE_WHEN_SHOWN, "0");
    {
        char names[BIND_ACTIONS][BIND_KEYS][32];
        int a, k;
        if (!host_bindings(hostSettings.bindings, names)) return 0;
        for (a = 0; a < BIND_ACTIONS; a++)
            for (k = 0; k < BIND_KEYS; k++)
                if (names[a][k][0] && (bindings[a][k] = SDL_GetKeyFromName(names[a][k])) == SDLK_UNKNOWN)
                    fprintf(stderr, "--bindings: unknown SDL key name \"%s\" (ignored)\n", names[a][k]);
    }
#define C2R_TITLE_KEYS "   \xe2\x80\x94   F1 Controls  \xc2\xb7  F4 Saves  \xc2\xb7  F10 Mods  \xc2\xb7  F11 Fullscreen"
#ifdef C2R_RELEASE_VERSION
    /* the special keys in the title bar, so players find them without a manual */
    window = SDL_CreateWindow("Chroisen2R " C2R_RELEASE_VERSION C2R_TITLE_KEYS, hostSettings.windowW, hostSettings.windowH,
                              SDL_WINDOW_RESIZABLE | (hostSettings.fullscreen ? SDL_WINDOW_FULLSCREEN : 0) |
                                  (backend_no_input ? SDL_WINDOW_NOT_FOCUSABLE : 0));
#else
    window = SDL_CreateWindow("Chroisen2R" C2R_TITLE_KEYS, hostSettings.windowW, hostSettings.windowH,
                              SDL_WINDOW_RESIZABLE | (hostSettings.fullscreen ? SDL_WINDOW_FULLSCREEN : 0) |
                                  (backend_no_input ? SDL_WINDOW_NOT_FOCUSABLE : 0));
#endif
    renderer = window ? SDL_CreateRenderer(window, NULL) : NULL;
    if (renderer && !w) {
        /* Later resizes letterbox this canvas. */
        int ww = 0, wh = 0;
        const SDL_DisplayMode *mode = hostSettings.fullscreen ? SDL_GetDesktopDisplayMode(SDL_GetDisplayForWindow(window)) : NULL;
        if (mode) ww = mode->w, wh = mode->h;
        else SDL_GetWindowSize(window, &ww, &wh);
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
    /* Unattended runs (--sdl-no-input) present without vsync: pacing is wall-clock anyway, and a vsynced present
       can block while the window is hidden (seen under Xwayland with a tiling WM). */
    SDL_SetRenderVSync(renderer, backend_no_input ? 0 : 1);
    SDL_SetTextureScaleMode(texture, hostSettings.linear ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST);
    SDL_SetRenderLogicalPresentation(renderer, w, h,
                                     hostSettings.scaleMode == SCALE_INTEGER   ? SDL_LOGICAL_PRESENTATION_INTEGER_SCALE
                                     : hostSettings.scaleMode == SCALE_STRETCH ? SDL_LOGICAL_PRESENTATION_STRETCH
                                                                               : SDL_LOGICAL_PRESENTATION_LETTERBOX);
    audio = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, mix, NULL);
    if (audio) SDL_ResumeAudioStreamDevice(audio);
    fprintf(stderr, "SDL3 %s video, %s renderer, audio %s\n", SDL_GetCurrentVideoDriver(),
            SDL_GetRendererName(renderer), audio ? "on" : "off");
    port_input_backend(1);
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

/* Read the frame back from the renderer (what the window shows) and save it as BMP. */
static void save_shot(void) {
    SDL_Surface *surface;
    if (!backend_shot_path) return;
    surface = SDL_RenderReadPixels(renderer, NULL);
    if (!surface || !SDL_SaveBMP(surface, backend_shot_path))
        fprintf(stderr, "SDL screenshot: %s\n", SDL_GetError());
    else fprintf(stderr, "SDL screenshot %s (%dx%d)\n", backend_shot_path, surface->w, surface->h);
    SDL_DestroySurface(surface);
}

/* the script's virtual gamepad (inject event 6: SDL_GamepadButton x, down y). */
static SDL_Joystick *virtualPad;
static void virtual_pad(int button, int down) {
    if (!virtualPad) {
        SDL_VirtualJoystickDesc desc;
        SDL_JoystickID id;
        if (!SDL_WasInit(SDL_INIT_GAMEPAD)) return;
        SDL_INIT_INTERFACE(&desc);
        desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
        desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
        desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
        desc.name = "Chroisen2R script pad";
        if (!(id = SDL_AttachVirtualJoystick(&desc)) || !(virtualPad = SDL_OpenJoystick(id))) {
            fprintf(stderr, "virtual pad: %s\n", SDL_GetError());
            return;
        }
    }
    SDL_SetJoystickVirtualButton(virtualPad, button, down != 0);
}

/* Synthetic events (--sdl-script) carry this device id, so --sdl-no-input still lets them through. */
enum { SCRIPT_DEVICE = 0xc2c2 };
static Uint64 next;
static int ticks, down, running = 1, inputs, ignored, injected;
static int shotArmed, shotAt; /* save the readback at tick shotAt, or at the next frame when shotAt is 0 */

void backend_shot_next(void) { shotArmed = 1, shotAt = 0; }

void backend_inject(int event, int x, int y) {
    SDL_Event e;
    SDL_zero(e);
    if (event >= 23 && event <= 25) {
        float wx, wy;
        /* Aim at the pixel centre so the way back (ConvertEventToRenderCoordinates) lands on (x, y). */
        SDL_RenderCoordinatesToWindow(renderer, (float)x + 0.5f, (float)y + 0.5f, &wx, &wy);
        if (event == 25) {
            e.type = SDL_EVENT_MOUSE_MOTION;
            e.motion.which = SCRIPT_DEVICE;
            e.motion.x = wx, e.motion.y = wy;
        } else {
            e.type = event == 23 ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
            e.button.which = SCRIPT_DEVICE;
            e.button.button = SDL_BUTTON_LEFT;
            e.button.down = event == 23;
            e.button.x = wx, e.button.y = wy;
        }
    } else if (event == 2 || event == 3 || event == -1) {
        /* Scripts name actions, not keys: send the action's first bound key. */
        e.type = event == 3 ? SDL_EVENT_KEY_UP : SDL_EVENT_KEY_DOWN;
        e.key.which = SCRIPT_DEVICE;
        e.key.key = event == -1 ? bindings[BIND_BACK][0] : x <= -1 && x >= -5 ? bindings[-x - 1][0] : SDLK_UNKNOWN;
        e.key.down = e.type == SDL_EVENT_KEY_DOWN;
    } else if (event == 4 || event == 5) {
        /* a key by SDL keycode (x), Ctrl held when y is 1 (input host scripts: sdlkey). */
        e.type = event == 4 ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
        e.key.which = SCRIPT_DEVICE;
        e.key.key = (SDL_Keycode)x;
        e.key.mod = y ? SDL_KMOD_LCTRL : 0;
        e.key.down = event == 4;
    } else if (event == 6) {
        virtual_pad(x, y);
        return;
    } else return;
    /* ConvertEventToRenderCoordinates only maps events addressed to the renderer's window. */
    if (e.type == SDL_EVENT_MOUSE_MOTION) e.motion.windowID = SDL_GetWindowID(window);
    else if (e.type == SDL_EVENT_KEY_DOWN || e.type == SDL_EVENT_KEY_UP) e.key.windowID = SDL_GetWindowID(window);
    else e.button.windowID = SDL_GetWindowID(window);
    e.common.timestamp = SDL_GetTicksNS();
    if (SDL_PushEvent(&e)) injected++;
}

#ifdef C2R_APP_SHELL
#include "app-overlay.h"
#endif

/* Upload and draw this tick's frame: a "present" mod's image when one produced it, else the game's. */
static void draw_frame(void) {
    static SDL_Texture *modTexture;
    static int modW, modH;
    const unsigned short *pixels;
    int w, h, linear, tw = 0, th = 0;
    SDL_GetWindowSizeInPixels(window, &tw, &th);
    if (port_present(&pixels, &w, &h, &linear, tw, th)) {
        if (!modTexture || w != modW || h != modH) {
            if (modTexture) SDL_DestroyTexture(modTexture);
            modTexture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB565, SDL_TEXTUREACCESS_STREAMING, w, h);
            modW = w, modH = h;
        }
        if (modTexture) {
            SDL_SetTextureScaleMode(modTexture, linear ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST);
            SDL_UpdateTexture(modTexture, NULL, pixels, w * 2);
            SDL_RenderClear(renderer);
            SDL_RenderTexture(renderer, modTexture, NULL, NULL);
            return;
        }
    }
    SDL_UpdateTexture(texture, NULL, port_framebuffer(), width * 2);
    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, texture, NULL, NULL);
}

/* controller_support uses the first gamepad, polled every loop. Its family (1 Xbox, 2 PlayStation,
   3 Nintendo, 0 unknown) comes from SDL's gamepad type. */
static unsigned pad_family(SDL_Gamepad *pad) {
    switch (SDL_GetGamepadType(pad)) {
    case SDL_GAMEPAD_TYPE_XBOX360: case SDL_GAMEPAD_TYPE_XBOXONE: return 1;
    case SDL_GAMEPAD_TYPE_PS3: case SDL_GAMEPAD_TYPE_PS4: case SDL_GAMEPAD_TYPE_PS5: return 2;
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO: case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT: case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR: return 3;
    default: return 0;
    }
}
static void pad_open(void) {
    SDL_JoystickID *ids;
    int i, n = 0;
    if (gamepad || !port_input_pad_enabled() || !SDL_WasInit(SDL_INIT_GAMEPAD)) return;
    if (!(ids = SDL_GetGamepads(&n))) return;
    /* Unattended runs (--sdl-no-input) take only the script's virtual pad, never a real one. */
    for (i = 0; i < n && !gamepad; i++)
        if (!backend_no_input || SDL_IsJoystickVirtual(ids[i])) gamepad = SDL_OpenGamepad(ids[i]);
    SDL_free(ids);
    if (gamepad) fprintf(stderr, "Controller connected: %s (standard layout unless controller.cfg says otherwise)\n",
                         SDL_GetGamepadName(gamepad));
}
static void pad_poll(void) {
    static const SDL_GamepadButton order[] = {SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_WEST,
                                              SDL_GAMEPAD_BUTTON_NORTH, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,
                                              SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, SDL_GAMEPAD_BUTTON_INVALID,
                                              SDL_GAMEPAD_BUTTON_INVALID, SDL_GAMEPAD_BUTTON_LEFT_STICK,
                                              SDL_GAMEPAD_BUTTON_RIGHT_STICK, SDL_GAMEPAD_BUTTON_START, SDL_GAMEPAD_BUTTON_BACK};
    unsigned buttons = 0, dpad = 0, i;
    if (!gamepad) return;
    for (i = 0; i < sizeof order / sizeof *order; i++)
        if (order[i] != SDL_GAMEPAD_BUTTON_INVALID && SDL_GetGamepadButton(gamepad, order[i])) buttons |= 1u << i;
    dpad = (SDL_GetGamepadButton(gamepad, SDL_GAMEPAD_BUTTON_DPAD_UP) ? 1u : 0) |
           (SDL_GetGamepadButton(gamepad, SDL_GAMEPAD_BUTTON_DPAD_RIGHT) ? 2u : 0) |
           (SDL_GetGamepadButton(gamepad, SDL_GAMEPAD_BUTTON_DPAD_DOWN) ? 4u : 0) |
           (SDL_GetGamepadButton(gamepad, SDL_GAMEPAD_BUTTON_DPAD_LEFT) ? 8u : 0);
    port_input_pad_update(buttons, dpad, SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFTX),
                          SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFTY),
                          SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER),
                          SDL_GetGamepadAxis(gamepad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER), SDL_GetTicks(), pad_family(gamepad));
}

int backend_run(int count) {
    int target = ticks + count;
    if (!next) next = SDL_GetTicks();
    while (running && ticks < target) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            int script = (e.type == SDL_EVENT_MOUSE_MOTION && e.motion.which == SCRIPT_DEVICE) ||
                         ((e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP) &&
                          e.button.which == SCRIPT_DEVICE) ||
                         ((e.type == SDL_EVENT_KEY_DOWN || e.type == SDL_EVENT_KEY_UP) && e.key.which == SCRIPT_DEVICE);
            SDL_ConvertEventToRenderCoordinates(renderer, &e);
            if (!script && (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP ||
                            e.type == SDL_EVENT_KEY_DOWN || e.type == SDL_EVENT_KEY_UP)) {
                if (backend_no_input) { ignored++; continue; }
                inputs++;
            }
            if (!script && backend_no_input && e.type == SDL_EVENT_MOUSE_MOTION) continue;
#ifdef C2R_APP_SHELL
            if (!script && app_overlay_event(&e)) continue; /* the in-game menu (SYSTEM > Mods, F4) */
#endif
            if (e.type == SDL_EVENT_QUIT) running = 0;
            /* hot-plug, true touch (adaptive_controls), and the pause/controls screens' pointer. */
            else if (e.type == SDL_EVENT_GAMEPAD_ADDED) pad_open();
            else if (e.type == SDL_EVENT_GAMEPAD_REMOVED && gamepad && e.gdevice.which == SDL_GetGamepadID(gamepad))
                SDL_CloseGamepad(gamepad), gamepad = NULL, port_input_pad_reset(), pad_open();
            else if (e.type == SDL_EVENT_FINGER_DOWN && e.tfinger.touchID != SDL_MOUSE_TOUCHID)
                port_input_activity(C2R_INPUT_TOUCH);
            else if ((e.type == SDL_EVENT_MOUSE_BUTTON_DOWN || e.type == SDL_EVENT_MOUSE_BUTTON_UP) &&
                     e.button.button == SDL_BUTTON_LEFT &&
                     port_input_pointer(e.type == SDL_EVENT_MOUSE_BUTTON_DOWN ? 23 : 24, (int)e.button.x, (int)e.button.y))
                down = 0;
            else if (e.type == SDL_EVENT_MOUSE_MOTION && down && port_input_pointer(25, (int)e.motion.x, (int)e.motion.y)) {}
            else if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT)
                down++, port_event(23, (int)e.button.x, (int)e.button.y);
            else if (e.type == SDL_EVENT_MOUSE_BUTTON_UP && e.button.button == SDL_BUTTON_LEFT)
                down -= down > 0, port_event(24, (int)e.button.x, (int)e.button.y);
            else if (e.type == SDL_EVENT_MOUSE_MOTION && down) port_event(25, (int)e.motion.x, (int)e.motion.y);
            else if (e.type == SDL_EVENT_MOUSE_WHEEL && e.wheel.y != 0) /* camera_zoom wheel */
                port_draw_camera_wheel(e.wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -e.wheel.y : e.wheel.y);
            else if (e.type == SDL_EVENT_KEY_DOWN && !e.key.repeat &&
                     (e.key.key == SDLK_F11 || (e.key.key == SDLK_RETURN && (e.key.mod & SDL_KMOD_ALT))))
                SDL_SetWindowFullscreen(window, !(SDL_GetWindowFlags(window) & SDL_WINDOW_FULLSCREEN));
            else if (e.type == SDL_EVENT_KEY_DOWN || e.type == SDL_EVENT_KEY_UP) {
                /* keyboard_shortcuts first (host keys, keyboard.cfg); its translation feeds the bindings. */
                char name[64];
                SDL_Keycode key;
                int code;
                if (port_input_key(SDL_GetKeyName(e.key.key), e.type == SDL_EVENT_KEY_DOWN, e.key.repeat,
                                   (e.key.mod & SDL_KMOD_CTRL) != 0, name, sizeof name)) {
                    if (port_input_quit()) running = 0;
                    continue;
                }
                if (e.key.repeat || !name[0]) continue;
                key = strcmp(name, SDL_GetKeyName(e.key.key)) ? SDL_GetKeyFromName(name) : e.key.key;
                code = keypad(key);
                if (code) {
                    if (!port_input_game_key(e.type == SDL_EVENT_KEY_DOWN ? 2 : 3, code))
                        port_event(e.type == SDL_EVENT_KEY_DOWN ? 2 : 3, code, 0);
                } else if (e.type == SDL_EVENT_KEY_DOWN && action(key) == BIND_BACK) port_back();
            }
        }
#ifdef C2R_APP_SHELL
        if (app_overlay_active()) { /* the game is paused under the menu */
            draw_frame();
            app_overlay_draw(renderer);
            SDL_RenderPresent(renderer);
            SDL_Delay(16);
            next = SDL_GetTicks();
            continue;
        }
#endif
        pad_poll(); /* No controller actions while the game is paused, including the ZIP picker. */
        if (SDL_GetTicks() >= next) {
            /* period from the tick's start, as the original and 0.1.32 (see backend-sdl.c). */
            Uint64 start = SDL_GetTicks();
            int delay;
            port_tick();
            ticks++;
            delay = port_timer_delay();
            next = start + (Uint64)(delay > 0 ? delay : 10);
            draw_frame();
            if (shotArmed && (!shotAt || ticks == shotAt)) save_shot(), shotArmed = 0;
            SDL_RenderPresent(renderer);
        } else SDL_Delay(1);
    }
    return running;
}

void backend_close(void) {
    fprintf(stderr, "SDL3 loop: %d ticks, %d button/key events used, %d ignored, %d injected\n", ticks, inputs,
            ignored, injected);
    if (audio) SDL_DestroyAudioStream(audio);
    if (gamepad) SDL_CloseGamepad(gamepad), gamepad = NULL;
    if (virtualPad) SDL_CloseJoystick(virtualPad), virtualPad = NULL;
    SDL_Quit();
}

void backend_loop(int maxTicks) {
    if (maxTicks) shotArmed = 1, shotAt = ticks + maxTicks;
    backend_run(maxTicks ? maxTicks : 0x7fffffff);
    backend_close();
}
#endif
