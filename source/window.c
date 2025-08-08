#include "window.h"
#include <lauxlib.h>
#include <X11/Xlib.h>
#include <stdio.h>

// Get window attributes (width, height)
static int l_get_window_attributes(lua_State *L) {
    lua_Integer window_id = luaL_checkinteger(L, 1);
    Display *dpy = XOpenDisplay(NULL);
    if (!dpy) {
        return luaL_error(L, "Cannot open X display");
    }

    XWindowAttributes attr;
    int status = XGetWindowAttributes(dpy, (Window)window_id, &attr);
    XCloseDisplay(dpy);

    if (status == 0) {
        return luaL_error(L, "Failed to get window attributes");
    }

    lua_newtable(L);
    lua_pushinteger(L, attr.width);
    lua_setfield(L, -2, "width");
    lua_pushinteger(L, attr.height);
    lua_setfield(L, -2, "height");
    return 1;
}

static const luaL_Reg window_funcs[] = {
    {"get_attributes", l_get_window_attributes},
    {NULL, NULL}
};

int luaopen_window(lua_State *L) {
    lua_newtable(L);
    luaL_setfuncs(L, window_funcs, 0);
    return 1;
}
