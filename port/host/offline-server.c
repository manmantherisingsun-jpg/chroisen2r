/* Offline stand-in for the retired dungeon and account server. Always on, as in 0.1.32: it replaces a dead
   server, it is not a gameplay mod, so it also runs with --no-mods.
   Nothing here decides gameplay: the original client code (KeyPopup 0x27b08, NetForword 0x6b268) still checks the
   unlock flags, the rebirth rule and the gold, charges the fee, saves, builds the maze, and draws the ranking.

   - NetOK is a link-time wrap (tools/src/port-build.ts DEFINITION_WRAPS). For the dungeon gate's kinds 6
     (Treasure) and 7 (Legend) the offline account counts as created, as it did in 0.1.32. Otherwise KeyPopup 69/70
     open popup 97 ("There is no network connect information ...") and wait for a server that no longer exists.
   - port_offline_reply answers the requests that port/host/main.c's server_send does not:
       14 dungeon entry  -> result 1, encoded time 719999 (elapsed 0);
       15 dungeon result -> result 1, a one-row local ranking ("Local", rank 1, the player's own time);
        4 account/balance outside the Chro shop (popup 97; 96 is refused by NetOK below) -> result 1 and the slot's
                            offline Chro wallet (port/mods/game-chro.c); from the main menu result 0 (an immediate
                            error popup instead of the network menu).
   Reply layout (NetForword): 8-byte header copied from the request, result word at 8, then the kind's words; sizes
   are NetHeaderCheck's (0x6c9cc) fixed limits for each kind (4: 1,016 B, 14: 176 B, 15: 184 B). */
#include <string.h>
#define C2R_PORT 1
#include "../../decomp/include/port-integer.h"
#include "../../decomp/include/options.h"

#define WEAK __attribute__((weak))
#define RANK_TIME_BASE 719999 /* NetForword: times travel as 719999 - seconds */

extern WEAK int C2R_orig_NetOK(int kind);
extern WEAK int port_game_chro_balance(void); /* port/mods/game-chro.c */
extern int GetMenuStateVal(int index);

WEAK int NetOK(int kind) {
    int result;
    /* Kind 4 guards the Chro shop and the online services. Only the shop works offline (port/mods/game-chro.c); the
       SYSTEM tab's Network button (KeyMainMenuSubmenu selection 2 -> popup 96) and the NPC network service (KeyNpcMenu
       service 8 -> the post/auction menu) would wait on the dead server, so they refuse as 0.1.32 did. */
    if (kind == 4 && GetMenuStateVal(0) != 2 && !(GetMenuStateVal(0) == 9 && GetMenuStateVal(2) == 1)) return 0;
    result = C2R_orig_NetOK(kind);
    if (result && (kind == 6 || kind == 7)) MyOption.record.userInfoCreated = 1;
    return result;
}

static void put(unsigned char *p, int value) {
    p[0] = (unsigned char)value;
    p[1] = (unsigned char)(value >> 8);
    p[2] = (unsigned char)(value >> 16);
    p[3] = (unsigned char)(value >> 24);
}
static int get(const unsigned char *p) {
    return (int)(p[0] | (unsigned)p[1] << 8 | (unsigned)p[2] << 16 | (unsigned)p[3] << 24);
}

/* Fills reply (capacity bytes) for request kinds 4, 14 and 15; returns the reply size, or 0 when the request is
   not one of them (the caller keeps its own table and logging). */
int port_offline_reply(const unsigned char *request, int size, unsigned char *reply, int capacity) {
    int kind = size > 6 ? request[6] : -1, length;
    switch (kind) {
    case 4:
        length = 1016; /* NetHeaderCheck: kind 4 replies are exactly 1,016 B (balance + notice text) */
        break;
    case 14:
        length = 176; /* NetHeaderCheck limits: 176 B */
        break;
    case 15:
        if (size < 28) return 0;
        length = 24 + 10 * 16; /* 184 B */
        break;
    default:
        return 0;
    }
    if (size < 8 || length > capacity) return 0;
    memset(reply, 0, (size_t)length);
    memcpy(reply, request, 8);
    reply[2] = (unsigned char)length;
    reply[3] = (unsigned char)(length >> 8);
    reply[7] = 0;
    /* Main menu (state 9): the reply would open the online notice/network menu, so refuse at once (popup 52)
       instead of leaving "Connecting to the network..." up until NetProc's 60 s timeout. */
    put(reply + 8, kind == 4 && GetMenuStateVal(0) == 9 ? 0 : 1);
    if (kind == 4) {
        put(reply + 12, port_game_chro_balance ? port_game_chro_balance() : 0);
    } else if (kind == 14) {
        put(reply + 20, RANK_TIME_BASE);
    } else {
        int time = get(request + 24); /* MakePacket 15: 719999 - the run's seconds */
        put(reply + 16, 1);
        put(reply + 20, time);
        memcpy(reply + 24, "Local", 5);
        put(reply + 36, time);
    }
    return length;
}
