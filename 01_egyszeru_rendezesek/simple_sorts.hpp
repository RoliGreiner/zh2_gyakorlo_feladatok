#ifndef SIMPLE_SORTS_HPP
#define SIMPLE_SORTS_HPP

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

// ===========================================================================
//  1. gyakorló feladat: Egyszerű rendezések
//
//  Minden függvény HELYBEN rendezi a kapott vektort.
//  Az összehasonlító jelentése: comp(a, b) == true  <=>  a-nak b ELŐTT kell
//  állnia. Alapértelmezés: std::less<T>, azaz növekvő sorrend.
//
//  Nem használható: std::sort, std::stable_sort, std::partial_sort,
//  std::nth_element, std::make_heap / std::sort_heap, std::set, std::multiset.
//
//  A (void)x; sorok csak a "nem használt paraméter" figyelmeztetést nyomják el,
//  a megoldás megírása után nyugodtan törölhetők.
// ===========================================================================

// ---------------------------------------------------------------------------
//  Beszúró rendezés (insertion sort).
//  A rendezésnek STABILNAK kell lennie: az egyenlő elemek egymáshoz viszonyított
//  sorrendje nem változhat meg.
// ---------------------------------------------------------------------------
template <typename T, typename Compare = std::less<T>>
void insertionSort(std::vector<T>& v, Compare comp = Compare()) {
    // TODO
    (void)v;
    (void)comp;
}

// ---------------------------------------------------------------------------
//  Kiválasztó rendezés (selection sort).
//  Minden lépésben a még rendezetlen rész "legkisebb" elemét (comp szerint)
//  a rendezetlen rész elejére cseréli.
// ---------------------------------------------------------------------------
template <typename T, typename Compare = std::less<T>>
void selectionSort(std::vector<T>& v, Compare comp = Compare()) {
    // TODO
    (void)v;
    (void)comp;
}

// ---------------------------------------------------------------------------
//  Buborékrendezés (bubble sort), növekvő sorrendbe (operator< alapján).
//  - Csak szomszédos elemeket cserélhet, és csak akkor, ha a bal oldali
//    szigorúan nagyobb a jobb oldalinál (egyenlő elemeket nem cserél).
//  - Ha egy teljes menetben nem történt csere, AZONNAL álljon meg.
//  - Visszatérési érték: a végrehajtott cserék száma.
// ---------------------------------------------------------------------------
template <typename T>
long long bubbleSort(std::vector<T>& v) {
    // TODO
    (void)v;
    return 0;
}

// ---------------------------------------------------------------------------
//  Shell-rendezés (Shell sort).
//  Csökkenő lépésközökkel (gap) végzett beszúró rendezések sorozata; az utolsó
//  lépésköz 1. A lépésköz-sorozatot szabadon választhatod (pl. n/2, n/4, ...,
//  vagy Knuth-féle 1, 4, 13, 40, ...), de nagy bemenetre a futásnak érezhetően
//  gyorsabbnak kell lennie a sima beszúró rendezésnél.
// ---------------------------------------------------------------------------
template <typename T, typename Compare = std::less<T>>
void shellSort(std::vector<T>& v, Compare comp = Compare()) {
    // TODO
    (void)v;
    (void)comp;
}

#endif // SIMPLE_SORTS_HPP
