// Közös stílus a gyakorló feladatok leírásaihoz.
// Fordítás (Typst 0.13+):  typst compile --root .. 01_egyszeru_rendezesek.typ ../01_egyszeru_rendezesek/feladat.pdf

#let targy = "Adatszerkezetek és algoritmusok"

#let feladat(sorszam: 0, cim: "", body) = {
  set document(title: [#sorszam. gyakorló feladat: #cim])
  set page(
    paper: "a4",
    margin: (x: 2.3cm, top: 2.5cm, bottom: 2.2cm),
    header: context {
      if counter(page).get().first() > 1 {
        set text(size: 9pt, fill: luma(90))
        grid(columns: (1fr, auto), targy, [#sorszam. gyakorló feladat: #cim])
        v(-5pt)
        line(length: 100%, stroke: 0.4pt + luma(170))
      }
    },
    footer: context {
      set align(center)
      set text(size: 9pt, fill: luma(90))
      counter(page).display("1")
    },
  )
  set text(lang: "hu", font: "Libertinus Serif", size: 10.5pt)
  set par(justify: true, leading: 0.62em, spacing: 0.95em)
  set heading(numbering: "1.")
  show heading.where(level: 1): it => {
    v(0.55em)
    set text(size: 13pt)
    it
    v(0.15em)
  }
  show heading.where(level: 2): it => {
    v(0.3em)
    set text(size: 11.5pt)
    it
  }
  show raw: set text(font: "DejaVu Sans Mono", size: 8.5pt)
  show raw.where(block: false): box.with(fill: luma(242), inset: (x: 2pt), outset: (y: 2.5pt), radius: 2pt)
  show raw.where(block: true): block.with(
    fill: luma(246), inset: 8pt, radius: 3pt, width: 100%, stroke: 0.4pt + luma(215),
  )
  set list(indent: 0.4em, body-indent: 0.5em)
  set enum(indent: 0.4em, body-indent: 0.5em)
  set table(stroke: 0.5pt + luma(175), inset: 5pt)
  show table: set block(breakable: false)
  show table.cell: set par(justify: false)
  show table.cell.where(y: 0): set text(weight: "bold")

  align(center)[
    #text(size: 17pt, weight: "bold")[#sorszam. gyakorló feladat: #cim]
    #v(1pt)
    #text(size: 11.5pt)[#targy]
    #v(-2pt)
    #text(size: 10pt, fill: luma(80))[Gyakorló feladat a 2. zárthelyi dolgozathoz]
  ]
  v(0.6em)
  body
}

// Kiemelt megjegyzés doboz
#let megjegyzes(cim: "Megjegyzés", body) = block(
  fill: rgb("#eef3fb"), stroke: (left: 3pt + rgb("#5b7fbf")), inset: (x: 10pt, y: 8pt),
  width: 100%, radius: (right: 3pt),
)[*#cim.* #body]

// A minden feladatban azonos "Fordítás és tesztelés" fejezet
#let forditas(hpp: "", cel: "", tesztek: 0, extra: none) = [
  = Fordítás és tesztelés

  #table(
    columns: (auto, 1fr),
    [Fájl], [Szerepe],
    raw(hpp), [Ebben kell dolgozni; a megírandó részeket `// TODO` jelöli. A függvények fejlécét ne változtasd meg, de saját segédfüggvényeket írhatsz.],
    [`main.cpp`], [Az ellenőrző tesztek (`woodpecker` keretrendszerrel). Nem kell módosítani.],
    [`woodpecker.hpp`], [A tesztelő keretrendszer (a házi feladatokból ismert változat).],
    [`CMakeLists.txt`], [CMake projektleíró (C++20, `-Wall -Wextra -pedantic`).],
  )

  *CLion:* a gyakorló feladatok gyökérmappája (az összes feladattal) vagy csak ez a feladatmappa is megnyitható projektként (_File → Open_); futtatáshoz a #raw(cel) konfigurációt kell kiválasztani. *Parancssorból* a feladat mappájában:
  #raw(block: true, lang: "sh", "cmake -S . -B build && cmake --build build && ./build/" + cel)

  A program tesztenként kiírja a teszt nevét és eredményét (`PASS` / `FAIL`; hiba esetén a bukott ellenőrzést és az értékeket is), a végén pedig a `TOTAL POINTS` sor az átment tesztek számát (összesen #tesztek teszt, egyenként 1 pont). Kapcsolók: `-t N` csak az N. tesztet futtatja, `--no-timeout` kikapcsolja az időkorlátokat (pl. debuggoláshoz); CLionban ezek a _Program arguments_ mezőben adhatók meg. #extra

  Az üres sablon lefordul, de minden teszt elbukik; a cél, hogy mind átmenjen.
]
