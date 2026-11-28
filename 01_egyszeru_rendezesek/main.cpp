#include <algorithm>
#include <cstddef>
#include <functional>
#include <random>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "woodpecker.hpp"
#include "simple_sorts.hpp"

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

// Inverziók száma (i < j és v[i] > v[j]) naiv módon, ellenőrzéshez.
inline long long naiveInversions(const std::vector<int>& v) {
    long long cnt = 0;
    for (std::size_t i = 0; i < v.size(); ++i)
        for (std::size_t j = i + 1; j < v.size(); ++j)
            if (v[i] > v[j]) ++cnt;
    return cnt;
}

} // namespace helper

using namespace helper;

// ---------------------------------------------------------------------------
//  Beszúró rendezés
// ---------------------------------------------------------------------------
TEST("insertionSort: kis példák") {
    std::vector<int> v{5, 2, 4, 6, 1, 3};
    insertionSort(v);
    CHECK_EQ(toStr(v), "[1, 2, 3, 4, 5, 6]");

    std::vector<int> empty;
    insertionSort(empty);
    CHECK_EQ(empty.size(), 0u);

    std::vector<int> one{7};
    insertionSort(one);
    CHECK_EQ(toStr(one), "[7]");

    std::vector<int> rev{9, 7, 5, 3, 1, -1};
    insertionSort(rev);
    CHECK_EQ(toStr(rev), "[-1, 1, 3, 5, 7, 9]");

    std::vector<int> dup{3, 1, 3, 2, 1, 3};
    insertionSort(dup);
    CHECK_EQ(toStr(dup), "[1, 1, 2, 3, 3, 3]");
}

TEST("insertionSort: egyedi összehasonlító") {
    std::vector<int> v{5, 2, 4, 6, 1, 3};
    insertionSort(v, std::greater<int>());
    CHECK_EQ(toStr(v), "[6, 5, 4, 3, 2, 1]");

    // Hossz szerinti rendezés: az azonos hosszúak sorrendje maradjon meg.
    std::vector<std::string> s{"szilva", "dio", "alma", "meggy", "eper", "barack"};
    insertionSort(s, [](const std::string& a, const std::string& b) {
        return a.size() < b.size();
    });
    CHECK_EQ(toStr(s), "[dio, alma, eper, meggy, szilva, barack]");
}

TEST("insertionSort: stabilitás") {
    std::vector<std::pair<int, char>> v{{3, 'a'}, {1, 'b'}, {3, 'c'}, {2, 'd'},
                                        {1, 'e'}, {3, 'f'}, {2, 'g'}};
    insertionSort(v, [](const auto& a, const auto& b) { return a.first < b.first; });
    CHECK_EQ(toStr(v), "[(1, b), (1, e), (2, d), (2, g), (3, a), (3, c), (3, f)]");
}

TEST("insertionSort: véletlen vektorok") {
    for (unsigned seed = 1; seed <= 30; ++seed) {
        std::vector<int> v = randomVector(seed * 13, -50, 50, seed);
        std::vector<int> ref = v;
        std::sort(ref.begin(), ref.end());
        insertionSort(v);
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(v, ref), -1);
    }
}

// ---------------------------------------------------------------------------
//  Kiválasztó rendezés
// ---------------------------------------------------------------------------
TEST("selectionSort: kis példák") {
    std::vector<int> v{29, 10, 14, 37, 13};
    selectionSort(v);
    CHECK_EQ(toStr(v), "[10, 13, 14, 29, 37]");

    std::vector<int> empty;
    selectionSort(empty);
    CHECK_EQ(empty.size(), 0u);

    std::vector<int> dup{2, -1, 2, 0, -1};
    selectionSort(dup);
    CHECK_EQ(toStr(dup), "[-1, -1, 0, 2, 2]");

    std::vector<int> desc{1, 4, 2, 8, 5, 7};
    selectionSort(desc, std::greater<int>());
    CHECK_EQ(toStr(desc), "[8, 7, 5, 4, 2, 1]");
}

TEST("selectionSort: véletlen vektorok") {
    for (unsigned seed = 1; seed <= 30; ++seed) {
        std::vector<int> v = randomVector(seed * 11, -1000, 1000, seed + 100);
        std::vector<int> ref = v;
        std::sort(ref.begin(), ref.end());
        selectionSort(v);
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(v, ref), -1);
    }
}

// ---------------------------------------------------------------------------
//  Buborékrendezés
// ---------------------------------------------------------------------------
TEST("bubbleSort: rendez és visszaadja a cserék számát") {
    std::vector<int> a{3, 1, 2};
    long long swapsA = bubbleSort(a);
    CHECK_EQ(toStr(a), "[1, 2, 3]");
    CHECK_EQ(swapsA, 2LL);

    std::vector<int> b{5, 4, 3, 2, 1};
    long long swapsB = bubbleSort(b);
    CHECK_EQ(toStr(b), "[1, 2, 3, 4, 5]");
    CHECK_EQ(swapsB, 10LL);

    std::vector<int> c{1, 2, 3, 4};
    long long swapsC = bubbleSort(c);
    CHECK_EQ(toStr(c), "[1, 2, 3, 4]");
    CHECK_EQ(swapsC, 0LL);

    // Egyenlő elemeket nem cserélünk.
    std::vector<int> d{2, 2, 1, 1};
    long long swapsD = bubbleSort(d);
    CHECK_EQ(toStr(d), "[1, 1, 2, 2]");
    CHECK_EQ(swapsD, 4LL);

    std::vector<int> one{7};
    CHECK_EQ(bubbleSort(one), 0LL);
    CHECK_EQ(toStr(one), "[7]");

    std::vector<int> empty;
    CHECK_EQ(bubbleSort(empty), 0LL);
    CHECK_EQ(empty.size(), 0u);
}

TEST("bubbleSort: cserék száma = inverziók száma") {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        std::vector<int> v = randomVector(seed * 17, 0, 30, seed + 200);
        long long expectedSwaps = naiveInversions(v);
        std::vector<int> ref = v;
        std::sort(ref.begin(), ref.end());
        long long swaps = bubbleSort(v);
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(v, ref), -1);
        CHECK_EQ(swaps, expectedSwaps);
    }
}

TEST("bubbleSort: korai leállás majdnem rendezett bemenetnél") {
    // 0, 1, 2, ..., 29997, 29999, 29998  -> egyetlen csere elég
    std::vector<int> v(30000);
    for (std::size_t i = 0; i < v.size(); ++i) v[i] = static_cast<int>(i);
    std::swap(v[v.size() - 1], v[v.size() - 2]);
    long long swaps = -1;
    MEASURE("bubbleSort majdnem rendezett, 30000 elem", 100ms) {
        swaps = bubbleSort(v);
    }
    CHECK_EQ(swaps, 1LL);
    CHECK_EQ(v[v.size() - 2], 29998);
    CHECK_EQ(v[v.size() - 1], 29999);
}

// ---------------------------------------------------------------------------
//  Shell-rendezés
// ---------------------------------------------------------------------------
TEST("shellSort: kis példák") {
    std::vector<int> v{23, 29, 15, 19, 31, 7, 9, 5, 2};
    shellSort(v);
    CHECK_EQ(toStr(v), "[2, 5, 7, 9, 15, 19, 23, 29, 31]");

    std::vector<int> empty;
    shellSort(empty);
    CHECK_EQ(empty.size(), 0u);

    std::vector<int> one{-3};
    shellSort(one);
    CHECK_EQ(toStr(one), "[-3]");

    std::vector<std::string> s{"dinnye", "alma", "citrom", "banan"};
    shellSort(s, std::greater<std::string>());
    CHECK_EQ(toStr(s), "[dinnye, citrom, banan, alma]");
}

TEST("shellSort: véletlen vektorok") {
    for (unsigned seed = 1; seed <= 30; ++seed) {
        std::vector<int> v = randomVector(seed * 37, -100, 100, seed + 300);
        std::vector<int> ref = v;
        std::sort(ref.begin(), ref.end());
        shellSort(v);
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(v, ref), -1);
    }
}

TEST("shellSort: nagy bemenet (hatékonyság)") {
    std::vector<int> v = randomVector(50000, -1000000, 1000000, 4242);
    std::vector<int> ref = v;
    std::sort(ref.begin(), ref.end());
    MEASURE("shellSort 50000 elem", 500ms) {
        shellSort(v);
    }
    CHECK_EQ(firstMismatch(v, ref), -1);
}

WOODPECKER_TEST_MAIN(-1, -1)
