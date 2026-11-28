cmake_minimum_required(VERSION 3.20)
project(f06_hasitas_lancolassal CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(f06_hasitas_lancolassal main.cpp hash_map.hpp woodpecker.hpp)

if(NOT MSVC)
    target_compile_options(f06_hasitas_lancolassal PRIVATE -Wall -Wextra -pedantic)
    # Szigorúbb fordításhoz (minden figyelmeztetés hiba) vedd ki a kommentet:
    # target_compile_options(f06_hasitas_lancolassal PRIVATE -Werror)
endif()
