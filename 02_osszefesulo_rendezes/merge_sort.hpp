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
    // DONE
    std::vector<T> result;
    size_t a_index = 0;
    size_t b_index = 0;

    while (a_index < a.size() || b_index < b.size()) {
        if (a_index < a.size() && b_index < b.size()) {
            if (comp(b[b_index], a[a_index])) {
                result.push_back(b[b_index++]);
            } else {
                result.push_back(a[a_index++]);
            }
        } else if (a_index < a.size()) {
            result.push_back(a[a_index++]);
        } else {
            result.push_back(b[b_index++]);
        }
    }

    return result;
}

// ---------------------------------------------------------------------------
//  Felülről lefelé haladó (rekurzív) összefésülő rendezés, helyben.
//  Stabil, futási ideje O(n log n).
// ---------------------------------------------------------------------------
template <typename T, typename Compare = std::less<T>>
void mergeSort(std::vector<T>& v, Compare comp = Compare()) {
    // DONE
    if (v.size() < 2)
        return;

    size_t mid = v.size() / 2;
    std::vector<T> left(v.begin(), v.begin() + mid);
    std::vector<T> right(v.begin() + mid, v.end());

    mergeSort(left, comp);
    mergeSort(right, comp);

    v = mergeSorted(left, right, comp);
}

// ---------------------------------------------------------------------------
//  Alulról felfelé haladó (iteratív, REKURZIÓ NÉLKÜLI) összefésülő rendezés.
//  Először az 1 hosszú, majd a 2, 4, 8, ... hosszú szomszédos rendezett
//  szakaszokat fésüli össze, amíg az egész vektor rendezett nem lesz.
//  Stabil, futási ideje O(n log n).
// ---------------------------------------------------------------------------
template <typename T, typename Compare = std::less<T>>
void bottomUpMergeSort(std::vector<T>& v, Compare comp = Compare()) {
    // DONE
    const size_t n = v.size();
    if (n < 2)
        return;

    for (size_t width = 1; width < n; width *= 2) {
        for (size_t start = 0; start < n; start += 2 * width) {
            size_t mid = std::min(start + width, n);
            size_t end = std::min(start + 2 * width, n);

            if (mid < end) {
                std::vector<T> left(v.begin() + start, v.begin() + mid);
                std::vector<T> right(v.begin() + mid, v.begin() + end);
                std::vector<T> merged = mergeSorted(left, right, comp);

                for (size_t k = 0; k < merged.size(); ++k) {
                    v[start + k] = merged[k];
                }
            }
        }
    }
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
    // I'm not writing allat
    static_cast<void>(v);
    return 0;
}

#endif // MERGE_SORT_HPP
