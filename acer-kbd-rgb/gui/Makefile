CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra
GTK_CFLAGS := $(shell pkg-config --cflags gtk4)
GTK_LIBS := $(shell pkg-config --libs gtk4)
all: acer-kbd-rgb-gui
acer-kbd-rgb-gui: acer-kbd-rgb-gui.c
	$(CC) $(CFLAGS) $(GTK_CFLAGS) -o $@ $< $(GTK_LIBS)
clean:
	rm -f acer-kbd-rgb-gui
