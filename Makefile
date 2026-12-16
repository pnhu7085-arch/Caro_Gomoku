# Makefile cho Windows (MinGW / Raylib w64devkit / MSYS2)
# Cach dung mac dinh (voi bo cai Raylib chinh thuc tai C:/raylib):
#   mingw32-make
#   mingw32-make run
#
# Neu dung MSYS2 (ucrt64 / mingw64) da cai pacman -S mingw-w64-ucrt-x86_64-raylib:
#   make USE_SYSTEM_RAYLIB=1

CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -O2 -Isrc

RAYLIB_PATH ?= C:/raylib/raylib/src
BUILD_DIR := build
TARGET := $(BUILD_DIR)/caro_game.exe

SRCS := src/main.cpp src/caro_logic.cpp src/caro_ui.cpp src/file_manager.cpp

ifeq ($(USE_SYSTEM_RAYLIB),1)
  INCLUDES :=
  LIBPATHS :=
else
  INCLUDES := -I$(RAYLIB_PATH)
  LIBPATHS := -L$(RAYLIB_PATH)
endif

LDFLAGS := -lraylib -lopengl32 -lgdi32 -lwinmm

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRCS)
	@if not exist "$(BUILD_DIR)" mkdir "$(BUILD_DIR)"
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SRCS) -o $(TARGET) $(LIBPATHS) $(LDFLAGS)

run: all
	$(TARGET)

clean:
	@if exist "$(BUILD_DIR)" rmdir /s /q "$(BUILD_DIR)"
