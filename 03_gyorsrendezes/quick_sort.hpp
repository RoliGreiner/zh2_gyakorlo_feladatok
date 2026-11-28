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
    // TODO
    (void)v;
    (void)lo;
    (void)hi;
    return -1;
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
    // TODO
    (void)v;
    (void)lo;
    (void)hi;
    return {-1, -1};
}

// ---------------------------------------------------------------------------
//  Gyorsrendezés: helyben, növekvő sorrendbe rendezi v-t.
//  Átlagosan O(n log n), és már rendezett, fordítottan rendezett, illetve
//  sok egyenlő elemet tartalmazó bemenetre se fusson négyzetes ideig.
// ---------------------------------------------------------------------------
template <typename T>
void quickSort(std::vector<T>& v) {
    // TODO
    (void)v;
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
    (void)v;
    (void)k;
    return T{};
}

#endif // QUICK_SORT_HPP
