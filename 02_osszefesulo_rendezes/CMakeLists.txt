cmake_minimum_required(VERSION 3.20)
project(f02_osszefesulo_rendezes CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(f02_osszefesulo_rendezes main.cpp merge_sort.hpp woodpecker.hpp)

if(NOT MSVC)
    target_compile_options(f02_osszefesulo_rendezes PRIVATE -Wall -Wextra -pedantic)
    # Szigorúbb fordításhoz (minden figyelmeztetés hiba) vedd ki a kommentet:
    # target_compile_options(f02_osszefesulo_rendezes PRIVATE -Werror)
endif()
