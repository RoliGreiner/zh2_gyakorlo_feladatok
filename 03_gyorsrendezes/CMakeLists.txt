cmake_minimum_required(VERSION 3.20)
project(f03_gyorsrendezes CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(f03_gyorsrendezes main.cpp quick_sort.hpp woodpecker.hpp)

if(NOT MSVC)
    target_compile_options(f03_gyorsrendezes PRIVATE -Wall -Wextra -pedantic)
    # Szigorúbb fordításhoz (minden figyelmeztetés hiba) vedd ki a kommentet:
    # target_compile_options(f03_gyorsrendezes PRIVATE -Werror)
endif()
