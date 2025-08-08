#include "events.h"
#include <lauxlib.h>
#include <X11/Xlib.h>
#include <X11/keysym.h>  // For KeySym and XLookupString
#include <stdio.h>
#include "core.h"  // for LX11_Display and LX11_DISPLAY_MT

// Helper: map X11 event type int to string
static const char* event_type_to_string(int type) {
    switch (type) {
        case Expose: return "Expose";
        case KeyPress: return "KeyPress";
        case KeyRelease: return "KeyRelease";
        case ButtonPress: return "ButtonPress";
        case ButtonRelease: return "ButtonRelease";
        case MotionNotify: return "MotionNotify";
        case EnterNotify: return "EnterNotify";
        case LeaveNotify: return "LeaveNotify";
        case FocusIn: return "FocusIn";
        case FocusOut: return "FocusOut";
        case KeymapNotify: return "KeymapNotify";
        case ConfigureNotify: return "ConfigureNotify";
        case MapNotify: return "MapNotify";
        case MapRequest: return "MapRequest";
        case ReparentNotify: return "ReparentNotify";
        case UnmapNotify: return "UnmapNotify";
        case DestroyNotify: return "DestroyNotify";
        case GravityNotify: return "GravityNotify";
        case ResizeRequest: return "ResizeRequest";
        case CirculateNotify: return "CirculateNotify";
        case CirculateRequest: return "CirculateRequest";
        case PropertyNotify: return "PropertyNotify";
        case SelectionClear: return "SelectionClear";
        case SelectionRequest: return "SelectionRequest";
        case SelectionNotify: return "SelectionNotify";
        case ColormapNotify: return "ColormapNotify";
        case ClientMessage: return "ClientMessage";
        case MappingNotify: return "MappingNotify";
        default: return "Unknown";
    }
}

// Lua: display:next_event() -> table or nil
static int l_next_event(lua_State *L) {
    LX11_Display *ud = luaL_checkudata(L, 1, LX11_DISPLAY_MT);
    if (!ud->display) {
        return luaL_error(L, "Display is closed");
    }

    if (!XPending(ud->display)) {
        lua_pushnil(L);
        return 1;
    }

    XEvent ev;
    XNextEvent(ud->display, &ev);

    lua_newtable(L);

    lua_pushstring(L, event_type_to_string(ev.type));
    lua_setfield(L, -2, "type");

    switch (ev.type) {
        case KeyPress:
        case KeyRelease: {
            char buf[32];
            KeySym keysym;
            int len = XLookupString(&ev.xkey, buf, sizeof(buf), &keysym, NULL);

            lua_pushinteger(L, ev.xkey.keycode);
            lua_setfield(L, -2, "keycode");

            lua_pushinteger(L, keysym);
            lua_setfield(L, -2, "keysym");

            const char* keyname = XKeysymToString(keysym);
            if (keyname) {
                lua_pushstring(L, keyname);
                lua_setfield(L, -2, "keyname");
            } else {
                lua_pushstring(L, "");
                lua_setfield(L, -2, "keyname");
            }

            if (len > 0) {
                lua_pushlstring(L, buf, len);
                lua_setfield(L, -2, "text");
            }
            break;
        }
        case ConfigureNotify:
            lua_pushinteger(L, ev.xconfigure.width);
            lua_setfield(L, -2, "width");
            lua_pushinteger(L, ev.xconfigure.height);
            lua_setfield(L, -2, "height");
            break;
        case MotionNotify:
            lua_pushinteger(L, ev.xmotion.x);
            lua_setfield(L, -2, "x");
            lua_pushinteger(L, ev.xmotion.y);
            lua_setfield(L, -2, "y");
            break;
        case ButtonPress:
        case ButtonRelease:
            lua_pushinteger(L, ev.xbutton.button);
            lua_setfield(L, -2, "button");
            lua_pushinteger(L, ev.xbutton.x);
            lua_setfield(L, -2, "x");
            lua_pushinteger(L, ev.xbutton.y);
            lua_setfield(L, -2, "y");
            break;
        default:
            break;
    }

    return 1;
}

// Lua: display:pending() -> boolean
static int l_pending(lua_State *L) {
    LX11_Display *ud = luaL_checkudata(L, 1, LX11_DISPLAY_MT);
    if (!ud->display) {
        return luaL_error(L, "Display is closed");
    }
    int count = XPending(ud->display);
    lua_pushboolean(L, count > 0);
    return 1;
}

static const luaL_Reg events_funcs[] = {
    {"next_event", l_next_event},
    {"pending", l_pending},
    {NULL, NULL}
};

int luaopen_events(lua_State *L) {
    // Get the Display userdata metatable created by core
    luaL_getmetatable(L, LX11_DISPLAY_MT);
    if (lua_isnil(L, -1)) {
        return luaL_error(L, "Display metatable not found (did you load core first?)");
    }

    // Register the event functions into the Display metatable (extend methods)
    luaL_setfuncs(L, events_funcs, 0);

    // Pop the metatable off the stack
    lua_pop(L, 1);

    // Return an empty table for the module namespace
    lua_newtable(L);
    return 1;
}
