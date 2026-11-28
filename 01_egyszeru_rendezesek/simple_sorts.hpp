#ifndef SIMPLE_SORTS_HPP
#define SIMPLE_SORTS_HPP

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>
#include <cmath>
#include <algorithm>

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
    // DONE
    for (size_t i = 1; i < v.size(); ++i) {
        for (size_t j = i; j > 0; --j) {
            if (comp(v[j], v[j - 1])) {
                std::swap(v[j], v[j - 1]);
            } else {
                break;
            }
        }
    }
}

// ---------------------------------------------------------------------------
//  Kiválasztó rendezés (selection sort).
//  Minden lépésben a még rendezetlen rész "legkisebb" elemét (comp szerint)
//  a rendezetlen rész elejére cseréli.
// ---------------------------------------------------------------------------
template <typename T, typename Compare = std::less<T>>
void selectionSort(std::vector<T>& v, Compare comp = Compare()) {
    // DONE
    for (size_t i = 0; i < v.size(); ++i) {
        size_t min_index = i;
        for (size_t j = i; j < v.size(); ++j) {
            if (comp(v[j], v[min_index]))
                min_index = j;
        }
        std::swap(v[i], v[min_index]);
    }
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
    // DONE
    long long number_of_swap = 0;
    size_t n = v.size();
    bool swapped = true;

    while (swapped) {
        swapped = false;
        for (size_t i = 0; i + 1 < n; ++i) {
            if (v[i + 1] < v[i]) {
                std::swap(v[i] , v[i + 1]);
                swapped = true;
                ++number_of_swap;
            }
        }
        --n;
    }

    return number_of_swap;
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
    // DONE
    std::vector<size_t> gaps;
    for (int i = 1; 0.839531 * std::pow(2.31842, i) <= v.size(); ++i) {
        gaps.push_back(0.839531 * std::pow(2.31842, i));
    }
    std::reverse(gaps.begin(), gaps.end());


    for (size_t gap : gaps) {
        for (size_t i = gap; i < v.size(); ++i) {
            T temp = v[i];
            size_t j = i;
            for (; (j >= gap) && comp(temp, v[j - gap]); j -= gap) {
                v[j] = v[j - gap];
            }
            v[j] = temp;
        }
    }
}

#endif // SIMPLE_SORTS_HPP
