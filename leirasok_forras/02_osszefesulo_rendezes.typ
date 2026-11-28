#import "sablon.typ": *
#show: feladat.with(sorszam: 2, cim: "Összefésülő rendezés")

= A feladat áttekintése

Az összefésülő rendezés (merge sort) az „oszd meg és uralkodj” elvre épül: a sorozatot két (közel) egyenlő részre bontja, a részeket rendezi, majd a két rendezett részt *összefésüli*. A feladatban az összefésülést, a rekurzív és az iteratív (alulról felfelé haladó) változatot, valamint egy erre épülő algoritmust, az *inverziók megszámlálását* kell megírni a `merge_sort.hpp` fájlban.

Az összehasonlító objektum (`comp`) jelentése ugyanaz, mint az 1. feladatban: `comp(a, b) == true` pontosan akkor, ha `a`-nak `b` *előtt* kell állnia (alapértelmezés: `std::less<T>`, azaz növekvő sorrend).

= Megvalósítandó függvények

```cpp
template <typename T, typename Compare = std::less<T>>
std::vector<T> mergeSorted(const std::vector<T>& a, const std::vector<T>& b,
                           Compare comp = Compare());

template <typename T, typename Compare = std::less<T>>
void mergeSort(std::vector<T>& v, Compare comp = Compare());

template <typename T, typename Compare = std::less<T>>
void bottomUpMergeSort(std::vector<T>& v, Compare comp = Compare());

template <typename T>
long long countInversions(const std::vector<T>& v);
```

== `mergeSorted` – két rendezett sorozat összefésülése
Két, a `comp` szerint rendezett vektorból egy új, rendezett vektort állít elő $O(|a| + |b|)$ időben. *Stabil:* ha egy `a`-beli és egy `b`-beli elem egyenlő, az `a`-beli kerül előre. Például `[1, 3, 5, 7]` és `[2, 4, 6]` összefésülése `[1, 2, 3, 4, 5, 6, 7]`.

== `mergeSort` – rekurzív (felülről lefelé haladó) változat
Helyben rendezi a vektort. Stabil, futási ideje $O(n log n)$. Egy 200 000 elemű vektort 1,5 s alatt kell rendeznie.

== `bottomUpMergeSort` – iteratív (alulról felfelé haladó) változat
*Rekurzió nélkül* rendez: először a szomszédos 1 hosszú szakaszokat fésüli össze 2 hosszúakká, majd a 2 hosszúakat 4 hosszúakká, és így tovább, amíg a teljes vektor rendezett nem lesz. Az elemszám nem feltétlenül 2-hatvány, ilyenkor az utolsó szakasz rövidebb. Stabil, futási ideje $O(n log n)$.

== `countInversions` – inverziók száma
Inverziónak nevezzük azokat az `(i, j)` indexpárokat, amelyekre `i < j` és `v[j] < v[i]` (az egyenlő elemek nem alkotnak inverziót). A függvény az összefésülő rendezésre építve $O(n log n)$ időben számolja meg az inverziókat; a bemeneti vektor *nem változhat meg*.

#align(center)[`[2, 4, 1, 3, 5]` inverziói: `(2,1)`, `(4,1)`, `(4,3)`  #h(0.4em) ⟶ #h(0.4em) 3]

Egy $n$ elemű vektorban legfeljebb $n(n-1)\/2$ inverzió lehet, ez $n = 70 thin 000$ esetén már nem fér el egy `int`-ben.

= Megkötések

- A `std::sort`, `std::stable_sort`, `std::merge`, `std::inplace_merge`, `std::partial_sort`, `std::nth_element`, `std::set` és `std::multiset` *nem használható*.
- Az összefésüléshez nyugodtan használhatsz segédvektort.

#forditas(
  hpp: "merge_sort.hpp",
  cel: "f02_osszefesulo_rendezes",
  tesztek: 12,
  extra: [Az időmérő tesztek (`MEASURE`) korlátai bőkezűek, egy helyes $O(n log n)$ megoldás Debug módban is a korlát töredéke alatt fut. A négyzetes megoldás `TIMEOUT` üzenettel elbukik.],
)

= Gondold végig

- Mi történik, ha az egyik bemeneti sorozat üres, vagy ha az egyik hamarabb elfogy?
- Melyik összehasonlításon múlik az összefésülés stabilitása?
- Hogyan kezeled az iteratív változatban a vektor végén maradó, rövidebb (vagy párosítatlan) szakaszt?
- Elég-e egy segédvektort egyszer lefoglalni, vagy minden összefésülésnél újat kell létrehozni?

== Ellenőrző kérdések (elmélet)

+ Írd fel az összefésülő rendezés futási idejére vonatkozó rekurziót, és oldd meg!
+ Mennyi extra memóriát használ a tömbös megvalósítás? Miért nem kell extra memória láncolt lista rendezésekor?
+ Mennyi a futási idő a legjobb és a legrosszabb esetben? Függ-e a bemenet rendezettségétől?
+ Mi az inverziók számának kapcsolata a beszúró rendezés futási idejével?
