#include <algorithm>
#include <cstddef>
#include <functional>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "woodpecker.hpp"
#include "merge_sort.hpp"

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

// Vektor szöveggé alakítása, hogy hiba esetén olvasható legyen a kimenet.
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

// (kulcs, eredeti sorszám) párok: a stabilitás ellenőrzéséhez.
inline std::vector<std::pair<int, int>> randomPairs(std::size_t n, int maxKey, unsigned seed) {
    std::vector<int> keys = randomVector(n, 0, maxKey, seed);
    std::vector<std::pair<int, int>> v(n);
    for (std::size_t i = 0; i < n; ++i) v[i] = {keys[i], static_cast<int>(i)};
    return v;
}

inline bool byFirst(const std::pair<int, int>& a, const std::pair<int, int>& b) {
    return a.first < b.first;
}

inline long long naiveInversions(const std::vector<int>& v) {
    long long cnt = 0;
    for (std::size_t i = 0; i < v.size(); ++i)
        for (std::size_t j = i + 1; j < v.size(); ++j)
            if (v[j] < v[i]) ++cnt;
    return cnt;
}

} // namespace helper

using namespace helper;

// ---------------------------------------------------------------------------
//  Összefésülés
// ---------------------------------------------------------------------------
TEST("mergeSorted: kis példák") {
    CHECK_EQ(toStr(mergeSorted(std::vector<int>{1, 3, 5, 7}, std::vector<int>{2, 4, 6})),
             "[1, 2, 3, 4, 5, 6, 7]");
    CHECK_EQ(toStr(mergeSorted(std::vector<int>{}, std::vector<int>{1, 2})), "[1, 2]");
    CHECK_EQ(toStr(mergeSorted(std::vector<int>{1, 2}, std::vector<int>{})), "[1, 2]");
    CHECK_EQ(toStr(mergeSorted(std::vector<int>{}, std::vector<int>{})), "[]");
    CHECK_EQ(toStr(mergeSorted(std::vector<int>{1, 2, 2}, std::vector<int>{2, 3})),
             "[1, 2, 2, 2, 3]");
    CHECK_EQ(toStr(mergeSorted(std::vector<int>{10, 20}, std::vector<int>{1, 2, 3})),
             "[1, 2, 3, 10, 20]");
}

TEST("mergeSorted: egyedi összehasonlító és stabilitás") {
    CHECK_EQ(toStr(mergeSorted(std::vector<int>{9, 5, 1}, std::vector<int>{8, 2},
                               std::greater<int>())),
             "[9, 8, 5, 2, 1]");

    std::vector<std::pair<int, char>> a{{1, 'a'}, {2, 'a'}, {3, 'a'}};
    std::vector<std::pair<int, char>> b{{1, 'b'}, {2, 'b'}, {4, 'b'}};
    auto merged = mergeSorted(a, b, [](const auto& x, const auto& y) { return x.first < y.first; });
    CHECK_EQ(toStr(merged), "[(1, a), (1, b), (2, a), (2, b), (3, a), (4, b)]");
}

// ---------------------------------------------------------------------------
//  Rekurzív összefésülő rendezés
// ---------------------------------------------------------------------------
TEST("mergeSort: kis példák") {
    std::vector<int> v{38, 27, 43, 3, 9, 82, 10};
    mergeSort(v);
    CHECK_EQ(toStr(v), "[3, 9, 10, 27, 38, 43, 82]");

    std::vector<int> empty;
    mergeSort(empty);
    CHECK_EQ(empty.size(), 0u);

    std::vector<int> one{5};
    mergeSort(one);
    CHECK_EQ(toStr(one), "[5]");

    std::vector<int> two{2, 1};
    mergeSort(two);
    CHECK_EQ(toStr(two), "[1, 2]");

    std::vector<std::string> s{"eper", "alma", "dio", "citrom", "banan"};
    mergeSort(s, std::greater<std::string>());
    CHECK_EQ(toStr(s), "[eper, dio, citrom, banan, alma]");
}

TEST("mergeSort: véletlen vektorok") {
    for (unsigned seed = 1; seed <= 40; ++seed) {
        std::vector<int> v = randomVector(seed * 23, -500, 500, seed);
        std::vector<int> ref = v;
        std::sort(ref.begin(), ref.end());
        mergeSort(v);
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(v, ref), -1);
    }
}

TEST("mergeSort: stabilitás") {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        auto v = randomPairs(seed * 31, 5, seed + 50);
        auto ref = v;
        std::stable_sort(ref.begin(), ref.end(), byFirst);
        mergeSort(v, byFirst);
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(v, ref), -1);
    }
}

TEST("mergeSort: nagy bemenet (hatékonyság)") {
    std::vector<int> v = randomVector(200000, -1000000, 1000000, 777);
    std::vector<int> ref = v;
    std::sort(ref.begin(), ref.end());
    MEASURE("mergeSort 200000 elem", 1500ms) {
        mergeSort(v);
    }
    CHECK_EQ(firstMismatch(v, ref), -1);
}

// ---------------------------------------------------------------------------
//  Iteratív (bottom-up) összefésülő rendezés
// ---------------------------------------------------------------------------
TEST("bottomUpMergeSort: kis példák") {
    std::vector<int> v{5, 1, 4, 2, 8, 0, 3};  // 7 elem: nem 2-hatvány
    bottomUpMergeSort(v);
    CHECK_EQ(toStr(v), "[0, 1, 2, 3, 4, 5, 8]");

    std::vector<int> empty;
    bottomUpMergeSort(empty);
    CHECK_EQ(empty.size(), 0u);

    std::vector<int> one{1};
    bottomUpMergeSort(one);
    CHECK_EQ(toStr(one), "[1]");

    std::vector<int> desc{3, 7, 1, 9, 4};
    bottomUpMergeSort(desc, std::greater<int>());
    CHECK_EQ(toStr(desc), "[9, 7, 4, 3, 1]");
}

TEST("bottomUpMergeSort: minden méret 1..70 és stabilitás") {
    for (unsigned n = 1; n <= 70; ++n) {
        auto v = randomPairs(n, 4, n + 900);
        auto ref = v;
        std::stable_sort(ref.begin(), ref.end(), byFirst);
        bottomUpMergeSort(v, byFirst);
        CAPTURE(n);
        CHECK_EQ(firstMismatch(v, ref), -1);
    }
}

TEST("bottomUpMergeSort: nagy bemenet (hatékonyság)") {
    std::vector<int> v = randomVector(200000, -1000000, 1000000, 778);
    std::vector<int> ref = v;
    std::sort(ref.begin(), ref.end());
    MEASURE("bottomUpMergeSort 200000 elem", 1500ms) {
        bottomUpMergeSort(v);
    }
    CHECK_EQ(firstMismatch(v, ref), -1);
}

// ---------------------------------------------------------------------------
//  Inverziók számlálása
// ---------------------------------------------------------------------------
TEST("countInversions: kis példák") {
    CHECK_EQ(countInversions(std::vector<int>{2, 4, 1, 3, 5}), 3LL);
    CHECK_EQ(countInversions(std::vector<int>{1, 2, 3, 4}), 0LL);
    CHECK_EQ(countInversions(std::vector<int>{4, 3, 2, 1}), 6LL);
    CHECK_EQ(countInversions(std::vector<int>{2, 2, 1}), 2LL);   // egyenlők nem inverziók
    CHECK_EQ(countInversions(std::vector<int>{7, 7, 7}), 0LL);
    CHECK_EQ(countInversions(std::vector<int>{}), 0LL);
    CHECK_EQ(countInversions(std::vector<int>{42}), 0LL);
}

TEST("countInversions: véletlen vektorok, a bemenet nem változik") {
    for (unsigned seed = 1; seed <= 25; ++seed) {
        const std::vector<int> v = randomVector(seed * 29, 0, 40, seed + 400);
        const std::vector<int> copy = v;
        long long expected = naiveInversions(v);
        long long got = countInversions(v);
        CAPTURE(seed);
        CHECK_EQ(got, expected);
        CHECK_EQ(firstMismatch(v, copy), -1);
    }
}

TEST("countInversions: nagy bemenet (hatékonyság, long long)") {
    std::vector<int> v(30000);
    for (std::size_t i = 0; i < v.size(); ++i) v[i] = static_cast<int>(v.size() - i);
    long long got = 0;
    MEASURE("countInversions 30000 elem", 300ms) {
        got = countInversions(v);
    }
    CHECK_EQ(got, 449985000LL);  // n(n-1)/2

    // 70000 elem fordított sorrendben: n(n-1)/2 már nem fér el int-ben!
    std::vector<int> big(70000);
    for (std::size_t i = 0; i < big.size(); ++i) big[i] = static_cast<int>(big.size() - i);
    CHECK_EQ(countInversions(big), 2449965000LL);
}

WOODPECKER_TEST_MAIN(-1, -1)
