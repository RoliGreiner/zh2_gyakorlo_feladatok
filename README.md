# Adatszerkezetek és algoritmusok – gyakorló feladatok a 2. ZH-hoz

Tizenegy önálló gyakorló feladat a 2. zárthelyi témaköreihez: rendezőalgoritmusok,
hasítás, piros-fekete fák és a 2-3 fa definíciója. Minden feladat mappájában:

| Fájl              | Tartalom                                                              |
|-------------------|-----------------------------------------------------------------------|
| `feladat.pdf`     | a feladat leírása                                                     |
| `*.hpp`           | a megoldás helye – a megírandó részeket `// TODO` jelöli               |
| `main.cpp`        | ellenőrző tesztek (woodpecker), nem kell módosítani                   |
| `woodpecker.hpp`  | a tesztelő keretrendszer                                              |
| `CMakeLists.txt`  | CMake projekt (C++20)                                                 |

## Feladatok

| #  | Feladat                        | Téma                                                            | Tesztek |
|----|--------------------------------|------------------------------------------------------------------|:------:|
| 1  | `f01_egyszeru_rendezesek`      | beszúró, kiválasztó, buborék- és Shell-rendezés                    | 12 |
| 2  | `f02_osszefesulo_rendezes`     | összefésülés, rekurzív és iteratív merge sort, inverziók száma     | 12 |
| 3  | `f03_gyorsrendezes`            | felosztás, háromutas felosztás, quicksort, quickselect             | 14 |
| 4  | `f04_kupacrendezes`            | süllyesztés, kupacépítés, heapsort, prioritási sor, k legnagyobb   | 14 |
| 5  | `f05_linearis_rendezesek`      | leszámláló, számjegyes (radix) és edényrendezés                    | 11 |
| 6  | `f06_hasitas_lancolassal`      | hasítótábla láncolással (map), újrahasítás                         | 10 |
| 7  | `f07_hasitas_nyilt_cimzessel`  | nyílt címzés, lineáris próbálás, sírkövek                          | 10 |
| 8  | `f08_fa_definiciok`            | piros-fekete fa és 2-3 fa definíciójának ellenőrzése, korlátok     | 11 |
| 9  | `f09_piros_fekete_fa`          | piros-fekete fa: beszúrás forgatásokkal (bónusz: törlés)           | 13 |
| 10 | `f10_radix_rendezes`           | radix sort: tetszőleges alap, LSD/MSD sztringekre, több kulcs      | 16 |
| 11 | `f11_rendezes_es_hasitas`      | rendezés + hasítás: gyakoriság, anagrammák, számsorozat, top-k     | 14 |

A feladatok egymástól függetlenek, tetszőleges sorrendben megoldhatók.
Megoldásokat a csomag nem tartalmaz.

## Futtatás

**CLion:** _File → Open_, és válaszd ki ezt a mappát (vagy csak egy feladat mappáját).
A CMake betöltése után a futtatási konfigurációk között minden feladatnak külön célja van
(`f01_egyszeru_rendezesek`, `f02_osszefesulo_rendezes`, …).

**Parancssor** (egy feladat mappájában):

```sh
cmake -S . -B build && cmake --build build && ./build/f01_egyszeru_rendezesek
```

Hasznos kapcsolók a tesztprogramnak: `-t N` (csak az N. teszt), `--no-timeout`
(időkorlátok nélkül, pl. debuggoláshoz). Az üres sablon lefordul, de minden teszt elbukik.

Szigorúbb fordításhoz (minden figyelmeztetés hiba) a feladat `CMakeLists.txt`-jében
ki lehet kommentezni a `-Werror` sort.

## A leírások forrása

A PDF-ek a `leirasok_forras` mappában lévő Typst fájlokból készülnek:

```sh
pip install typst
cd leirasok_forras && python3 build_pdfs.py        # mind
python3 build_pdfs.py 03                           # csak a 3. feladat
```

(Vagy a `typst` parancssori programmal: `typst compile 03_gyorsrendezes.typ ../03_gyorsrendezes/feladat.pdf`.)
