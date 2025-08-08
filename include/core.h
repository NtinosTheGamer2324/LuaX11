#ifndef CORE_H
#define CORE_H

#include <X11/Xlib.h>
#include <lua.h>

typedef struct {
    Display *display;
} LX11_Display;

#define LX11_DISPLAY_MT "LuaX11.Display"

int luaopen_core(lua_State *L);

#endif // CORE_H
