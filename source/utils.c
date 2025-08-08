#include "utils.h"
#include <lauxlib.h>

// Just a dummy utility: return version string
static int l_version(lua_State *L) {
    lua_pushstring(L, "LuaX11 1.0");
    return 1;
}

static const luaL_Reg utils_funcs[] = {
    {"version", l_version},
    {NULL, NULL}
};

int luaopen_utils(lua_State *L) {
    lua_newtable(L);
    luaL_setfuncs(L, utils_funcs, 0);
    return 1;
}
