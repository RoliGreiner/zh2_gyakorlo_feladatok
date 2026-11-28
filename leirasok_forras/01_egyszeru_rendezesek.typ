#import "sablon.typ": *
#show: feladat.with(sorszam: 1, cim: "Egyszerű rendezések")

= A feladat áttekintése

A feladat négy klasszikus, összehasonlításon alapuló rendezőalgoritmus megvalósítása: a beszúró, a kiválasztó, a buborék- és a Shell-rendezésé. Mind a négy függvénysablon a `simple_sorts.hpp` fájlban található, és *helyben* rendezi a kapott `std::vector`-t (nem ad vissza új vektort).

Három függvény egy összehasonlító objektumot is kap (`comp`). Ennek jelentése:

#align(center)[`comp(a, b) == true`  #h(0.5em) ⟺ #h(0.5em) az `a` elemnek a `b` elem *előtt* kell állnia.]

Az alapértelmezés `std::less<T>`, ez növekvő sorrendet ad. Csökkenő sorrendhez például `std::greater<T>` adható meg, de lambda is lehet. Ezekben a függvényekben az elemeket *kizárólag* a `comp` segítségével szabad összehasonlítani.

= Megvalósítandó függvények

```cpp
template <typename T, typename Compare = std::less<T>>
void insertionSort(std::vector<T>& v, Compare comp = Compare());

template <typename T, typename Compare = std::less<T>>
void selectionSort(std::vector<T>& v, Compare comp = Compare());

template <typename T>
long long bubbleSort(std::vector<T>& v);

template <typename T, typename Compare = std::less<T>>
void shellSort(std::vector<T>& v, Compare comp = Compare());
```

== `insertionSort` – beszúró rendezés
A vektor elejét rendezettnek tekintve minden következő elemet a helyére szúr be a rendezett részbe. A rendezésnek *stabilnak* kell lennie: az egyenlő (egyik sem „előzi meg” a másikat) elemek egymáshoz viszonyított sorrendje nem változhat. Például ha `(kulcs, betű)` párokat csak a kulcs szerint rendezünk:

#align(center)[`(3,a) (1,b) (3,c) (2,d) (1,e)`  #h(0.4em) ⟶ #h(0.4em) `(1,b) (1,e) (2,d) (3,a) (3,c)`]

== `selectionSort` – kiválasztó rendezés
Minden lépésben megkeresi a még rendezetlen rész „legkisebb” (a `comp` szerint legelőrébb kerülő) elemét, és a rendezetlen rész elejére cseréli. Stabilitás nem követelmény.

== `bubbleSort` – buborékrendezés
Növekvő sorrendbe rendez az elemek `operator<` műveletével. Szabályok:
- csak *szomszédos* elemeket cserélhet, és csak akkor, ha a bal oldali szigorúan nagyobb (egyenlőket nem cserél);
- ha egy teljes menetben egyetlen csere sem történt, *azonnal* álljon meg (majdnem rendezett bemenetre így közel lineáris idejű);
- visszatérési értéke a végrehajtott cserék száma. (Ez éppen a bemenet *inverzióinak* száma, vagyis azon `i < j` indexpároké, amelyekre `v[i] > v[j]`.)

Például `[5, 4, 3, 2, 1]` rendezése 10 cserét, `[2, 2, 1, 1]` rendezése 4 cserét jelent.

== `shellSort` – Shell-rendezés
Csökkenő lépésközökkel (gap) végzett beszúró rendezések sorozata: egy `h` lépésközű menet az egymástól `h` távolságra lévő elemekből álló részsorozatokat rendezi. Az utolsó menet lépésköze 1 (ez egy közönséges beszúró rendezés). A lépésköz-sorozat szabadon választható (pl. $n\/2, n\/4, dots, 1$, vagy a Knuth-féle $1, 4, 13, 40, dots$), de nagy bemenetre a futásnak lényegesen gyorsabbnak kell lennie a sima beszúró rendezésénél: egy 50 000 elemű véletlen vektort 500 ms alatt kell rendeznie.

= Megkötések

- A `std::sort`, `std::stable_sort`, `std::partial_sort`, `std::nth_element`, `std::make_heap` / `std::sort_heap`, valamint a `std::set` / `std::multiset` *nem használható*.
- `std::swap`, `std::move` és a `std::vector` tagfüggvényei használhatók.

#forditas(
  hpp: "simple_sorts.hpp",
  cel: "f01_egyszeru_rendezesek",
  tesztek: 12,
  extra: [Az időmérő tesztek (`MEASURE`) korlátai bőkezűek: egy helyes megoldás Debug módban is a korlát töredéke alatt fut. A négyzetes futási idejű (vagy korai leállás nélküli) változat viszont ezeken `TIMEOUT` üzenettel elbukik.],
)

= Gondold végig

- Mi történik üres és egyelemű vektor esetén?
- A ciklusváltozók gyakran `std::size_t` típusúak: hol fordulhat elő, hogy egy 0 értékű előjel nélküli számot csökkentesz?
- Mitől lesz a beszúró rendezés stabil, és melyik összehasonlítás „rontaná el” a stabilitást?
- Miért nem stabil a kiválasztó rendezés? Adj rá ellenpéldát!

== Ellenőrző kérdések (elmélet)

+ Mennyi a négy algoritmus futási ideje a legjobb és a legrosszabb esetben? Mikor áll elő a legjobb eset?
+ Hány cserét végez legfeljebb a kiválasztó rendezés? Miért lehet ez előnyös?
+ Melyik algoritmus stabil a négy közül (a fenti megvalósítások mellett)?
+ Miért gyorsabb a Shell-rendezés a beszúró rendezésnél, ha az utolsó menete maga is egy beszúró rendezés?
