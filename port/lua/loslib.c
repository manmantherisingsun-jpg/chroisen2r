/* Compiles official Lua loslib.c. */
#if !defined(__EMSCRIPTEN__) && (defined(__linux__) || defined(__ANDROID__))
#define LUA_USE_POSIX
#endif
#ifdef CHROISEN_IOS
/* The iOS SDK marks system() unavailable; Lua's own switch makes os.execute report failure. */
#define LUA_USE_IOS
#endif
#include "../../third_party/lua/src/loslib.c"
