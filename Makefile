# Build the gomoku program: every *.cpp in a one-level sub-directory is compiled
# into build/<dir>/<name>.o and linked into the single executable
# build/gomoku.exe.  Tested with GNU Make 4.4.1, g++ 16.2.0 and EasyX 26.10.25
# on Windows.  EasyX is a C++ library, so the sources are compiled as C++17.
#
#   make                 build build/gomoku.exe
#   make obj             compile every source file, skip linking
#   make run             build, then run it (append ARGS="..." for arguments)
#   make clean           delete the build/ folder
#   make help            list the targets
#   make -j              build in parallel
#   make CXXFLAGS="-std=c++17 -O2 -Wall"   override flags for one run
#
# ASCII only on purpose: GNU Make on Windows keeps file names in UTF-8 but
# reads this file as ANSI, so non-ASCII paths are discovered with $(wildcard)
# instead of being written here literally.  Every source and folder name below
# is plain ASCII, which is also what makes -MMD/-MP dependency files safe.
#
# Layout this Makefile expects:
#   */<name>.cpp   one level of sub-directories only (board, display, main, ...)
#   */<name>.h     headers next to the sources, found via the -I flags below
# The sub-directory structure is kept inside build/, so two different folders
# may both contain e.g. board.cpp without clobbering each other.

# CXX is pre-defined as g++ by make.  Keep command-line and exported overrides.
CXX     ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -g -O0
# MBCS EasyX matches the existing char-based program; keep it as a console app
# so that the current stdin/stdout controls and prompts remain available.
LDLIBS  ?= -leasyx -lgdi32 -lole32 -lwinmm -lm
BUILD   := build
TARGET  := $(BUILD)/gomoku.exe

SRCS    := $(wildcard */*.cpp)
OBJS    := $(patsubst %.cpp,$(BUILD)/%.o,$(SRCS))
# Every sub-directory holding a .cpp *or* a .h is an include directory, so a
# header-only folder (e.g. include/) needs no change to this file.  The root
# directory is listed first because its headers (publib.h) do not match the
# "*/*.h" pattern.
INCS    := -I. $(addprefix -I,$(patsubst %/,%,$(sort $(dir $(wildcard */*.cpp */*.h)))))
DEPS    := $(OBJS:.o=.d)

.PHONY: all obj run clean help

all: $(TARGET)

# Compile-only check: useful while main() does not exist yet.
obj: $(OBJS)

# Fail with a readable message when there is nothing to build, but still let
# `make clean` / `make help` run in an empty or half-deleted tree.
ifeq ($(strip $(SRCS)),)
ifneq ($(filter-out clean help,$(or $(MAKECMDGOALS),all)),)
$(error No *.cpp files found in any sub-directory)
endif
endif

# Create the object directory first (no trailing backslash: cmd.exe would
# treat it as an escaped quote), then compile and emit a .d dependency file.
# The leading `-` plus `2>NUL` makes two objects of the same folder safe under
# `make -j`: losing that mkdir race is not an error.
$(BUILD)/%.o: %.cpp
	@-if not exist "$(subst /,\,$(@D))" mkdir "$(subst /,\,$(@D))" 2>NUL
	$(CXX) $(CXXFLAGS) $(INCS) -MMD -MP -c $< -o $@

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@ $(LDFLAGS) $(LDLIBS)

run: $(TARGET)
	@$(subst /,\,$(TARGET)) $(ARGS)

clean:
	@-if exist "$(subst /,\,$(BUILD))" rmdir /S /Q "$(subst /,\,$(BUILD))"
	@echo [CLEAN] $(BUILD)

help:
	@echo Targets: all (default), obj, run, clean, help

# Never leave a half-written .o or .exe behind that a later build would treat
# as up to date.
.DELETE_ON_ERROR:

-include $(DEPS)
