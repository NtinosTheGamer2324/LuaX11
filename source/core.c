#include "core.h"
#include <lauxlib.h>
#include <lualib.h>
#include <stdio.h>

// Forward declaration for l_new_xwindow so we can reference it in display_methods
static int l_new_xwindow(lua_State *L);

// Open display
static int l_open_display(lua_State *L) {
    const char *name = luaL_optstring(L, 1, NULL);
    Display *dpy = XOpenDisplay(name);
    if (!dpy) {
        return luaL_error(L, "Failed to open X display");
    }

    LX11_Display *ud = (LX11_Display *)lua_newuserdata(L, sizeof(LX11_Display));
    ud->display = dpy;

    luaL_getmetatable(L, LX11_DISPLAY_MT);
    lua_setmetatable(L, -2);
    return 1;
}

// Close display
static int l_close_display(lua_State *L) {
    LX11_Display *ud = luaL_checkudata(L, 1, LX11_DISPLAY_MT);
    if (ud->display) {
        XCloseDisplay(ud->display);
        ud->display = NULL;
    }
    return 0;
}

// Get root window of default screen
static int l_get_root_window(lua_State *L) {
    LX11_Display *ud = luaL_checkudata(L, 1, LX11_DISPLAY_MT);
    if (!ud->display) {
        return luaL_error(L, "Display is closed");
    }
    int screen = DefaultScreen(ud->display);
    Window root = RootWindow(ud->display, screen);
    lua_pushinteger(L, (lua_Integer)root);
    return 1;
}

// GC metamethod
static int l_display_gc(lua_State *L) {
    return l_close_display(L);
}

// Create a simple X11 window and return its ID
static int l_new_xwindow(lua_State *L) {
    LX11_Display *ud = luaL_checkudata(L, 1, LX11_DISPLAY_MT);
    if (!ud->display) {
        return luaL_error(L, "Display is closed");
    }

    const char *title = luaL_checkstring(L, 2);

    Display *dpy = ud->display;
    int screen = DefaultScreen(dpy);

    // Create simple window (position 100,100, size 400x300)
    Window win = XCreateSimpleWindow(
        dpy, 
        RootWindow(dpy, screen), 
        100, 100, 400, 300, 1,
        BlackPixel(dpy, screen),
        WhitePixel(dpy, screen)
    );

    if (!win) {
        return luaL_error(L, "Failed to create window");
    }

    // Set window title
    XStoreName(dpy, win, title);

    // Select input events (to receive basic events)
    XSelectInput(dpy, win, ExposureMask | KeyPressMask | StructureNotifyMask);

    // Map (show) the window
    XMapWindow(dpy, win);

    // Flush the commands to X server
    XFlush(dpy);

    // Return the window ID to Lua
    lua_pushinteger(L, (lua_Integer)win);
    return 1;
}

// Methods for the Display userdata
static const luaL_Reg display_methods[] = {
    {"close", l_close_display},
    {"get_root_window", l_get_root_window},
    {"NewXWindow", l_new_xwindow},
    {"__gc", l_display_gc},
    {NULL, NULL}
};

// Core functions for the module
static const luaL_Reg core_funcs[] = {
    {"open", l_open_display},
    {NULL, NULL}
};

int luaopen_core(lua_State *L) {
    // Create the metatable for Display userdata
    luaL_newmetatable(L, LX11_DISPLAY_MT);
    luaL_setfuncs(L, display_methods, 0);
    lua_pushvalue(L, -1);
    lua_setfield(L, -2, "__index");
    lua_pop(L, 1);

    // Create the module table and register core functions
    lua_newtable(L);
    luaL_setfuncs(L, core_funcs, 0);
    return 1;
}
