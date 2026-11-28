cmake_minimum_required(VERSION 3.20)
project(zh2_gyakorlo_feladatok CXX)

# Minden feladat külön futtatható célt (executable) kap.
# CLionban a futtatási konfigurációk között választható ki, melyik feladat fusson.
add_subdirectory(01_egyszeru_rendezesek)
add_subdirectory(02_osszefesulo_rendezes)
add_subdirectory(03_gyorsrendezes)
add_subdirectory(04_kupacrendezes)
add_subdirectory(05_linearis_rendezesek)
add_subdirectory(06_hasitas_lancolassal)
add_subdirectory(07_hasitas_nyilt_cimzessel)
add_subdirectory(08_fa_definiciok)
add_subdirectory(09_piros_fekete_fa)
add_subdirectory(10_radix_rendezes)
add_subdirectory(11_rendezes_es_hasitas)
