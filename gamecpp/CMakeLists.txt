cmake_minimum_required(VERSION 4.0)
project(gamecpp)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)

add_executable(gamecpp
        main.cpp
        Car.cpp
        Car.h
        Track.cpp
        Track.h
        Opponent.cpp
        Opponent.h
        InputHandler.cpp
        InputHandler.h
        Game.cpp
        Game.h
        Game.cpp
)
