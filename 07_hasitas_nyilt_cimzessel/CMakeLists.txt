cmake_minimum_required(VERSION 3.20)
project(f07_hasitas_nyilt_cimzessel CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(f07_hasitas_nyilt_cimzessel main.cpp open_hash_set.hpp woodpecker.hpp)

if(NOT MSVC)
    target_compile_options(f07_hasitas_nyilt_cimzessel PRIVATE -Wall -Wextra -pedantic)
    # Szigorúbb fordításhoz (minden figyelmeztetés hiba) vedd ki a kommentet:
    # target_compile_options(f07_hasitas_nyilt_cimzessel PRIVATE -Werror)
endif()
