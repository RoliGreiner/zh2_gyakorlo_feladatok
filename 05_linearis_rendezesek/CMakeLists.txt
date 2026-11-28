cmake_minimum_required(VERSION 3.20)
project(f05_linearis_rendezesek CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(f05_linearis_rendezesek main.cpp linear_sorts.hpp woodpecker.hpp)

if(NOT MSVC)
    target_compile_options(f05_linearis_rendezesek PRIVATE -Wall -Wextra -pedantic)
    # Szigorúbb fordításhoz (minden figyelmeztetés hiba) vedd ki a kommentet:
    # target_compile_options(f05_linearis_rendezesek PRIVATE -Werror)
endif()
