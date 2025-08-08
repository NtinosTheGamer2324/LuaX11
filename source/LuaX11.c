#include <lua.h>
#include <lauxlib.h>

int luaopen_core(lua_State *L);
int luaopen_window(lua_State *L);
int luaopen_events(lua_State *L);
int luaopen_utils(lua_State *L);

int luaopen_luax11(lua_State *L) {
    lua_newtable(L);

    luaopen_core(L);
    lua_setfield(L, -2, "core");

    luaopen_window(L);
    lua_setfield(L, -2, "window");

    luaopen_events(L);
    lua_setfield(L, -2, "events");

    luaopen_utils(L);
    lua_setfield(L, -2, "utils");

    return 1;
}
