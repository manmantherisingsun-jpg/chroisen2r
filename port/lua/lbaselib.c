/* Compiles official Lua lbaselib.c. */
#if !defined(__EMSCRIPTEN__) && (defined(__linux__) || defined(__ANDROID__))
#define LUA_USE_POSIX
#endif
#include "../../third_party/lua/src/lbaselib.c"
