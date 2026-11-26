# Build the gomoku program: every *.c in a one-level sub-directory is compiled
# into build/<dir>/<name>.o and linked into the single executable
# build/gomoku.exe.  Tested with GNU Make 4.4.1 and GCC 16.2.0 on Windows.
#
#   make                 build build/gomoku.exe
#   make obj             compile every source file, skip linking
#   make run             build, then run it (append ARGS="..." for arguments)
#   make clean           delete the build/ folder
#   make help            list the targets
#   make -j              build in parallel
#   make CFLAGS="-std=c17 -O2 -Wall"   override flags for one run
#
# ASCII only on purpose: GNU Make on Windows keeps file names in UTF-8 but
# reads this file as ANSI, so non-ASCII paths are discovered with $(wildcard)
# instead of being written here literally.  Every source and folder name below
# is plain ASCII, which is also what makes -MMD/-MP dependency files safe.
#
# Layout this Makefile expects:
#   */<name>.c     one level of sub-directories only (board, display, main, ...)
#   */<name>.h     headers next to the sources, found via the -I flags below
# The sub-directory structure is kept inside build/, so two different folders
# may both contain e.g. board.c without clobbering each other.

# ":=" not "?=": GNU Make already defines CC=cc by default, so "?=" would keep
# "cc" instead of "gcc". A command-line CC=... still overrides this.
CC      := gcc
CFLAGS  ?= -std=c17 -Wall -Wextra -g -O0
LDLIBS  ?= -lm
BUILD   := build
TARGET  := $(BUILD)/gomoku.exe

SRCS    := $(wildcard */*.c)
OBJS    := $(patsubst %.c,$(BUILD)/%.o,$(SRCS))
INCS    := $(addprefix -I,$(patsubst %/,%,$(sort $(dir $(SRCS)))))
DEPS    := $(OBJS:.o=.d)

.PHONY: all obj run clean help

all: $(TARGET)

# Compile-only check: useful while main() does not exist yet.
obj: $(OBJS)

ifeq ($(strip $(SRCS)),)
$(error No *.c files found in any sub-directory)
endif

# Create the object directory first (no trailing backslash: cmd.exe would
# treat it as an escaped quote), then compile and emit a .d dependency file.
$(BUILD)/%.o: %.c
	@if not exist "$(subst /,\,$(@D))" mkdir "$(subst /,\,$(@D))" >NUL
	$(CC) $(CFLAGS) $(INCS) -MMD -MP -c $< -o $@

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@ $(LDLIBS)

run: $(TARGET)
	@$(subst /,\,$(TARGET)) $(ARGS)

clean:
	@-if exist "$(subst /,\,$(BUILD))" rmdir /S /Q "$(subst /,\,$(BUILD))"
	@echo [CLEAN] $(BUILD)

help:
	@echo Targets: all (default), obj, run, clean, help

-include $(DEPS)
