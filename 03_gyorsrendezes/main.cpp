#include <algorithm>
#include <cstddef>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "woodpecker.hpp"
#include "quick_sort.hpp"

// ---------------------------------------------------------------------------
//  Segédfüggvények a tesztekhez (nem kell módosítani)
// ---------------------------------------------------------------------------
namespace helper {

template <typename T>
std::string toStr(const std::vector<T>& v) {
    std::ostringstream os;
    os << '[';
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i > 0) os << ", ";
        os << v[i];
    }
    os << ']';
    return os.str();
}

// Az első index, ahol a két vektor eltér; -1, ha teljesen megegyeznek.
template <typename T>
long long firstMismatch(const std::vector<T>& a, const std::vector<T>& b) {
    std::size_t n = std::min(a.size(), b.size());
    for (std::size_t i = 0; i < n; ++i)
        if (!(a[i] == b[i])) return static_cast<long long>(i);
    if (a.size() != b.size()) return static_cast<long long>(n);
    return -1;
}

inline std::vector<int> randomVector(std::size_t n, int lo, int hi, unsigned seed) {
    std::mt19937 gen(seed);
    std::uniform_int_distribution<int> dist(lo, hi);
    std::vector<int> v(n);
    for (auto& x : v) x = dist(gen);
    return v;
}

// Közös ellenőrzések: a [lo, hi]-n kívül semmi sem változott, és az
// intervallum elemei (multihalmazként) ugyanazok maradtak.
inline std::string checkSameOutside(const std::vector<int>& before, const std::vector<int>& after,
                                    int lo, int hi) {
    if (before.size() != after.size()) return "megváltozott a vektor mérete";
    for (int i = 0; i < static_cast<int>(before.size()); ++i)
        if ((i < lo || i > hi) && before[i] != after[i])
            return "az intervallumon kívüli elem megváltozott: index " + std::to_string(i);
    std::vector<int> a(before.begin() + lo, before.begin() + hi + 1);
    std::vector<int> b(after.begin() + lo, after.begin() + hi + 1);
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    if (a != b) return "az intervallum elemei megváltoztak (nem csak átrendeződtek)";
    return "OK";
}

// "OK", ha partition(before -> after, lo, hi) == p helyes; különben a hiba leírása.
inline std::string checkPartition(const std::vector<int>& before, const std::vector<int>& after,
                                  int lo, int hi, int p) {
    std::string common = checkSameOutside(before, after, lo, hi);
    if (common != "OK") return common;
    if (p < lo || p > hi) return "a visszaadott index kívül esik [lo, hi]-n: " + std::to_string(p);
    int pivot = before[hi];
    if (after[p] != pivot) return "v[p] nem a pivot (az eredeti v[hi])";
    for (int i = lo; i < p; ++i)
        if (after[i] > pivot) return "a pivottól balra nagyobb elem áll: index " + std::to_string(i);
    for (int i = p + 1; i <= hi; ++i)
        if (after[i] < pivot) return "a pivottól jobbra kisebb elem áll: index " + std::to_string(i);
    return "OK";
}

// "OK", ha threeWayPartition(before -> after, lo, hi) == {lt, gt} helyes.
inline std::string checkThreeWay(const std::vector<int>& before, const std::vector<int>& after,
                                 int lo, int hi, std::pair<int, int> res) {
    std::string common = checkSameOutside(before, after, lo, hi);
    if (common != "OK") return common;
    int pivot = before[hi];
    int less = 0, equal = 0;
    for (int i = lo; i <= hi; ++i) {
        if (before[i] < pivot) ++less;
        else if (before[i] == pivot) ++equal;
    }
    int lt = lo + less, gt = lt + equal - 1;
    if (res.first != lt || res.second != gt)
        return "rossz {lt, gt}: kapott {" + std::to_string(res.first) + ", " +
               std::to_string(res.second) + "}, várt {" + std::to_string(lt) + ", " +
               std::to_string(gt) + "}";
    for (int i = lo; i <= hi; ++i) {
        if (i < lt && !(after[i] < pivot)) return "nem kisebb elem a < részben: index " + std::to_string(i);
        if (i >= lt && i <= gt && after[i] != pivot) return "nem pivot elem a == részben: index " + std::to_string(i);
        if (i > gt && !(after[i] > pivot)) return "nem nagyobb elem a > részben: index " + std::to_string(i);
    }
    return "OK";
}

} // namespace helper

using namespace helper;

// ---------------------------------------------------------------------------
//  Felosztás
// ---------------------------------------------------------------------------
TEST("partition: kis példa") {
    std::vector<int> v{3, 8, 2, 5, 1, 4, 7, 6};
    const std::vector<int> before = v;
    int p = partition(v, 0, 7);
    CHECK_EQ(checkPartition(before, v, 0, 7, p), "OK");
    CHECK_EQ(p, 5);  // 5 elem kisebb a pivotnál (6)
}

TEST("partition: részintervallum, szélső esetek") {
    std::vector<int> v{100, 50, 7, 3, 9, 1, 5, -4, 200};
    std::vector<int> before = v;
    int p = partition(v, 2, 7);  // pivot = -4, ez a legkisebb
    CHECK_EQ(checkPartition(before, v, 2, 7, p), "OK");
    CHECK_EQ(p, 2);

    std::vector<int> w{1, 2, 3, 99};
    before = w;
    p = partition(w, 0, 3);  // pivot = 99, ez a legnagyobb
    CHECK_EQ(checkPartition(before, w, 0, 3, p), "OK");
    CHECK_EQ(p, 3);

    std::vector<int> one{5, 6, 7};
    before = one;
    p = partition(one, 1, 1);  // egyelemű intervallum
    CHECK_EQ(checkPartition(before, one, 1, 1, p), "OK");
    CHECK_EQ(p, 1);
}

TEST("partition: véletlen vektorok (ismétlődő elemekkel)") {
    std::mt19937 gen(2024);
    for (unsigned seed = 1; seed <= 200; ++seed) {
        std::vector<int> v = randomVector(1 + seed % 40, 0, 10, seed);
        int n = static_cast<int>(v.size());
        int lo = static_cast<int>(gen() % n);
        int hi = lo + static_cast<int>(gen() % (n - lo));
        const std::vector<int> before = v;
        int p = partition(v, lo, hi);
        CAPTURE(seed);
        CAPTURE(toStr(before));
        CAPTURE(lo);
        CAPTURE(hi);
        CHECK_EQ(checkPartition(before, v, lo, hi, p), "OK");
    }
}

// ---------------------------------------------------------------------------
//  Háromutas felosztás
// ---------------------------------------------------------------------------
TEST("threeWayPartition: kis példa") {
    std::vector<int> v{4, 9, 4, 1, 4, 7, 2, 4};
    const std::vector<int> before = v;
    auto res = threeWayPartition(v, 0, 7);  // pivot = 4
    CHECK_EQ(checkThreeWay(before, v, 0, 7, res), "OK");
    CHECK_EQ(res.first, 2);
    CHECK_EQ(res.second, 5);
}

TEST("threeWayPartition: véletlen vektorok") {
    std::mt19937 gen(7);
    for (unsigned seed = 1; seed <= 200; ++seed) {
        std::vector<int> v = randomVector(1 + seed % 50, 0, 5, seed + 1000);
        int n = static_cast<int>(v.size());
        int lo = static_cast<int>(gen() % n);
        int hi = lo + static_cast<int>(gen() % (n - lo));
        const std::vector<int> before = v;
        auto res = threeWayPartition(v, lo, hi);
        CAPTURE(seed);
        CAPTURE(toStr(before));
        CAPTURE(lo);
        CAPTURE(hi);
        CHECK_EQ(checkThreeWay(before, v, lo, hi, res), "OK");
    }
}

// ---------------------------------------------------------------------------
//  Gyorsrendezés
// ---------------------------------------------------------------------------
TEST("quickSort: kis példák") {
    std::vector<int> v{10, 80, 30, 90, 40, 50, 70};
    quickSort(v);
    CHECK_EQ(toStr(v), "[10, 30, 40, 50, 70, 80, 90]");

    std::vector<int> empty;
    quickSort(empty);
    CHECK_EQ(empty.size(), 0u);

    std::vector<int> one{1};
    quickSort(one);
    CHECK_EQ(toStr(one), "[1]");

    std::vector<int> two{2, 1};
    quickSort(two);
    CHECK_EQ(toStr(two), "[1, 2]");

    std::vector<int> dup{5, -2, 5, 0, -2, 5, 3};
    quickSort(dup);
    CHECK_EQ(toStr(dup), "[-2, -2, 0, 3, 5, 5, 5]");

    std::vector<std::string> s{"korte", "alma", "szilva", "barack"};
    quickSort(s);
    CHECK_EQ(toStr(s), "[alma, barack, korte, szilva]");
}

TEST("quickSort: véletlen vektorok") {
    for (unsigned seed = 1; seed <= 40; ++seed) {
        std::vector<int> v = randomVector(seed * 37, -1000, 1000, seed + 2000);
        std::vector<int> ref = v;
        std::sort(ref.begin(), ref.end());
        quickSort(v);
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(v, ref), -1);
    }
}

TEST("quickSort: rendezett és fordítottan rendezett bemenet") {
    std::vector<int> asc(20000), desc(20000);
    for (int i = 0; i < 20000; ++i) {
        asc[i] = i;
        desc[i] = 20000 - i;
    }
    std::vector<int> ascRef = asc, descRef = desc;
    std::sort(descRef.begin(), descRef.end());
    MEASURE("quickSort rendezett, 20000 elem", 100ms) {
        quickSort(asc);
    }
    MEASURE("quickSort fordított, 20000 elem", 100ms) {
        quickSort(desc);
    }
    CHECK_EQ(firstMismatch(asc, ascRef), -1);
    CHECK_EQ(firstMismatch(desc, descRef), -1);
}

TEST("quickSort: sok egyenlő elem") {
    std::vector<int> same(20000, 7);
    std::vector<int> few = randomVector(50000, 0, 2, 99);
    std::vector<int> fewRef = few;
    std::sort(fewRef.begin(), fewRef.end());
    MEASURE("quickSort csupa egyforma, 20000 elem", 100ms) {
        quickSort(same);
    }
    MEASURE("quickSort 3 különböző érték, 50000 elem", 100ms) {
        quickSort(few);
    }
    CHECK_EQ(firstMismatch(same, std::vector<int>(20000, 7)), -1);
    CHECK_EQ(firstMismatch(few, fewRef), -1);
}

TEST("quickSort: nagy véletlen bemenet") {
    std::vector<int> v = randomVector(300000, -1000000000, 1000000000, 31337);
    std::vector<int> ref = v;
    std::sort(ref.begin(), ref.end());
    MEASURE("quickSort 300000 elem", 1000ms) {
        quickSort(v);
    }
    CHECK_EQ(firstMismatch(v, ref), -1);
}

// ---------------------------------------------------------------------------
//  Gyorskiválasztás
// ---------------------------------------------------------------------------
TEST("quickSelect: kis példák") {
    const std::vector<int> v{7, 10, 4, 3, 20, 15};
    CHECK_EQ(quickSelect(v, 0), 3);
    CHECK_EQ(quickSelect(v, 2), 7);
    CHECK_EQ(quickSelect(v, 3), 10);
    CHECK_EQ(quickSelect(v, 5), 20);

    const std::vector<int> dup{5, 1, 5, 1, 5};
    CHECK_EQ(quickSelect(dup, 0), 1);
    CHECK_EQ(quickSelect(dup, 1), 1);
    CHECK_EQ(quickSelect(dup, 2), 5);
    CHECK_EQ(quickSelect(dup, 4), 5);

    CHECK_EQ(quickSelect(std::vector<int>{42}, 0), 42);
    CHECK_EQ(quickSelect(std::vector<std::string>{"b", "c", "a"}, 1), std::string("b"));
}

TEST("quickSelect: véletlen vektorok, minden k") {
    for (unsigned seed = 1; seed <= 30; ++seed) {
        const std::vector<int> v = randomVector(1 + seed * 3, -20, 20, seed + 3000);
        std::vector<int> sorted = v;
        std::sort(sorted.begin(), sorted.end());
        CAPTURE(seed);
        for (std::size_t k = 0; k < v.size(); ++k) {
            CAPTURE(k);
            CHECK_EQ(quickSelect(v, k), sorted[k]);
        }
    }
}

TEST("quickSelect: hibás index") {
    std::vector<int> v{1, 2, 3, 4, 5};
    CHECK_EXC(std::out_of_range, quickSelect(v, 5));
    CHECK_EXC(std::out_of_range, quickSelect(v, 100));
    CHECK_EXC(std::out_of_range, quickSelect(std::vector<int>{}, 0));
}

TEST("quickSelect: rendezett bemenet (hatékonyság)") {
    std::vector<int> v(20000);
    for (int i = 0; i < 20000; ++i) v[i] = i;
    int a = -1, b = -1, c = -1;
    MEASURE("quickSelect rendezett, 20000 elem, 3 lekérdezés", 100ms) {
        a = quickSelect(v, 0);
        b = quickSelect(v, 10000);
        c = quickSelect(v, 19999);
    }
    CHECK_EQ(a, 0);
    CHECK_EQ(b, 10000);
    CHECK_EQ(c, 19999);
}

WOODPECKER_TEST_MAIN(-1, -1)
