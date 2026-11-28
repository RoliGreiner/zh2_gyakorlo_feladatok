"""Az összes feladatleírás PDF-be fordítása.

Használat (a leirasok_forras mappából):  python3 build_pdfs.py
Szükséges: pip install typst   (vagy a typst parancssori programmal:
           typst compile 01_egyszeru_rendezesek.typ ../01_egyszeru_rendezesek/feladat.pdf)
"""
import pathlib
import sys

import typst

here = pathlib.Path(__file__).resolve().parent
sources = sorted(here.glob("[0-9][0-9]_*.typ"))
only = set(sys.argv[1:])
for src in sources:
    if only and src.stem[:2] not in only:
        continue
    target = here.parent / src.stem / "feladat.pdf"
    _, warnings = typst.compile_with_warnings(str(src), output=str(target), root=str(here),
                                              ignore_system_fonts=True)
    for w in warnings:
        print(f"{src.name}: figyelmeztetés: {w}")
    print(f"{src.name} -> {target.relative_to(here.parent)}")
