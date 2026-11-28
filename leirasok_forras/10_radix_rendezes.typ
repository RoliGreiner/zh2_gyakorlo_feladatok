#import "sablon.typ": *
#show: feladat.with(sorszam: 10, cim: "Számjegyes rendezés (radix sort)")

= A feladat áttekintése

A számjegyes rendezés (radix sort) a kulcsokat „számjegyekre” bontja, és számjegyenként egy-egy *stabil* rendezést (jellemzően leszámláló rendezést) végez. Az *LSD* (least significant digit) változat a legkisebb helyiértékű jeggyel kezd, az *MSD* (most significant digit) változat a legnagyobbal. Ez utóbbi rekurzívan, „vödrönként” halad tovább. Ha $d$ számjegy van és egy jegy $k$-féle lehet, az LSD rendezés futási ideje $O(d(n + k))$.

A feladatban számokra és sztringekre kell számjegyes rendezést írni, valamint több kulcs szerinti rendezést dátumokra. A függvények a `radix_sort.hpp` fájlban vannak, és mind *helyben* rendeznek.

= Megvalósítandó függvények

```cpp
int  radixSortBase(std::vector<std::uint32_t>& v, std::uint32_t base);
void lsdSortStrings(std::vector<std::string>& v);
void msdSortStrings(std::vector<std::string>& v);
void sortDates(std::vector<Date>& v);   // struct Date { int year, month, day, id; };
```

== `radixSortBase` – LSD rendezés tetszőleges alapban
32 bites előjel nélküli számokat rendez `base` alapú számrendszerbeli jegyeik szerint, ahol `2 <= base <= 65536` (különben `std::invalid_argument`). Az `x` szám `i`-edik jegye ($i = 0$ a legkisebb helyiérték): $floor(x \/ "base"^i) mod "base"$. Minden menet egy stabil leszámláló rendezés, $O(n + "base")$ időben. Pontosan annyi menetet végezzen, ahány jegyű a *legnagyobb* elem az adott alapban (a 0 egyjegyű), és a menetek számát adja vissza (üres vektorra 0-t).

#align(center)[`[170, 45, 75, 90, 802, 24, 2, 66]`: 10-es alapban 3, 2-esben 10, 16-osban 3, 1000-esben 1 menet.]

#megjegyzes(cim: "Figyelem")[A legnagyobb 32 bites szám ($2^32 - 1$) 10-es alapban 10 jegyű. A $"base"^i$ hatvány kiszámításakor ügyelj a túlcsordulásra! Egy túlcsorduló 32 bites hatvány akár 0 is lehet, és a nullával osztás az egész tesztprogramot leállítja („Floating point exception”).]

== `lsdSortStrings` – azonos hosszúságú sztringek
Az *utolsó* karaktertől az elsőig haladva minden pozícióra egy stabil leszámláló rendezést végez. A karakterek 256-félék lehetnek (`unsigned char`-ként kezelve). Ha nem minden sztring egyforma hosszú, `std::invalid_argument` kivételt dob. Tipikus alkalmazás például a rendszámok rendezése: `KLM-123`, `ABC-999`, … .

== `msdSortStrings` – tetszőleges hosszúságú sztringek
Lexikografikus sorrendbe rendez, ugyanúgy, mint a `std::string` `operator<` művelete: egy sztring a vele kezdődő hosszabb sztringek előtt áll (pl. `"" < "a" < "ab" < "abc" < "b"`). Az első karakter szerint vödrökbe osztja a sztringeket, majd minden vödröt rekurzívan a következő karakter szerint rendez tovább. Egy 100 000 sztringből álló bemenetet 2 s alatt kell rendeznie.

== `sortDates` – rendezés több kulcs szerint
Dátumokat rendez időrendbe *mezőnként egy-egy stabil leszámláló rendezéssel* (összesen $O(n)$ idő). Érvényes mezők: `1900 <= year <= 2099`, `1 <= month <= 12`, `1 <= day <= 31` (azt nem kell ellenőrizni, hogy a nap létezik-e az adott hónapban). Érvénytelen mező esetén `std::out_of_range` kivételt dob. A rendezés *stabil*: azonos dátumoknál az `id`-k eredeti sorrendje megmarad.

= Megkötések

- A `std::sort`, `std::stable_sort`, `std::partial_sort`, `std::nth_element`, `std::set`, `std::multiset`, `std::map` és `std::multimap` *nem használható*.

#forditas(
  hpp: "radix_sort.hpp",
  cel: "f10_radix_rendezes",
  tesztek: 16,
  extra: [Az időmérő tesztek korlátai bőkezűek, egy helyes megoldás Debug módban is a korlát töredéke alatt fut.],
)

= Gondold végig

- Miért kell minden menetnek stabilnak lennie? Mi romlana el, ha nem az?
- `sortDates`: milyen sorrendben kell a mezők szerint rendezni, és miért?
- MSD: hová kerülnek azok a sztringek, amelyek az adott pozíció előtt véget érnek?
- MSD: hogyan kerülhető el, hogy minden rekurzív hívás új segédvektort foglaljon?

== Ellenőrző kérdések (elmélet)

+ Mennyi az LSD rendezés futási ideje $d$ jegy és $k$-s alap esetén? Hogyan érdemes megválasztani az alapot $n$ darab $b$ bites szám rendezésekor?
+ Miért nem használható az LSD változat közvetlenül eltérő hosszúságú sztringekre?
+ Milyen előnye és hátránya van az MSD változatnak az LSD-hez képest?
+ Mekkora a számjegyes rendezés memóriaigénye? Helyben rendez-e?
