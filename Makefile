RAYLIB ?= /home/yume/.local
RAYLIB_INCLUDE_DIR ?= $(RAYLIB)/include
RAYLIB_LIB_DIR ?= $(RAYLIB)/lib

INCFLAGS := -I $(RAYLIB_INCLUDE_DIR) $(shell pkg-config --cflags gl x11)
LDFLAGS := -L $(RAYLIB_LIB_DIR) -lraylib -lm -lpthread -ldl -lrt $(shell pkg-config --libs gl x11)
CFLAGS := -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Os -std=c99 -Iinclude $(INCFLAGS) $(LDFLAGS)
CC := gcc

TARGET := bin/serial

SRCDIR := ./src
INCDIR := ./include
BUILDDIR := ./build
BINDIR := ./bin

SOURCES := $(wildcard $(SRCDIR)/*.c)
OBJECTS := $(patsubst $(SRCDIR)/%.c,$(BUILDDIR)/%.o,$(SOURCES))

all : $(TARGET)

$(TARGET) : $(OBJECTS) | $(BINDIR)
	@echo $(OBJECTS)
	$(CC) $^ $(CFLAGS) -o $@

$(BUILDDIR)/%.o : $(SRCDIR)/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR) $(BINDIR) :
	mkdir -p $@

clean :
	rm -rf $(BUILDDIR) $(BINDIR)

debug :
	echo $(NIX_LDFLAGS)
	# gdb $(TARGET)

run : $(TARGET)
	@./$(TARGET)

.PHONY : all clean debug run
