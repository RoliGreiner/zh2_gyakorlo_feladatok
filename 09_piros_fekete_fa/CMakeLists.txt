cmake_minimum_required(VERSION 3.20)
project(f09_piros_fekete_fa CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(f09_piros_fekete_fa main.cpp rb_tree.hpp woodpecker.hpp)

if(NOT MSVC)
    target_compile_options(f09_piros_fekete_fa PRIVATE -Wall -Wextra -pedantic)
    # Szigorúbb fordításhoz (minden figyelmeztetés hiba) vedd ki a kommentet:
    # target_compile_options(f09_piros_fekete_fa PRIVATE -Werror)
endif()
