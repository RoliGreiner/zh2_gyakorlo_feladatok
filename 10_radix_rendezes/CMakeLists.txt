cmake_minimum_required(VERSION 3.20)
project(f10_radix_rendezes CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(f10_radix_rendezes main.cpp radix_sort.hpp woodpecker.hpp)

if(NOT MSVC)
    target_compile_options(f10_radix_rendezes PRIVATE -Wall -Wextra -pedantic)
    # Szigorúbb fordításhoz (minden figyelmeztetés hiba) vedd ki a kommentet:
    # target_compile_options(f10_radix_rendezes PRIVATE -Werror)
endif()
