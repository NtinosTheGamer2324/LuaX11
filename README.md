# LuaX11 - Lightweight Lua Bindings for X11

A minimal Lua binding for X11 window and event management, with basic window creation and event handling, designed to work with Openbox, tint2, and other X11 environments.

---

## Requirements

- Linux or any Unix-like system with X11
- X11 development libraries and headers (libX11-dev or equivalent)
- Lua 5.4 development files (lua5.4-dev)
- A C compiler (gcc recommended)
- make

---

## Dependencies

- Xlib (libX11)
- Lua (lua, lauxlib, lualib)

---

## Compilation Instructions

1. Clone or copy the source files:
   - core.c / core.h
   - events.c / events.h
   - Other source files you have

2. Compile with the following command:

make

---

## Usage

Load the module from Lua:

local core = require("luax11")

local display = luax11.core.open()  -- Open default X display

local root = display:get_root_window()
print("Root window ID:", root)

local window_id = display:NewXWindow("Test Window")
print("Window ID:", window_id)

while display:pending() do
    local ev = display:next_event()
    if ev then
        print("Event:", ev.type)
        -- Handle events accordingly
    end
end

display:close()

---

## API Reference

### core module

- core.open([display_name])
  Opens an X display. Returns a Display userdata object.

### Display userdata methods

- display:close()
  Closes the X display connection.

- display:get_root_window()
  Returns the root window ID of the default screen.

- display:NewXWindow(title)
  Creates a simple X window with the given title. Returns the window ID.

- display:pending()
  Returns boolean indicating if X events are pending.

- display:next_event()
  Returns a Lua table describing the next X event or nil if none pending.

---

## Event Types

- Expose
- KeyPress
- KeyRelease
- ButtonPress
- ButtonRelease
- MotionNotify
- ConfigureNotify
- DestroyNotify
- UnmapNotify
- MapNotify

---

## Notes

- When a window is minimized or restored, you will receive UnmapNotify or MapNotify events.
- Moving or resizing a window triggers ConfigureNotify.
- Undecorated windows in Openbox might not have standard window manager controls; consider using taskbars or external tools like tint2 to manage them.
