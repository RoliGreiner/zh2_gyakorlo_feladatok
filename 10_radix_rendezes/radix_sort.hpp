#ifndef RADIX_SORT_HPP
#define RADIX_SORT_HPP

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// ===========================================================================
//  10. gyakorló feladat: Számjegyes rendezés (radix sort)
//
//  Minden függvény HELYBEN rendez (a végeredmény a kapott vektorba kerüljön).
//  Nem használható: std::sort, std::stable_sort, std::partial_sort,
//  std::nth_element, std::set, std::multiset, std::map, std::multimap.
//  Saját segédfüggvényeket nyugodtan írhatsz ebbe a fájlba.
//
//  A (void)x; sorok csak a "nem használt paraméter" figyelmeztetést nyomják el,
//  a megoldás megírása után nyugodtan törölhetők.
// ===========================================================================

// ---------------------------------------------------------------------------
//  LSD számjegyes rendezés tetszőleges alapú számrendszerben.
//  - 2 <= base <= 65536, különben std::invalid_argument kivétel.
//  - Az x szám i. számjegye (i = 0 a legkisebb helyiérték):  (x / base^i) % base.
//  - Minden menet egy STABIL leszámláló rendezés az adott számjegy szerint,
//    O(n + base) időben.
//  - Pontosan annyi menetet végezzen, ahány jegyű a legnagyobb elem a base
//    alapú számrendszerben (a 0 egyjegyű szám).
//  Visszatérési érték: a menetek száma (üres vektorra 0).
// ---------------------------------------------------------------------------
inline int radixSortBase(std::vector<std::uint32_t>& v, std::uint32_t base) {
    // TODO
    (void)v;
    (void)base;
    return -1;
}

// ---------------------------------------------------------------------------
//  AZONOS HOSSZÚSÁGÚ sztringek LSD rendezése: az utolsó karaktertől az elsőig
//  haladva minden pozícióra egy stabil leszámláló rendezés (256 lehetséges
//  "számjegy", a karaktert unsigned char-ként kezelve).
//  Ha nem minden sztring egyforma hosszú: std::invalid_argument kivétel.
// ---------------------------------------------------------------------------
inline void lsdSortStrings(std::vector<std::string>& v) {
    // TODO
    (void)v;
}

// ---------------------------------------------------------------------------
//  MSD számjegyes rendezés TETSZŐLEGES HOSSZÚSÁGÚ sztringekre.
//  Az eredmény lexikografikus sorrend (ugyanaz, mint std::string operator<-je
//  szerint): egy sztring előbb áll, mint a vele kezdődő hosszabb sztringek.
//  Az első karakter szerint vödrökbe osztja a sztringeket, majd minden vödröt
//  rekurzívan a következő karakter szerint rendez tovább.
// ---------------------------------------------------------------------------
inline void msdSortStrings(std::vector<std::string>& v) {
    // TODO
    (void)v;
}

// ---------------------------------------------------------------------------
//  Rendezés több kulcs szerint: dátumok időrendbe rendezése.
//  Érvényes mezők: 1900 <= year <= 2099, 1 <= month <= 12, 1 <= day <= 31
//  (azt nem kell ellenőrizni, hogy a nap létezik-e az adott hónapban).
//  Érvénytelen mező esetén std::out_of_range kivétel.
//  A rendezés legyen STABIL (azonos dátumoknál az id-k eredeti sorrendje
//  maradjon meg), és O(n) idejű: mezőnként egy-egy stabil leszámláló rendezés.
// ---------------------------------------------------------------------------
struct Date {
    int year;
    int month;
    int day;
    int id;  // azonosító, a stabilitás ellenőrzéséhez
};

inline void sortDates(std::vector<Date>& v) {
    // TODO
    (void)v;
}

#endif // RADIX_SORT_HPP
