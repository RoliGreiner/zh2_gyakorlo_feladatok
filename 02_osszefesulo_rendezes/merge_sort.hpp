#ifndef MERGE_SORT_HPP
#define MERGE_SORT_HPP

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

// ===========================================================================
//  2. gyakorló feladat: Összefésülő rendezés (merge sort) és alkalmazásai
//
//  Az összehasonlító jelentése: comp(a, b) == true  <=>  a-nak b ELŐTT kell
//  állnia. Alapértelmezés: std::less<T>, azaz növekvő sorrend.
//
//  Nem használható: std::sort, std::stable_sort, std::merge, std::inplace_merge,
//  std::partial_sort, std::nth_element, std::set, std::multiset.
//  Saját segédfüggvényeket nyugodtan írhatsz ebbe a fájlba.
//
//  A (void)x; sorok csak a "nem használt paraméter" figyelmeztetést nyomják el,
//  a megoldás megírása után nyugodtan törölhetők.
// ===========================================================================

// ---------------------------------------------------------------------------
//  Két (comp szerint) rendezett vektor összefésülése egy új, rendezett vektorba.
//  STABIL: ha egy a-beli és egy b-beli elem egyenlő, az a-beli kerüljön előre.
//  Futási idő: O(|a| + |b|).
// ---------------------------------------------------------------------------
template <typename T, typename Compare = std::less<T>>
std::vector<T> mergeSorted(const std::vector<T>& a, const std::vector<T>& b,
                           Compare comp = Compare()) {
    // TODO
    (void)a;
    (void)b;
    (void)comp;
    return {};
}

// ---------------------------------------------------------------------------
//  Felülről lefelé haladó (rekurzív) összefésülő rendezés, helyben.
//  Stabil, futási ideje O(n log n).
// ---------------------------------------------------------------------------
template <typename T, typename Compare = std::less<T>>
void mergeSort(std::vector<T>& v, Compare comp = Compare()) {
    // TODO
    (void)v;
    (void)comp;
}

// ---------------------------------------------------------------------------
//  Alulról felfelé haladó (iteratív, REKURZIÓ NÉLKÜLI) összefésülő rendezés.
//  Először az 1 hosszú, majd a 2, 4, 8, ... hosszú szomszédos rendezett
//  szakaszokat fésüli össze, amíg az egész vektor rendezett nem lesz.
//  Stabil, futási ideje O(n log n).
// ---------------------------------------------------------------------------
template <typename T, typename Compare = std::less<T>>
void bottomUpMergeSort(std::vector<T>& v, Compare comp = Compare()) {
    // TODO
    (void)v;
    (void)comp;
}

// ---------------------------------------------------------------------------
//  Inverziók száma: azon (i, j) indexpárok száma, ahol i < j és v[j] < v[i].
//  (Egyenlő elemek nem alkotnak inverziót.)
//  Futási idő: O(n log n) -- az összefésülő rendezésre építve.
//  A bemeneti vektor nem változhat meg.
// ---------------------------------------------------------------------------
template <typename T>
long long countInversions(const std::vector<T>& v) {
    // TODO
    (void)v;
    return 0;
}

#endif // MERGE_SORT_HPP
