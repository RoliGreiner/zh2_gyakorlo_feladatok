#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "woodpecker.hpp"
#include "linear_sorts.hpp"

// ---------------------------------------------------------------------------
//  Segédfüggvények a tesztekhez (nem kell módosítani)
// ---------------------------------------------------------------------------
namespace helper {

template <typename T>
void printElem(std::ostream& os, const T& x) { os << x; }

template <typename A, typename B>
void printElem(std::ostream& os, const std::pair<A, B>& p) {
    os << '(' << p.first << ", " << p.second << ')';
}

template <typename T>
std::string toStr(const std::vector<T>& v) {
    std::ostringstream os;
    os << '[';
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i > 0) os << ", ";
        printElem(os, v[i]);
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

inline std::vector<std::uint32_t> randomU32(std::size_t n, unsigned seed) {
    std::mt19937 gen(seed);
    std::vector<std::uint32_t> v(n);
    for (auto& x : v) x = static_cast<std::uint32_t>(gen());
    return v;
}

inline std::vector<double> randomUnit(std::size_t n, unsigned seed) {
    std::mt19937 gen(seed);
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    std::vector<double> v(n);
    for (auto& x : v) x = dist(gen);
    return v;
}

} // namespace helper

using namespace helper;

// ---------------------------------------------------------------------------
//  Leszámláló rendezés
// ---------------------------------------------------------------------------
TEST("countingSort: kis példák") {
    CHECK_EQ(toStr(countingSort({4, 2, 2, 8, 3, 3, 1}, 8)), "[1, 2, 2, 3, 3, 4, 8]");
    CHECK_EQ(toStr(countingSort({0, 0, 0}, 0)), "[0, 0, 0]");
    CHECK_EQ(toStr(countingSort({5, 0, 5, 0}, 10)), "[0, 0, 5, 5]");
    CHECK_EQ(toStr(countingSort({}, 5)), "[]");
    CHECK_EQ(toStr(countingSort({7}, 7)), "[7]");
}

TEST("countingSort: hibás bemenet") {
    CHECK_EXC(std::out_of_range, countingSort({1, 5}, 4));
    CHECK_EXC(std::out_of_range, countingSort({3, -1, 2}, 3));
}

TEST("countingSort: véletlen és nagy bemenet") {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        const std::vector<int> v = randomVector(seed * 50, 0, static_cast<int>(seed * 3), seed);
        std::vector<int> ref = v;
        std::sort(ref.begin(), ref.end());
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(countingSort(v, static_cast<int>(seed * 3)), ref), -1);
    }
    const std::vector<int> big = randomVector(1000000, 0, 1000, 123);
    std::vector<int> ref = big;
    std::sort(ref.begin(), ref.end());
    std::vector<int> got;
    MEASURE("countingSort 1000000 elem, maxValue = 1000", 1000ms) {
        got = countingSort(big, 1000);
    }
    CHECK_EQ(firstMismatch(got, ref), -1);
}

TEST("countingSortByKey: stabilitás") {
    std::vector<std::pair<int, std::string>> students{
        {3, "Anna"}, {5, "Bela"}, {3, "Cili"}, {1, "Dani"}, {5, "Emma"}, {2, "Feri"}, {3, "Gabi"}};
    auto sorted = countingSortByKey(students, 5, [](const auto& s) { return s.first; });
    CHECK_EQ(toStr(sorted),
             "[(1, Dani), (2, Feri), (3, Anna), (3, Cili), (3, Gabi), (5, Bela), (5, Emma)]");

    // Kulcs: a szó hossza
    std::vector<std::string> words{"fa", "alma", "ut", "eper", "to", "dio"};
    auto byLength = countingSortByKey(words, 10, [](const std::string& s) {
        return static_cast<int>(s.size());
    });
    CHECK_EQ(toStr(byLength), "[fa, ut, to, dio, alma, eper]");
}

TEST("countingSortByKey: véletlen (összevetés std::stable_sort-tal) és hibás kulcs") {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        std::vector<int> keys = randomVector(seed * 40, 0, 9, seed + 70);
        std::vector<std::pair<int, int>> v(keys.size());
        for (std::size_t i = 0; i < v.size(); ++i) v[i] = {keys[i], static_cast<int>(i)};
        auto ref = v;
        std::stable_sort(ref.begin(), ref.end(),
                         [](const auto& a, const auto& b) { return a.first < b.first; });
        auto got = countingSortByKey(v, 9, [](const auto& p) { return p.first; });
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(got, ref), -1);
    }
    std::vector<int> bad{1, 2, 3};
    CHECK_EXC(std::out_of_range, countingSortByKey(bad, 2, [](int x) { return x; }));
    CHECK_EXC(std::out_of_range, countingSortByKey(bad, 5, [](int x) { return -x; }));
}

// ---------------------------------------------------------------------------
//  Számjegyes rendezés
// ---------------------------------------------------------------------------
TEST("radixSort: kis példák") {
    std::vector<std::uint32_t> v{170, 45, 75, 90, 802, 24, 2, 66};
    radixSort(v);
    CHECK_EQ(toStr(v), "[2, 24, 45, 66, 75, 90, 170, 802]");

    std::vector<std::uint32_t> big{4294967295u, 0u, 65536u, 255u, 256u, 16777216u, 1u};
    radixSort(big);
    CHECK_EQ(toStr(big), "[0, 1, 255, 256, 65536, 16777216, 4294967295]");

    std::vector<std::uint32_t> empty;
    radixSort(empty);
    CHECK_EQ(empty.size(), 0u);
}

TEST("radixSort: véletlen 32 bites számok") {
    for (unsigned seed = 1; seed <= 10; ++seed) {
        std::vector<std::uint32_t> v = randomU32(seed * 1000, seed + 800);
        std::vector<std::uint32_t> ref = v;
        std::sort(ref.begin(), ref.end());
        radixSort(v);
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(v, ref), -1);
    }
    std::vector<std::uint32_t> v = randomU32(500000, 999);
    std::vector<std::uint32_t> ref = v;
    std::sort(ref.begin(), ref.end());
    MEASURE("radixSort 500000 elem", 1000ms) {
        radixSort(v);
    }
    CHECK_EQ(firstMismatch(v, ref), -1);
}

TEST("radixSortSigned: negatív számokkal") {
    const int MIN = std::numeric_limits<int>::min();
    const int MAX = std::numeric_limits<int>::max();
    std::vector<int> v{-5, 3, 0, MIN, MAX, -1, 1, -100, 100};
    radixSortSigned(v);
    CHECK_EQ(toStr(v), "[-2147483648, -100, -5, -1, 0, 1, 3, 100, 2147483647]");

    for (unsigned seed = 1; seed <= 10; ++seed) {
        std::vector<int> r = randomVector(seed * 777, MIN, MAX, seed + 850);
        std::vector<int> ref = r;
        std::sort(ref.begin(), ref.end());
        radixSortSigned(r);
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(r, ref), -1);
    }
}

// ---------------------------------------------------------------------------
//  Edényrendezés
// ---------------------------------------------------------------------------
TEST("bucketSort: kis példák") {
    std::vector<double> v{0.78, 0.17, 0.39, 0.26, 0.72, 0.94, 0.21, 0.12, 0.23, 0.68};
    bucketSort(v);
    CHECK_EQ(toStr(v), "[0.12, 0.17, 0.21, 0.23, 0.26, 0.39, 0.68, 0.72, 0.78, 0.94]");

    std::vector<double> edge{0.5, 0.0, 0.999, 0.5, 0.25};
    bucketSort(edge);
    CHECK_EQ(toStr(edge), "[0, 0.25, 0.5, 0.5, 0.999]");

    std::vector<double> empty;
    bucketSort(empty);
    CHECK_EQ(empty.size(), 0u);
}

TEST("bucketSort: hibás bemenet") {
    std::vector<double> one{0.5, 1.0};
    CHECK_EXC(std::out_of_range, bucketSort(one));
    std::vector<double> neg{0.5, -0.1};
    CHECK_EXC(std::out_of_range, bucketSort(neg));
}

TEST("bucketSort: véletlen és nagy bemenet") {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        std::vector<double> v = randomUnit(seed * 60, seed + 950);
        std::vector<double> ref = v;
        std::sort(ref.begin(), ref.end());
        bucketSort(v);
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(v, ref), -1);
    }
    std::vector<double> v = randomUnit(200000, 4711);
    std::vector<double> ref = v;
    std::sort(ref.begin(), ref.end());
    MEASURE("bucketSort 200000 elem", 1500ms) {
        bucketSort(v);
    }
    CHECK_EQ(firstMismatch(v, ref), -1);
}

WOODPECKER_TEST_MAIN(-1, -1)
