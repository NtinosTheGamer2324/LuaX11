CC = gcc
CFLAGS = -O2 -fPIC -I/usr/include/lua5.4 -Iinclude
LDFLAGS = -shared

SRC = source/LuaX11.c source/core.c source/window.c source/events.c source/utils.c
OBJ = $(patsubst source/%.c, build/%.o, $(SRC))

all: luax11.so

luax11.so: $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^ -lX11 -llua5.4 -ldl -lm -lpthread -lrt

build/%.o: source/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

clean:
	rm -rf build luax11.so
