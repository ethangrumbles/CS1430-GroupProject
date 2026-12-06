cmake_minimum_required(VERSION 3.15)
project(mi_proyecto)

set(CMAKE_CXX_STANDARD 17)

set(MSYS_ROOT "C:/msys64/ucrt64")

include_directories(${MSYS_ROOT}/include)
link_directories(${MSYS_ROOT}/lib)

add_executable(mi_proyecto main.cpp SDL_Plotter.cpp SDL_Plotter.h
        Maze.cpp
        Maze.h
        Player.cpp
        Player.h
        Enemy.cpp
        Enemy.h)

target_link_libraries(mi_proyecto mingw32 SDL2main SDL2 SDL2_mixer)