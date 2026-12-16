cmake_minimum_required(VERSION 3.16)
project(CaroGomoku VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 1. Uu tien tim thu vien Raylib da cai san tren may (MSYS2 / vcpkg / he thong)
find_package(raylib QUIET)

# 2. Neu chua cai san, tu dong tai va bien dich Raylib 5.5 qua FetchContent
if(NOT raylib_FOUND)
  include(FetchContent)
  set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
  set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
  )
  FetchContent_MakeAvailable(raylib)
endif()

# Danh sach 4 cum file nguon huong thu tuc
set(CARO_SOURCES
  src/main.cpp
  src/caro_logic.cpp
  src/caro_ui.cpp
  src/file_manager.cpp
)

add_executable(caro_game ${CARO_SOURCES})

target_include_directories(caro_game PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(caro_game PRIVATE raylib)

# Bat canh bao nghiem ngat theo Google C++ Style / KTLT
if(MSVC)
  target_compile_options(caro_game PRIVATE /W4)
else()
  target_compile_options(caro_game PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Mac dinh thu muc lam viec khi chay tu IDE la goc du an de doc data/ va assets/
set_target_properties(caro_game PROPERTIES
  VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
