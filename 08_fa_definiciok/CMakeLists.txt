cmake_minimum_required(VERSION 3.20)
project(f08_fa_definiciok CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(f08_fa_definiciok main.cpp tree_definitions.hpp woodpecker.hpp)

if(NOT MSVC)
    target_compile_options(f08_fa_definiciok PRIVATE -Wall -Wextra -pedantic)
    # Szigorúbb fordításhoz (minden figyelmeztetés hiba) vedd ki a kommentet:
    # target_compile_options(f08_fa_definiciok PRIVATE -Werror)
endif()
