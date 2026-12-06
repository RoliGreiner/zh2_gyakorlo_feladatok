#ifndef QUICK_SORT_HPP
#define QUICK_SORT_HPP

#include <cstddef>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

// ===========================================================================
//  3. gyakorló feladat: Gyorsrendezés (quicksort) és alkalmazásai
//
//  Az elemek összehasonlítására az operator< (és szükség esetén ==) használható.
//  Az intervallumok ZÁRTAK: [lo, hi], azaz v[lo] és v[hi] is beletartozik.
//
//  Nem használható: std::sort, std::stable_sort, std::partition,
//  std::nth_element, std::partial_sort, std::set, std::multiset.
//  Saját segédfüggvényeket nyugodtan írhatsz ebbe a fájlba.
//
//  A (void)x; sorok csak a "nem használt paraméter" figyelmeztetést nyomják el,
//  a megoldás megírása után nyugodtan törölhetők.
// ===========================================================================

// ---------------------------------------------------------------------------
//  Felosztás (partition) a v[lo..hi] intervallumon, 0 <= lo <= hi < v.size().
//  A vezérelem (pivot) a v[hi] EREDETI értéke.
//  Visszatérési érték: p (lo <= p <= hi), amelyre a felosztás után
//    - v[p] == pivot,
//    - v[lo..p-1] minden eleme <= pivot,
//    - v[p+1..hi] minden eleme >= pivot.
//  Az intervallumon kívüli elemek nem változhatnak.
// ---------------------------------------------------------------------------
template <typename T>
int partition(std::vector<T>& v, int lo, int hi) {
    // DONE
    const T pivot = v[hi];

    int i = lo - 1;
    for (int j = lo; j < hi; ++j) {
        if (v[j] < pivot) {
            ++i;
            std::swap(v[i], v[j]);
        }
    }

    std::swap(v[++i], v[hi]);

    return i;
}

// ---------------------------------------------------------------------------
//  Háromutas felosztás ("holland zászló") a v[lo..hi] intervallumon.
//  A vezérelem (pivot) a v[hi] EREDETI értéke.
//  Visszatérési érték: {lt, gt}, amelyre a felosztás után
//    - v[lo..lt-1]  minden eleme  <  pivot,
//    - v[lt..gt]    minden eleme  == pivot,
//    - v[gt+1..hi]  minden eleme  >  pivot.
//  Az intervallumon kívüli elemek nem változhatnak.
// ---------------------------------------------------------------------------
template <typename T>
std::pair<int, int> threeWayPartition(std::vector<T>& v, int lo, int hi) {
    // DONE
    const T pivot = v[hi];
    int lt = lo;
    int i = lo;
    int gt = hi;

    while (i <= gt) {
        if (v[i] < pivot) {
            std::swap(v[lt], v[i]);
            ++lt;
            ++i;
        } else if (pivot < v[i]) {
            std::swap(v[i], v[gt]);
            --gt;
        } else {
            ++i;
        }
    }

    return {lt, gt};
}

// ---------------------------------------------------------------------------
//  Gyorsrendezés: helyben, növekvő sorrendbe rendezi v-t.
//  Átlagosan O(n log n), és már rendezett, fordítottan rendezett, illetve
//  sok egyenlő elemet tartalmazó bemenetre se fusson négyzetes ideig.
// ---------------------------------------------------------------------------
template <typename T>
void quickSortRange(std::vector<T>& v, int lo, int hi, std::mt19937 gen) {
    while (lo < hi) {
        std::uniform_int_distribution<int> dist(lo, hi);
        int r = dist(gen);
        std::swap(v[r], v[hi]);

        std::pair<int, int> line = threeWayPartition(v, lo, hi);

        if (line.first - lo < hi - line.second) {
            quickSortRange(v, lo, line.first - 1, gen);
            lo = line.second + 1;
        } else {
            quickSortRange(v, line.second + 1, hi, gen);
            hi = line.first - 1;
        }
    }
}

template <typename T>
void quickSort(std::vector<T>& v) {
    // DONE
    if (v.size() < 2)
        return;

    std::mt19937 gen(std::random_device{}());
    quickSortRange(v, 0, v.size() - 1, gen);
}

// ---------------------------------------------------------------------------
//  Gyorskiválasztás (quickselect): a k-adik legkisebb elem (k 0-tól indexelve),
//  vagyis az az érték, amely a rendezett v-ben a k-adik helyen állna.
//  Átlagos futási idő: O(n) -- teljes rendezés nélkül!
//  Ha k >= v.size(), dobjon std::out_of_range kivételt.
//  (A v érték szerint érkezik, így a másolatát szabadon módosíthatod.)
// ---------------------------------------------------------------------------
template <typename T>
T quickSelect(std::vector<T> v, std::size_t k) {
    // TODO
    if (v.size() <= k)
        throw std::out_of_range("Vektor mérete nem elég nagy");

    std::mt19937 gen(std::random_device{}());

    int lo = 0;
    int hi = v.size() - 1;
    int kk = static_cast<int>(k);

    while (true) {
        std::uniform_int_distribution<int> dist(lo, hi);
        int r = dist(gen);
        std::swap(v[r], v[hi]);

        std::pair<int, int> line = threeWayPartition(v, lo, hi);

        if (kk < line.first) {
            hi = line.first - 1;
        } else if (line.second < kk) {
            lo = line.second + 1;
        } else {
            return v[kk];
        }
    }
}

#endif // QUICK_SORT_HPP
