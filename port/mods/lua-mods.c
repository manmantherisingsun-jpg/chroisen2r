/* script (Lua) built-ins on the exact-source port (host code). A script mod runs inside this small
   host, which talks to the loader only through the public C2rModApi table, exactly like a native mod: mod.on
   and mod.filter become c2r_on / c2r_filter_int registrations, mod.settings reads c2r_setting.
   Lua is the copy in third_party/lua, compiled into the port.

   Script surface (the same names as in 0.1.x): mod.id, mod.on(event, fn), mod.filter(name, fn),
   mod.settings.<name>, mod.setting(name), mod.random(), mod.data (slot counts in game-limits.c), and the game
   table: try_pickup, add_chro, message, save, notice. Unsupported game calls are harmless no-ops. */
#include "port-mods.h"
#include <lauxlib.h>
#include <lua.h>
#include <lualib.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct LuaHandler {
    lua_State *L;
    int ref;
    char name[40];
    const C2rModApi *api;
} LuaHandler;

static LuaHandler luaHandlers[64];
static int luaHandlerCount;

static const C2rModApi *api_of(lua_State *L) { return lua_touserdata(L, lua_upvalueindex(1)); }

static void report(lua_State *L, const char *id, const char *where) {
    fprintf(stderr, "mods: %s: %s: %s\n", id, where, lua_tostring(L, -1) ? lua_tostring(L, -1) : "error");
    lua_pop(L, 1);
}

/* Event payloads become tables (docs/modding.md lists the fields of each event). */
static void push_payload(lua_State *L, const char *name, void *payload) {
    lua_newtable(L);
    if (!payload) return;
    if (!strcmp(name, "tick")) {
        lua_pushinteger(L, ((C2rTick *)payload)->frame);
        lua_setfield(L, -2, "frame");
    } else if (!strcmp(name, "enemy_killed")) {
        C2rEnemyKilled *e = payload;
        lua_pushinteger(L,e->enemy_id), lua_setfield(L,-2,"enemy_id");
        lua_pushinteger(L,e->level), lua_setfield(L,-2,"level");
        lua_pushinteger(L,e->x), lua_setfield(L,-2,"x");
        lua_pushinteger(L,e->y), lua_setfield(L,-2,"y");
        lua_pushboolean(L,e->boss), lua_setfield(L,-2,"boss");
        lua_pushinteger(L,e->kind), lua_setfield(L,-2,"kind");
        lua_pushinteger(L,e->player_level), lua_setfield(L,-2,"player_level");
    } else if (!strcmp(name, "shop_bought")) {
        C2rShopBought *e = payload;
        lua_pushinteger(L,e->item_id), lua_setfield(L,-2,"item_id");
        lua_pushinteger(L,e->tab), lua_setfield(L,-2,"tab");
        lua_pushinteger(L,e->row), lua_setfield(L,-2,"row");
    } else if (!strcmp(name, "frame")) {
        C2rFrame *f = payload;
        lua_pushinteger(L, (lua_Integer)f->now_ms), lua_setfield(L, -2, "now_ms");
        lua_pushboolean(L, f->loaded), lua_setfield(L, -2, "loaded");
        lua_pushinteger(L, f->menu), lua_setfield(L, -2, "menu");
        lua_pushboolean(L, f->popup), lua_setfield(L, -2, "popup");
        lua_pushboolean(L, f->dungeon_active), lua_setfield(L, -2, "dungeon_active");
    }
}

static void on_event(void *payload, void *user) {
    LuaHandler *h = user;
    lua_rawgeti(h->L, LUA_REGISTRYINDEX, h->ref);
    push_payload(h->L, h->name, payload);
    if (lua_pcall(h->L, 1, 0, 0) != LUA_OK) report(h->L, h->api->mod_id, h->name);
}

/* fn(value, extras...) -> number | boolean [, reason]; nil keeps the value. */
static int on_filter(int value, const int *extra, int count, void *user) {
    LuaHandler *h = user;
    int i, result = value;
    lua_rawgeti(h->L, LUA_REGISTRYINDEX, h->ref);
    lua_pushinteger(h->L, value);
    for (i = 0; i < count; i++) lua_pushinteger(h->L, extra[i]);
    if (lua_pcall(h->L, 1 + count, 1, 0) != LUA_OK) {
        report(h->L, h->api->mod_id, h->name);
        return value;
    }
    if (lua_isboolean(h->L, -1)) result = lua_toboolean(h->L, -1);
    else if (lua_isinteger(h->L, -1)) result = (int)lua_tointeger(h->L, -1);
    else if (lua_isnumber(h->L, -1)) result = (int)lua_tonumber(h->L, -1);
    lua_pop(h->L, 1);
    return result;
}

static int add_handler(lua_State *L, int filter) {
    const C2rModApi *api = api_of(L);
    const char *name = luaL_checkstring(L, 1);
    LuaHandler *h;
    luaL_checktype(L, 2, LUA_TFUNCTION);
    if (luaHandlerCount >= (int)(sizeof luaHandlers / sizeof *luaHandlers) || strlen(name) >= sizeof h->name)
        return luaL_error(L, "too many handlers");
    h = &luaHandlers[luaHandlerCount++];
    h->L = L;
    h->api = api;
    snprintf(h->name, sizeof h->name, "%s", name);
    lua_pushvalue(L, 2);
    h->ref = luaL_ref(L, LUA_REGISTRYINDEX);
    if (filter) api->c2r_filter_int(name, on_filter, h);
    else if (!strcmp(name,"tick") && !strcmp(api->mod_id,"auto_pickup"))
        api->c2r_on("drop_tick", on_event, h);
    else api->c2r_on(name, on_event, h);
    return 0;
}
static int mod_on(lua_State *L) { return add_handler(L, 0); }
static int mod_filter(lua_State *L) { return add_handler(L, 1); }

static int mod_setting(lua_State *L) {
    const C2rModApi *api = api_of(L);
    lua_pushinteger(L, api->c2r_setting(api->mod_id, luaL_checkstring(L, 1)));
    return 1;
}
/* mod.settings.<name>: a setting whose maximum is 1 (a toggle) reads as a boolean, any other as a number.
   mod.setting(name) above always returns the number. */
static int settings_index(lua_State *L) {
    const C2rModApi *api = api_of(L);
    C2rSettingBounds bounds;
    const char *name = luaL_checkstring(L, 2);
    unsigned value = api->c2r_setting(api->mod_id, name);
    if (api->c2r_setting_bounds(api->mod_id, name, &bounds) && bounds.maximum == 1) lua_pushboolean(L, value != 0);
    else lua_pushinteger(L, value);
    return 1;
}
/* The mod's own RNG (xorshift32, seeded from its id), so game RNG draws are untouched. */
static int mod_random(lua_State *L) {
    unsigned *state = lua_touserdata(L, lua_upvalueindex(2));
    *state ^= *state << 13, *state ^= *state >> 17, *state ^= *state << 5;
    lua_pushnumber(L, (*state >> 8) / 16777216.0);
    return 1;
}

static int game_try_pickup(lua_State *L) {
    api_of(L)->c2r_game_try_pickup((unsigned)luaL_optinteger(L, 1, 0));
    return 0;
}
static int game_add_chro(lua_State *L) {
    lua_pushboolean(L, api_of(L)->c2r_game_add_chro((int)luaL_checkinteger(L, 1)));
    return 1;
}
static int game_message(lua_State *L) {
    api_of(L)->c2r_game_message(luaL_checkstring(L, 1));
    return 0;
}
static int game_save(lua_State *L) {
    lua_pushboolean(L, api_of(L)->c2r_game_save());
    return 1;
}
static int game_notice(lua_State *L) {
    api_of(L)->c2r_game_notice(luaL_checkstring(L, 1), (unsigned)luaL_optinteger(L, 2, 2));
    return 0;
}

static void set_fn(lua_State *L, const C2rModApi *api, lua_CFunction fn, const char *name) {
    lua_pushlightuserdata(L, (void *)api);
    lua_pushcclosure(L, fn, 1);
    lua_setfield(L, -2, name);
}

int port_lua_mod(const C2rModApi *api, const char *path) {
    lua_State *L = luaL_newstate();
    unsigned *rng;
    const char *p;
    if (!L) return 1;
    /* Sandbox: base, table, string and math only (no io, os, package, debug). */
    luaL_requiref(L, LUA_GNAME, luaopen_base, 1), lua_pop(L, 1);
    luaL_requiref(L, LUA_TABLIBNAME, luaopen_table, 1), lua_pop(L, 1);
    luaL_requiref(L, LUA_STRLIBNAME, luaopen_string, 1), lua_pop(L, 1);
    luaL_requiref(L, LUA_MATHLIBNAME, luaopen_math, 1), lua_pop(L, 1);
    lua_pushnil(L), lua_setglobal(L, "dofile");
    lua_pushnil(L), lua_setglobal(L, "loadfile");
    /* load() also takes precompiled chunks, and a crafted one can corrupt the VM. No mod needs either. */
    lua_pushnil(L), lua_setglobal(L, "load");
    lua_getglobal(L, "string"), lua_pushnil(L), lua_setfield(L, -2, "dump"), lua_pop(L, 1);
    lua_newtable(L);
    set_fn(L, api, game_try_pickup, "try_pickup");
    set_fn(L, api, game_add_chro, "add_chro");
    set_fn(L, api, game_message, "message");
    set_fn(L, api, game_save, "save");
    set_fn(L, api, game_notice, "notice");
    lua_setglobal(L, "game");
    lua_newtable(L); /* mod */
    lua_pushstring(L, api->mod_id), lua_setfield(L, -2, "id");
    set_fn(L, api, mod_on, "on");
    set_fn(L, api, mod_filter, "filter");
    set_fn(L, api, mod_setting, "setting");
    lua_newtable(L), lua_setfield(L, -2, "data");
    if (!strcmp(api->mod_id,"chro_purchase_limits")) {
        extern void port_limits_bind(lua_State *);
        port_limits_bind(L);
    }
    lua_newtable(L); /* settings, read through c2r_setting */
    lua_newtable(L);
    set_fn(L, api, settings_index, "__index");
    lua_setmetatable(L, -2);
    lua_setfield(L, -2, "settings");
    lua_pushlightuserdata(L, (void *)api);
    rng = lua_newuserdatauv(L, sizeof *rng, 0);
    for (*rng = 2166136261u, p = api->mod_id; *p; p++) *rng = (*rng ^ (unsigned char)*p) * 16777619u;
    if (!*rng) *rng = 1;
    lua_pushcclosure(L, mod_random, 2);
    lua_setfield(L, -2, "random");
    if (luaL_loadfilex(L, path, "t") != LUA_OK) {
        report(L, api->mod_id, "load");
        return 1;
    }
    lua_pushvalue(L, -2);
    if (lua_pcall(L, 1, 0, 0) != LUA_OK) {
        report(L, api->mod_id, "run");
        return 1;
    }
    lua_pop(L, 1);
    return 0;
}
