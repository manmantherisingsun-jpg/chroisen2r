/* the in-game menu (app-overlay.c, app-native.c, app-saves.c) on both SDL hosts. Desktop builds use SDL3;
   Android uses the SDL2 backend (port/host/backend-sdl.c), so the few SDL3 names the menu reads map to SDL2 here.
   APP_KEY / APP_KMOD read a key event's keycode and modifiers on either version. */
#ifndef C2R_APP_SDL_H
#define C2R_APP_SDL_H
#if C2R_HOST_SDL == 3
#include <SDL3/SDL.h>
#define APP_KEY(e) ((e)->key.key)
#define APP_KMOD(e) ((e)->key.mod)
#define APP_GAMEPAD_FIRST SDL_EVENT_GAMEPAD_AXIS_MOTION
#define APP_GAMEPAD_LAST SDL_EVENT_GAMEPAD_STEAM_HANDLE_UPDATED
#else
#include <SDL2/SDL.h>
#define APP_KEY(e) ((e)->key.keysym.sym)
#define APP_KMOD(e) ((e)->key.keysym.mod)
#define APP_GAMEPAD_FIRST SDL_CONTROLLERAXISMOTION
#define APP_GAMEPAD_LAST SDL_CONTROLLERSENSORUPDATE
#define SDL_EVENT_KEY_DOWN SDL_KEYDOWN
#define SDL_EVENT_KEY_UP SDL_KEYUP
#define SDL_EVENT_TEXT_INPUT SDL_TEXTINPUT
#define SDL_EVENT_MOUSE_BUTTON_DOWN SDL_MOUSEBUTTONDOWN
#define SDL_EVENT_MOUSE_BUTTON_UP SDL_MOUSEBUTTONUP
#define SDL_EVENT_MOUSE_MOTION SDL_MOUSEMOTION
#define SDL_EVENT_MOUSE_WHEEL SDL_MOUSEWHEEL
#define SDL_EVENT_FINGER_DOWN SDL_FINGERDOWN
#define SDL_EVENT_FINGER_UP SDL_FINGERUP
#define SDL_EVENT_FINGER_MOTION SDL_FINGERMOTION
#define SDL_KMOD_ALT KMOD_ALT
#define SDLK_A SDLK_a
#define SDLK_D SDLK_d
#define SDLK_N SDLK_n
#define SDLK_S SDLK_s
#define SDLK_W SDLK_w
#define SDLK_Y SDLK_y
#define SDLK_Z SDLK_z
#define SDL_GetRenderWindow SDL_RenderGetWindow
#define SDL_RenderTexture SDL_RenderCopy
#define SDL_SCALEMODE_NEAREST SDL_ScaleModeNearest
#define SDL_SCALEMODE_LINEAR SDL_ScaleModeLinear
#endif
#endif
