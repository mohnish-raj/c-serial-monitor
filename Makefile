CFLAGS := -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Os -std=c23 -Iinclude
CC := gcc

TARGET := bin/serial

SRCDIR := src
INCDIR := include
BUILDDIR := build
BINDIR := bin

SOURCES := $(wildcard $(SRCDIR)/*.c)
OBJECTS := $(patsubst $(SRCDIR)/%.c,$(BUILDDIR)/%.o,$(SOURCES))

all : $(TARGET)

$(TARGET) : $(OBJECTS) | $(BINDIR)
	@echo $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^

$(BUILDDIR)/%.o : $(SRCDIR)/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILDDIR) $(BINDIR) :
	mkdir -p $@

clean :
	rm -rf $(BUILDDIR) $(BINDIR)

debug :
	gdb $(TARGET)

run : $(TARGET)
	@./$(TARGET)

.PHONY : all clean debug run
