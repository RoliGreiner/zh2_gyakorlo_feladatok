cmake_minimum_required(VERSION 3.20)
project(f04_kupacrendezes CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(f04_kupacrendezes main.cpp heap.hpp woodpecker.hpp)

if(NOT MSVC)
    target_compile_options(f04_kupacrendezes PRIVATE -Wall -Wextra -pedantic)
    # Szigorúbb fordításhoz (minden figyelmeztetés hiba) vedd ki a kommentet:
    # target_compile_options(f04_kupacrendezes PRIVATE -Werror)
endif()
