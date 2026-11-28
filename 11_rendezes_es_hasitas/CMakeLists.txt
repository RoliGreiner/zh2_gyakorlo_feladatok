cmake_minimum_required(VERSION 3.20)
project(f11_rendezes_es_hasitas CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(f11_rendezes_es_hasitas main.cpp sort_and_hash.hpp woodpecker.hpp)

if(NOT MSVC)
    target_compile_options(f11_rendezes_es_hasitas PRIVATE -Wall -Wextra -pedantic)
    # Szigorúbb fordításhoz (minden figyelmeztetés hiba) vedd ki a kommentet:
    # target_compile_options(f11_rendezes_es_hasitas PRIVATE -Werror)
endif()
