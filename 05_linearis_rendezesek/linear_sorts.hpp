#ifndef LINEAR_SORTS_HPP
#define LINEAR_SORTS_HPP

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

// ===========================================================================
//  5. gyakorló feladat: Összehasonlítás nélküli (lineáris idejű) rendezések
//
//  Nem használható: std::sort, std::stable_sort, std::partial_sort,
//  std::nth_element, std::set, std::multiset, std::map, std::multimap.
//  (A bucketSort edényeinek rendezéséhez saját beszúró rendezést írj.)
//  Saját segédfüggvényeket nyugodtan írhatsz ebbe a fájlba.
//
//  A (void)x; sorok csak a "nem használt paraméter" figyelmeztetést nyomják el,
//  a megoldás megírása után nyugodtan törölhetők.
// ===========================================================================

// ---------------------------------------------------------------------------
//  Leszámláló rendezés (counting sort).
//  A v minden eleme a [0, maxValue] intervallumba esik (maxValue >= 0).
//  Visszatérési érték: v elemei növekvő sorrendben, egy új vektorban.
//  Futási idő: O(n + maxValue).
//  Ha valamelyik elem kívül esik az intervallumon: std::out_of_range kivétel.
// ---------------------------------------------------------------------------
inline std::vector<int> countingSort(const std::vector<int>& v, int maxValue) {
    // TODO
    (void)v;
    (void)maxValue;
    return {};
}

// ---------------------------------------------------------------------------
//  STABIL leszámláló rendezés kulcs szerint.
//  key(x) egy int a [0, maxKey] intervallumból; az eredmény a key(x) értékek
//  szerint növekvő, az egyenlő kulcsú elemek eredeti sorrendje megmarad.
//  Futási idő: O(n + maxKey).
//  Ha valamelyik kulcs kívül esik az intervallumon: std::out_of_range kivétel.
// ---------------------------------------------------------------------------
template <typename T, typename KeyFn>
std::vector<T> countingSortByKey(const std::vector<T>& v, int maxKey, KeyFn key) {
    // TODO
    (void)v;
    (void)maxKey;
    (void)key;
    return {};
}

// ---------------------------------------------------------------------------
//  Számjegyes rendezés (LSD radix sort) 32 bites előjel nélküli számokra.
//  A legkisebb helyiértékű "számjegytől" haladva minden számjegyre egy STABIL
//  leszámláló rendezést végez. Az alapot szabadon választhatod (pl. 10, 16
//  vagy 256). Helyben rendez (a végeredmény v-be kerüljön).
// ---------------------------------------------------------------------------
inline void radixSort(std::vector<std::uint32_t>& v) {
    // TODO
    (void)v;
}

// ---------------------------------------------------------------------------
//  Számjegyes rendezés előjeles int-ekre (negatív számokkal is működik!).
//  Tipp: gondold végig, hogyan lehet az int-eket sorrendtartó módon
//  előjel nélküli számokra képezni (és vissza).
// ---------------------------------------------------------------------------
inline void radixSortSigned(std::vector<int>& v) {
    // TODO
    (void)v;
}

// ---------------------------------------------------------------------------
//  Edényrendezés (bucket sort) a [0, 1) intervallumba eső valós számokra.
//  n elem esetén n darab edényt használj; az x elem a floor(x * n). edénybe
//  kerül. Az edényeket beszúró rendezéssel rendezd, majd fűzd össze őket.
//  Egyenletes eloszlású bemenetre a várható futási idő O(n).
//  Ha valamelyik elem nem a [0, 1) intervallumba esik: std::out_of_range.
// ---------------------------------------------------------------------------
inline void bucketSort(std::vector<double>& v) {
    // TODO
    (void)v;
}

#endif // LINEAR_SORTS_HPP
