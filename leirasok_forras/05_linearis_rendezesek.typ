#import "sablon.typ": *
#show: feladat.with(sorszam: 5, cim: "Lineáris idejű rendezések")

= A feladat áttekintése

Az összehasonlításon alapuló rendezések legrosszabb esetben legalább $Omega(n log n)$ összehasonlítást végeznek. Ha viszont többet tudunk a rendezendő adatokról (például kis egész számok, rögzített számú számjegy vagy egyenletes eloszlás), akkor lineáris idő is elérhető. A feladatban a leszámláló rendezést (counting sort), a számjegyes rendezést (radix sort) és az edényrendezést (bucket sort) kell megírni a `linear_sorts.hpp` fájlban.

= Megvalósítandó függvények

```cpp
std::vector<int> countingSort(const std::vector<int>& v, int maxValue);

template <typename T, typename KeyFn>
std::vector<T> countingSortByKey(const std::vector<T>& v, int maxKey, KeyFn key);

void radixSort(std::vector<std::uint32_t>& v);
void radixSortSigned(std::vector<int>& v);
void bucketSort(std::vector<double>& v);
```

(A nem sablon függvények `inline`-ként szerepelnek, mivel fejlécfájlban vannak.)

== `countingSort` – leszámláló rendezés
A `v` minden eleme a `[0, maxValue]` intervallumba esik. A függvény az elemeket növekvő sorrendben, egy *új* vektorban adja vissza, $O(n + "maxValue")$ időben. Ha valamelyik elem kívül esik az intervallumon, `std::out_of_range` kivételt dob. Például `countingSort({4, 2, 2, 8, 3, 3, 1}, 8)` eredménye `[1, 2, 2, 3, 3, 4, 8]`.

== `countingSortByKey` – stabil leszámláló rendezés kulcs szerint
Tetszőleges típusú elemeket rendez a `key(x)` egész kulcs szerint, ahol a kulcs a `[0, maxKey]` intervallumba esik. Az eredmény *stabil*: az egyenlő kulcsú elemek eredeti sorrendje megmarad. Futási ideje $O(n + "maxKey")$, kulcs az intervallumon kívül esése esetén `std::out_of_range`. Például jegy szerint rendezve:

#align(center)[`(3,Anna) (5,Bela) (3,Cili) (1,Dani)` #h(0.3em) ⟶ #h(0.3em) `(1,Dani) (3,Anna) (3,Cili) (5,Bela)`]

== `radixSort` – számjegyes rendezés
32 bites, előjel nélküli számokat rendez helyben. A *legkisebb helyiértékű* „számjegytől” (LSD) kezdve minden számjegyre egy *stabil* leszámláló rendezést végez. Az alap szabadon választható (pl. 10, 16 vagy 256); 256-os alapnál 4 menet elég.

== `radixSortSigned` – számjegyes rendezés előjeles számokra
Ugyanez `int` típusú, *negatív* számokat is tartalmazó vektorra (a teljes `int` tartományban, `INT_MIN`-t és `INT_MAX`-ot is beleértve).

== `bucketSort` – edényrendezés
A `[0, 1)` intervallumba eső valós számokat rendez helyben. $n$ elem esetén $n$ edényt használ, az `x` elem a $floor(x dot n)$ sorszámú edénybe kerül. Az edényeket *beszúró rendezéssel* rendezi, majd sorban összefűzi. Egyenletes eloszlású bemenetre a várható futási idő $O(n)$. Ha valamelyik elem nem a `[0, 1)` intervallumba esik, `std::out_of_range` kivételt dob.

= Megkötések

- A `std::sort`, `std::stable_sort`, `std::partial_sort`, `std::nth_element`, `std::set`, `std::multiset`, `std::map` és `std::multimap` *nem használható*. Az edények rendezéséhez saját beszúró rendezést kell írni.

#forditas(
  hpp: "linear_sorts.hpp",
  cel: "f05_linearis_rendezesek",
  tesztek: 11,
)

= Gondold végig

- Miért kell a számjegyes rendezés minden menetének stabilnak lennie? Mi romlik el, ha nem az?
- Hogyan lehet az előjeles számokat sorrendtartó módon előjel nélküliekké alakítani (és vissza)? Mire figyelj `INT_MIN` esetén?
- Mi történik az edényrendezésben, ha minden elem ugyanabba az edénybe kerül?
- Hogyan biztosítható, hogy a leszámláló rendezés kimenete stabil legyen?

== Ellenőrző kérdések (elmélet)

+ Miért nem vonatkozik ezekre az algoritmusokra az $Omega(n log n)$ alsó korlát?
+ Mennyi a leszámláló rendezés futási ideje és memóriaigénye? Mikor nem érdemes használni?
+ Mennyi a számjegyes rendezés futási ideje $d$ számjegy és $k$-s alap esetén? Hogyan érdemes az alapot megválasztani?
+ Mennyi az edényrendezés futási ideje a legrosszabb esetben, és mikor áll ez elő?
