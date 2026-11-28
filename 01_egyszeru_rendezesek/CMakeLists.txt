cmake_minimum_required(VERSION 3.20)
project(f01_egyszeru_rendezesek CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(f01_egyszeru_rendezesek main.cpp simple_sorts.hpp woodpecker.hpp)

if(NOT MSVC)
    target_compile_options(f01_egyszeru_rendezesek PRIVATE -Wall -Wextra -pedantic)
    # Szigorúbb fordításhoz (minden figyelmeztetés hiba) vedd ki a kommentet:
    # target_compile_options(f01_egyszeru_rendezesek PRIVATE -Werror)
endif()
