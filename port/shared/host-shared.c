/* host pieces the web and iOS builds share (host code, no matched source). Both compile port/host,
   port/app and port/mods unchanged and leave out the desktop's launcher window, its process restart and the
   Linux-only test API; this file supplies the few symbols the rest needs from those. */
#include "app.h"
#include "launcher.h"
#include "testapi.h"
#include "viewport.h"
#include <stdio.h>
#include <string.h>
#if C2R_HOST_SDL == 3
#include <SDL3/SDL.h>
#endif

/* ---- symbols an ELF link provides ---------------------------------------------------------------------- */
/* main.c prints call sites relative to the program's start (-v). */
char __executable_start[1];
/* decomp/module-29/mc-grp-get-screen-frame-buffer.c names module 00's private Java reference through the start of .bss; the fake JNIEnv in
   port/host/main.c ignores the reference it is given (tools/src/port-units.ts UNIT_ARGS). */
void *javaObject = (void *)1;

/* The zeroed Entity in front of gEntity that retail had (port/host/layout.c explains why the game reads it).
   layout.c makes the pair with an ELF symbol alias. Here both are objects of one named section, which clang emits
   in source order; host_shared_layout checks it at start. */
enum { ENTITY_GUARD = 0x1120, ENTITY_BANK = 0x1a964 };
#ifdef __APPLE__
#define ENTITY_SECTION __attribute__((used, aligned(32), section("__DATA,c2r_entity")))
#else
#define ENTITY_SECTION __attribute__((used, aligned(32), section("c2r_entity")))
#endif
ENTITY_SECTION unsigned char C2R_gEntityGuard[ENTITY_GUARD] = {0};
ENTITY_SECTION unsigned char gEntity[ENTITY_BANK] = {0};

int host_shared_layout(void) {
    volatile const unsigned char *guard = C2R_gEntityGuard, *entities = gEntity;
    if (entities - guard == ENTITY_GUARD) return 1;
    fprintf(stderr, "port: the entity guard is not in front of gEntity; refusing to start\n");
    return 0;
}

/* ---- the launcher window and the desktop restart ------------------------------------------------------- */
#if C2R_HOST_SDL == 3
int launcher_ui(const char *self, const char *dataDir, const char *script, const char *shots) {
    fprintf(stderr, "this build has no launcher window\n");
    return 2;
}
#endif

static int restart;
int app_prepare_game(int *argc, char ***argv) { return host_shared_layout(); }
int app_restart_requested(void) { return restart; }
int app_restart_game(void) { return 0; } /* the web page or the iOS app starts the game again */
void app_request_restart(void) {
    restart = 1;
#if C2R_HOST_SDL == 3
    SDL_Event quit;
    SDL_zero(quit);
    quit.type = SDL_EVENT_QUIT;
    SDL_PushEvent(&quit);
#endif
}

/* ---- test API (port/host/testapi.c needs fork and prctl) ------------------------------------------------ */
int testapi_enabled, testapi_speed = 1;
int testapi_arg(int argc, char **argv, int *i) {
    if (strncmp(argv[*i], "--testapi", 9)) return 0;
    fprintf(stderr, "%s: the test API is only built into the Linux port\n", argv[*i]);
    return -1;
}
void testapi_start(int pipe) {}
int testapi_getline(int fd, char *line, int size) { return 0; }
int testapi_command(const char *line, int *code) { return 0; }
void testapi_ack(const char *word) {}
void testapi_tick_begin(void) {}
void testapi_tick_end(void) {}
void testapi_crash(int sig) {}
int testapi_finish(int code) { return code; }
