/* chro_purchase_limits is the one Lua built-in that keeps data: integer counts keyed by "tab:row", stored
   per slot as a Lua table literal (the file 0.1.x wrote). It is parsed here, never run as a script. */
#include "game-files.h"
#include "../../decomp/include/menu-state.h"
#include <lua.h>
#include <lauxlib.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

static lua_State *limits;
static int owner;
void port_limits_bind(lua_State *L) {
    limits = L;
    lua_pushvalue(L,-1);
    owner = luaL_ref(L,LUA_REGISTRYINDEX);
}

static int read_counts(lua_State *L, const char *path) {
    FILE *file = fopen(path,"rb");
    if (!file) return errno == ENOENT;
    char text[4096];
    size_t n = fread(text,1,sizeof text,file);
    int ok = !ferror(file) && n < sizeof text && !memchr(text,0,n);
    fclose(file);
    if (!ok || n < 9 || memcmp(text,"return {",8)) return 0;
    text[n] = 0;
    const char *p = text+8;
    while (*p != '}') {
        char key[16];
        int value, used = 0;
        if (sscanf(p,"[\"%15[0-9:]\"]=%9d%n",key,&value,&used) != 2 || !used || value < 0) return 0;
        lua_pushinteger(L,value);
        lua_setfield(L,-2,key);
        p += used;
        if (*p == ',') ++p;
        else if (*p != '}') return 0;
    }
    return !p[1] || !strcmp(p+1,"\n") || !strcmp(p+1,"\r\n");
}

int port_limits_load(void) {
    char path[GAME_PATH];
    if (!port_game_enabled("chro_purchase_limits")) return 1;
    if (!limits || !game_mod_directory("chro_purchase_limits") ||
        !game_file_path(path,"%s/moddata/chro_purchase_limits/slot%u.lua",SelectedSaveSlot)) return 0;
    lua_rawgeti(limits,LUA_REGISTRYINDEX,owner);
    lua_newtable(limits);
    int ok = read_counts(limits,path);
    lua_setfield(limits,-2,"data");
    lua_pop(limits,1);
    return ok;
}
int port_limits_save(void) {
    char path[GAME_PATH], text[4096] = "return {";
    if (!port_game_enabled("chro_purchase_limits")) return 1;
    if (!limits || !game_file_path(path,"%s/moddata/chro_purchase_limits/slot%u.lua",SelectedSaveSlot)) return 0;
    int top = lua_gettop(limits);
    lua_rawgeti(limits,LUA_REGISTRYINDEX,owner);
    lua_getfield(limits,-1,"data");
    size_t n = 8;
    lua_pushnil(limits);
    while (lua_next(limits,-2)) {
        const char *key = lua_type(limits,-2) == LUA_TSTRING ? lua_tostring(limits,-2) : NULL;
        if (!key || key[strspn(key,"0123456789:")] || !lua_isinteger(limits,-1)) goto invalid;
        int len = snprintf(text+n,sizeof text-n,"%s[\"%s\"]=%lld",n==8?"":",",key,(long long)lua_tointeger(limits,-1));
        if (len < 0 || n+len+2 >= sizeof text) goto invalid;
        n += len;
        lua_pop(limits,1);
    }
    lua_settop(limits,top);
    if (n == 8) return 1;
    memcpy(text+n,"}\n",2);
    return game_publish(path,text,n+2,0);
invalid:
    lua_settop(limits,top);
    return 0;
}
