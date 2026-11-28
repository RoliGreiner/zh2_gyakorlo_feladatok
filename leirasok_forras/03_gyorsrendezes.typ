#import "sablon.typ": *
#show: feladat.with(sorszam: 3, cim: "Gyorsrendezés")

= A feladat áttekintése

A gyorsrendezés (quicksort) egy vezérelem (pivot) kiválasztása után *felosztja* a sorozatot a pivotnál kisebb és nagyobb elemekre, majd a két részt rekurzívan rendezi. A feladatban a felosztás két változatát, magát a gyorsrendezést, valamint egy erre épülő algoritmust, a *gyorskiválasztást* (quickselect) kell megírni a `quick_sort.hpp` fájlban.

Az elemek összehasonlítására az `operator<` (és szükség esetén az `operator==`) használható. Az intervallumok *zártak*: `[lo, hi]` esetén `v[lo]` és `v[hi]` is beletartozik.

= Megvalósítandó függvények

```cpp
template <typename T>
int partition(std::vector<T>& v, int lo, int hi);

template <typename T>
std::pair<int, int> threeWayPartition(std::vector<T>& v, int lo, int hi);

template <typename T>
void quickSort(std::vector<T>& v);

template <typename T>
T quickSelect(std::vector<T> v, std::size_t k);
```

== `partition` – felosztás
A pivot a `v[hi]` *eredeti* értéke. A függvény átrendezi a `v[lo..hi]` szakaszt, és visszaad egy `p` indexet (`lo <= p <= hi`), amelyre a felosztás után:
- `v[p]` a pivot,
- `v[lo..p-1]` minden eleme legfeljebb akkora, mint a pivot,
- `v[p+1..hi]` minden eleme legalább akkora, mint a pivot.

Az intervallumon kívüli elemek nem változhatnak. Például `[3, 8, 2, 5, 1, 4, 7, 6]` (pivot: 6) felosztása után `p = 5`, egy lehetséges eredmény: `[3, 2, 5, 1, 4, 6, 8, 7]`.

== `threeWayPartition` – háromutas felosztás („holland zászló”)
A pivot ismét a `v[hi]` eredeti értéke. A szakaszt három részre osztja, és az `{lt, gt}` párt adja vissza:

#align(center)[`v[lo..lt-1]` #h(0.3em) $<$ pivot, #h(1.2em) `v[lt..gt]` #h(0.3em) $=$ pivot, #h(1.2em) `v[gt+1..hi]` #h(0.3em) $>$ pivot.]

Például `[4, 9, 4, 1, 4, 7, 2, 4]` (pivot: 4) esetén az eredmény `{2, 5}`, egy lehetséges elrendezés: `[1, 2, 4, 4, 4, 4, 9, 7]`.

== `quickSort` – gyorsrendezés
Helyben, növekvő sorrendbe rendez, átlagosan $O(n log n)$ időben. A pivot választása legyen olyan, hogy *már rendezett*, *fordítottan rendezett* és *sok egyenlő elemet tartalmazó* bemenetre se fusson négyzetes ideig. A tesztek ilyen, 20 000–50 000 elemű bemeneteket egyenként 100 ms-os időkorláttal futtatnak.

#megjegyzes(cim: "Figyelem")[Rendezett bemenetre a naiv változat (mindig az utolsó elem a pivot) nemcsak négyzetes idejű, hanem a rekurzió mélysége is $n$ lesz. Ez nagy $n$ esetén veremtúlcsorduláshoz, vagyis a teljes tesztprogram összeomlásához vezethet.]

== `quickSelect` – gyorskiválasztás
Visszaadja a `k`-adik legkisebb elemet (`k` 0-tól indexelve), vagyis azt az értéket, amely a rendezett vektorban a `k`-adik helyen állna. Teljes rendezés nélkül, a felosztás ismételt alkalmazásával dolgozzon, átlagosan $O(n)$ időben. Ha `k >= v.size()`, dobjon `std::out_of_range` kivételt. Például `[7, 10, 4, 3, 20, 15]` esetén `k = 2` mellett az eredmény 7.

= Megkötések

- A `std::sort`, `std::stable_sort`, `std::partition`, `std::nth_element`, `std::partial_sort`, `std::set` és `std::multiset` *nem használható*.
- Véletlenszám-generáláshoz használható a `<random>` (pl. `std::mt19937`).

#forditas(
  hpp: "quick_sort.hpp",
  cel: "f03_gyorsrendezes",
  tesztek: 14,
  extra: [Az időmérő tesztek (`MEASURE`) korlátai bőkezűek, egy jó megoldás Debug módban is a korlát töredéke alatt fut.],
)

= Gondold végig

- Mi történik egyelemű intervallum esetén, illetve ha a pivot a legkisebb vagy a legnagyobb elem?
- Hogyan lehet a felosztáshoz tetszőleges elemet pivotnak választani, ha a `partition` mindig a `v[hi]`-t használja?
- Miért lesz csupa egyforma elemre négyzetes a sima kétutas felosztás, és hogyan segít ezen a háromutas?
- Melyik részre érdemes rekurzívan hívni, hogy a rekurzió mélysége $O(log n)$ maradjon?

== Ellenőrző kérdések (elmélet)

+ Mennyi a gyorsrendezés futási ideje a legjobb, az átlagos és a legrosszabb esetben? Milyen bemenetek okozzák ezeket?
+ Stabil-e a gyorsrendezés? Mennyi extra memóriát használ?
+ Miért $O(n)$ a gyorskiválasztás várható futási ideje, ha a gyorsrendezésé $O(n log n)$?
+ Hasonlítsd össze a gyorsrendezést az összefésülő rendezéssel és a kupacrendezéssel!
