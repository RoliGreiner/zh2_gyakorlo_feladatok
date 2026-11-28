#import "sablon.typ": *
#show: feladat.with(sorszam: 4, cim: "Kupac és kupacrendezés")

= A feladat áttekintése

A bináris kupac (heap) egy tömbben tárolt, majdnem teljes bináris fa, amelyben minden elem prioritása legalább akkora, mint a gyerekeié. A feladatban a kupac alapműveleteit, a kupacrendezést (heapsort), egy általános prioritási sort (`Heap` osztály) és egy erre épülő algoritmust kell megírni a `heap.hpp` fájlban.

A kupacot `std::vector`-ban, *0-tól indexelve* tároljuk: az `i` indexű elem gyerekei a `2i+1` és a `2i+2` indexűek, szülője az `(i-1)/2` indexű. *Maximum-kupacban* minden elem legalább akkora, mint a gyerekei (`operator<` szerint), így a legnagyobb elem a 0. helyen áll.

= Megvalósítandó függvények

```cpp
template <typename T> void siftDown(std::vector<T>& v, std::size_t i, std::size_t n);
template <typename T> void buildMaxHeap(std::vector<T>& v);
template <typename T> void heapSort(std::vector<T>& v);
template <typename T, typename Compare = std::less<T>> class Heap;
template <typename T>
std::vector<T> kLargest(const std::vector<T>& v, std::size_t k);
```

== `siftDown` – süllyesztés
Maximum-kupacban süllyeszti a `v[i]` elemet. Csak a `v[0..n-1]` rész számít kupacnak (`n <= v.size()`), az `n`-től kezdődő elemekhez nem nyúlhat. Feltételezzük, hogy `i` két részfája már kupac. Az elemet addig cseréli a *nagyobbik* gyerekével, amíg az nagyobb nála. Például `[1, 9, 8, 5, 6, 7, 3]` esetén `siftDown(v, 0, 7)` eredménye `[9, 6, 8, 5, 1, 7, 3]`.

== `buildMaxHeap` – kupacépítés
Helyben maximum-kupaccá alakítja a vektort *$O(n)$ időben*, vagyis alulról felfelé haladó süllyesztésekkel, nem pedig egyesével történő beszúrásokkal. A teszt megszámolja az összehasonlításokat: egy 65 535 elemű, növekvő sorrendű bemenetre legfeljebb $4n$ összehasonlítás megengedett.

== `heapSort` – kupacrendezés
Helyben, növekvő sorrendbe rendez, $O(n log n)$ időben és $O(1)$ extra memóriával (segédvektor nélkül).

== `Heap<T, Compare>` – prioritási sor
A `comp(a, b) == true` jelentése itt: *`a` kisebb prioritású, mint `b`*. Így `Heap<int>` maximum-kupac (a `top` a legnagyobb), `Heap<int, std::greater<int>>` pedig minimum-kupac (a `top` a legkisebb).

#[
#show table: set block(breakable: true)
#table(
  columns: (auto, 1fr),
  [Tagfüggvény], [Leírás],
  [`Heap()`], [Üres kupac.],
  [`Heap(const std::vector<T>&)`], [Kupac építése a megadott elemekből $O(n)$ időben.],
  [`void push(const T&)`], [Új elem beszúrása, $O(log n)$.],
  [`const T& top() const`], [A legnagyobb prioritású elem; üres kupac esetén `std::out_of_range`.],
  [`void pop()`], [A legnagyobb prioritású elem törlése, $O(log n)$; üres kupac esetén `std::out_of_range`.],
  [`size()`, `empty()`], [Elemszám, illetve üres-e.],
  [`data()`], [A belső tömb (kész; a tesztek ezen keresztül ellenőrzik a kupac-tulajdonságot).],
)
]

== `kLargest` – a $k$ legnagyobb elem
A vektor $k$ legnagyobb elemét adja vissza *csökkenő* sorrendben, $O(n log k)$ időben (tehát nem az egész vektor rendezésével). Ha $k$ legalább akkora, mint az elemszám, az összes elemet visszaadja csökkenő sorrendben. Például `[3, 1, 5, 12, 2, 11]` és $k = 3$ esetén az eredmény `[12, 11, 5]`. Tipp: legfeljebb $k$ elemű *minimum*-kupac.

= Megkötések

- A `std::sort`, `std::stable_sort`, `std::make_heap`, `std::push_heap`, `std::pop_heap`, `std::sort_heap`, `std::priority_queue`, `std::set` és `std::multiset` *nem használható*.

#forditas(
  hpp: "heap.hpp",
  cel: "f04_kupacrendezes",
  tesztek: 14,
)

= Gondold végig

- Mi a teendő, ha egy elemnek csak bal gyereke van?
- A `std::size_t` előjel nélküli: hogyan lehet biztonságosan visszafelé haladni az indexekkel a kupacépítéskor?
- Miért elég a kupacépítést az utolsó belső csúcstól kezdeni, és melyik az utolsó belső csúcs?
- A `kLargest` miért minimum-kupacot használ, ha a legnagyobb elemeket keressük?

== Ellenőrző kérdések (elmélet)

+ Miért $O(n)$ a kupacépítés, ha egy süllyesztés $O(log n)$ ideig tarthat?
+ Mennyi a kupacrendezés futási ideje a legjobb és a legrosszabb esetben? Stabil-e?
+ Hogyan módosulnak a gyerek- és szülőindexek képletei 1-től indexelt tömb esetén?
+ Mennyi a magassága egy $n$ elemű bináris kupacnak?
