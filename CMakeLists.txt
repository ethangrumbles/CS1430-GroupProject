cmake_minimum_required(VERSION 3.16)
project(MazeGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Game sources (add new .cpp files here as the project grows)
add_executable(MazeGame
    main.cpp
    Maze.cpp
    Player.cpp
    SDL_Plotter.cpp
    Enemy.cpp
)

# --- SDL2 and SDL2_mixer -------------------------------------------------
# Try the CMake config files that SDL ships first (Arch, Ubuntu, vcpkg, ...),
# then fall back to pkg-config.
find_package(SDL2 CONFIG QUIET)
find_package(SDL2_mixer CONFIG QUIET)

if(TARGET SDL2::SDL2 AND TARGET SDL2_mixer::SDL2_mixer)
    target_link_libraries(MazeGame PRIVATE SDL2::SDL2 SDL2_mixer::SDL2_mixer)
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
    pkg_check_modules(SDL2_MIXER REQUIRED IMPORTED_TARGET SDL2_mixer)
    target_link_libraries(MazeGame PRIVATE PkgConfig::SDL2 PkgConfig::SDL2_MIXER)
endif()

# The code includes <SDL2/SDL.h>, so the parent of the SDL2 header folder
# must be on the include path too (the SDL2 targets only add .../include/SDL2).
find_path(SDL2_PARENT_INCLUDE_DIR SDL2/SDL.h)
if(SDL2_PARENT_INCLUDE_DIR)
    target_include_directories(MazeGame PRIVATE ${SDL2_PARENT_INCLUDE_DIR})
endif()

# --- Game assets -----------------------------------------------------------
# The program opens maze.txt, maze.bmp and player.bmp by relative path,
# so copy them next to the executable after every build.
file(GLOB GAME_ASSETS CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/*.txt"
    "${CMAKE_SOURCE_DIR}/*.bmp"
)
list(REMOVE_ITEM GAME_ASSETS "${CMAKE_SOURCE_DIR}/CMakeLists.txt")

add_custom_command(TARGET MazeGame POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${GAME_ASSETS} $<TARGET_FILE_DIR:MazeGame>
    COMMENT "Copying maze and sprite files next to the executable"
)
