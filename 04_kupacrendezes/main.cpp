#include <algorithm>
#include <cstddef>
#include <functional>
#include <queue>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "woodpecker.hpp"
#include "heap.hpp"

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

// Az első olyan i index (az első n elem között), amelynek a szülője
// kisebb prioritású nála (vagyis sérül a kupac-tulajdonság); -1, ha nincs ilyen.
template <typename T, typename Compare = std::less<T>>
long long heapViolation(const std::vector<T>& v, std::size_t n, Compare comp = Compare()) {
    for (std::size_t i = 1; i < n; ++i)
        if (comp(v[(i - 1) / 2], v[i])) return static_cast<long long>(i);
    return -1;
}

template <typename T>
bool samePermutation(std::vector<T> a, std::vector<T> b) {
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    return a == b;
}

// Összehasonlításokat számláló típus.
struct Counted {
    int value = 0;
    static inline long long comparisons = 0;
};
inline bool operator<(const Counted& a, const Counted& b)  { ++Counted::comparisons; return a.value < b.value; }
inline bool operator>(const Counted& a, const Counted& b)  { ++Counted::comparisons; return a.value > b.value; }
inline bool operator<=(const Counted& a, const Counted& b) { ++Counted::comparisons; return a.value <= b.value; }
inline bool operator>=(const Counted& a, const Counted& b) { ++Counted::comparisons; return a.value >= b.value; }
inline bool operator==(const Counted& a, const Counted& b) { ++Counted::comparisons; return a.value == b.value; }
inline bool operator!=(const Counted& a, const Counted& b) { ++Counted::comparisons; return a.value != b.value; }

} // namespace helper

using namespace helper;

// ---------------------------------------------------------------------------
//  Süllyesztés, kupacépítés
// ---------------------------------------------------------------------------
TEST("siftDown: kis példák") {
    std::vector<int> v{1, 9, 8, 5, 6, 7, 3};
    siftDown(v, 0, v.size());
    CHECK_EQ(toStr(v), "[9, 6, 8, 5, 1, 7, 3]");

    std::vector<int> w{50, 1, 40, 30, 20, 10, 5};
    siftDown(w, 1, w.size());
    CHECK_EQ(toStr(w), "[50, 30, 40, 1, 20, 10, 5]");

    std::vector<int> leaf{9, 8, 7, 1};
    siftDown(leaf, 3, leaf.size());  // levélnél nincs teendő
    CHECK_EQ(toStr(leaf), "[9, 8, 7, 1]");
}

TEST("siftDown: csak az első n elem számít") {
    std::vector<int> v{1, 5, 3, 100, 200};
    siftDown(v, 0, 3);
    CHECK_EQ(toStr(v), "[5, 1, 3, 100, 200]");

    std::vector<int> w{2, 1, 7, 9};
    siftDown(w, 0, 2);
    CHECK_EQ(toStr(w), "[2, 1, 7, 9]");
}

TEST("buildMaxHeap: kis példák és véletlen vektorok") {
    std::vector<int> v{4, 1, 3, 2, 16, 9, 10, 14, 8, 7};
    const std::vector<int> orig = v;
    buildMaxHeap(v);
    CHECK_EQ(heapViolation(v, v.size()), -1);
    CHECK_EQ(samePermutation(v, orig), true);
    CHECK_EQ(v[0], 16);

    std::vector<int> empty;
    buildMaxHeap(empty);
    CHECK_EQ(empty.size(), 0u);

    for (unsigned seed = 1; seed <= 40; ++seed) {
        std::vector<int> r = randomVector(seed * 7, -50, 50, seed);
        const std::vector<int> before = r;
        buildMaxHeap(r);
        CAPTURE(seed);
        CHECK_EQ(heapViolation(r, r.size()), -1);
        CHECK_EQ(samePermutation(r, before), true);
    }
}

TEST("buildMaxHeap: lineáris idő (összehasonlítások száma)") {
    // Növekvő bemenet: egyesével beszúrva ez a legrosszabb eset (~n log n),
    // alulról felfelé süllyesztve viszont legfeljebb ~2n összehasonlítás kell.
    const std::size_t n = (1u << 16) - 1;
    std::vector<Counted> v(n);
    for (std::size_t i = 0; i < n; ++i) v[i].value = static_cast<int>(i);
    Counted::comparisons = 0;
    buildMaxHeap(v);
    long long used = Counted::comparisons;
    CAPTURE(used);
    CHECK_LE(used, static_cast<long long>(4 * n));
    CHECK_EQ(heapViolation(v, v.size()), -1);
}

// ---------------------------------------------------------------------------
//  Kupacrendezés
// ---------------------------------------------------------------------------
TEST("heapSort: kis példák") {
    std::vector<int> v{12, 11, 13, 5, 6, 7};
    heapSort(v);
    CHECK_EQ(toStr(v), "[5, 6, 7, 11, 12, 13]");

    std::vector<int> empty;
    heapSort(empty);
    CHECK_EQ(empty.size(), 0u);

    std::vector<int> one{3};
    heapSort(one);
    CHECK_EQ(toStr(one), "[3]");

    std::vector<int> dup{4, -1, 4, 0, -1, 4};
    heapSort(dup);
    CHECK_EQ(toStr(dup), "[-1, -1, 0, 4, 4, 4]");

    std::vector<std::string> s{"szilva", "alma", "meggy", "barack"};
    heapSort(s);
    CHECK_EQ(toStr(s), "[alma, barack, meggy, szilva]");
}

TEST("heapSort: véletlen vektorok") {
    for (unsigned seed = 1; seed <= 40; ++seed) {
        std::vector<int> v = randomVector(seed * 19, -300, 300, seed + 500);
        std::vector<int> ref = v;
        std::sort(ref.begin(), ref.end());
        heapSort(v);
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(v, ref), -1);
    }
}

TEST("heapSort: nagy bemenet (hatékonyság)") {
    std::vector<int> v = randomVector(300000, -1000000000, 1000000000, 4321);
    std::vector<int> ref = v;
    std::sort(ref.begin(), ref.end());
    MEASURE("heapSort 300000 elem", 1500ms) {
        heapSort(v);
    }
    CHECK_EQ(firstMismatch(v, ref), -1);
}

// ---------------------------------------------------------------------------
//  Heap osztály
// ---------------------------------------------------------------------------
TEST("Heap: push, top, pop alapműveletek") {
    Heap<int> h;
    CHECK_EQ(h.empty(), true);
    CHECK_EQ(h.size(), 0u);

    h.push(5);
    h.push(1);
    h.push(9);
    h.push(3);
    CHECK_EQ(h.size(), 4u);
    CHECK_EQ(h.empty(), false);
    CHECK_EQ(h.top(), 9);
    CHECK_EQ(heapViolation(h.data(), h.data().size()), -1);

    h.pop();
    CHECK_EQ(h.top(), 5);
    h.pop();
    CHECK_EQ(h.top(), 3);
    h.push(7);
    CHECK_EQ(h.top(), 7);
    h.pop();
    h.pop();
    CHECK_EQ(h.top(), 1);
    h.pop();
    CHECK_EQ(h.empty(), true);
    CHECK_EQ(h.size(), 0u);
}

TEST("Heap: kivétel üres kupacnál") {
    Heap<int> h;
    CHECK_EXC(std::out_of_range, h.top());
    CHECK_EXC(std::out_of_range, (h.pop(), 0));
    h.push(1);
    CHECK_EQ(h.top(), 1);
    h.pop();
    CHECK_EXC(std::out_of_range, h.top());
    CHECK_EXC(std::out_of_range, (h.pop(), 0));
}

TEST("Heap: véletlen műveletsor, kupac-tulajdonság minden lépés után") {
    Heap<int> h;
    std::priority_queue<int> ref;
    std::mt19937 gen(55);
    for (int step = 0; step < 3000; ++step) {
        CAPTURE(step);
        if (ref.empty() || gen() % 3 != 0) {
            int x = static_cast<int>(gen() % 1000);
            h.push(x);
            ref.push(x);
        } else {
            h.pop();
            ref.pop();
        }
        CHECK_EQ(h.size(), ref.size());
        CHECK_EQ(heapViolation(h.data(), h.data().size()), -1);
        if (!ref.empty()) CHECK_EQ(h.top(), ref.top());
    }
}

TEST("Heap: építés vektorból") {
    std::vector<int> v = randomVector(1000, 0, 100000, 77);
    Heap<int> h(v);
    CHECK_EQ(h.size(), v.size());
    CHECK_EQ(heapViolation(h.data(), h.data().size()), -1);
    CHECK_EQ(samePermutation(h.data(), v), true);

    std::vector<int> sortedDesc = v;
    std::sort(sortedDesc.begin(), sortedDesc.end(), std::greater<int>());
    std::vector<int> popped;
    while (!h.empty() && popped.size() <= v.size()) {
        popped.push_back(h.top());
        h.pop();
    }
    CHECK_EQ(firstMismatch(popped, sortedDesc), -1);
}

TEST("Heap: minimum-kupac (std::greater) és szövegek") {
    Heap<int, std::greater<int>> minHeap;
    for (int x : {8, 3, 10, 1, 6, 14, 4})
        minHeap.push(x);
    CHECK_EQ(heapViolation(minHeap.data(), minHeap.data().size(), std::greater<int>()), -1);
    std::vector<int> order;
    while (!minHeap.empty() && order.size() < 10) {
        order.push_back(minHeap.top());
        minHeap.pop();
    }
    CHECK_EQ(toStr(order), "[1, 3, 4, 6, 8, 10, 14]");

    Heap<std::string> words(std::vector<std::string>{"dio", "alma", "eper", "citrom"});
    CHECK_EQ(words.top(), std::string("eper"));
    words.pop();
    CHECK_EQ(words.top(), std::string("dio"));
}

// ---------------------------------------------------------------------------
//  A k legnagyobb elem
// ---------------------------------------------------------------------------
TEST("kLargest: kis példák") {
    const std::vector<int> v{3, 1, 5, 12, 2, 11};
    CHECK_EQ(toStr(kLargest(v, 3)), "[12, 11, 5]");
    CHECK_EQ(toStr(kLargest(v, 1)), "[12]");
    CHECK_EQ(toStr(kLargest(v, 0)), "[]");
    CHECK_EQ(toStr(kLargest(v, 6)), "[12, 11, 5, 3, 2, 1]");
    CHECK_EQ(toStr(kLargest(v, 100)), "[12, 11, 5, 3, 2, 1]");
    CHECK_EQ(toStr(kLargest(std::vector<int>{5, 5, 1, 5}, 2)), "[5, 5]");
    CHECK_EQ(toStr(kLargest(std::vector<int>{}, 3)), "[]");
}

TEST("kLargest: véletlen vektorok") {
    for (unsigned seed = 1; seed <= 30; ++seed) {
        const std::vector<int> v = randomVector(seed * 41, -1000, 1000, seed + 600);
        std::vector<int> sortedDesc = v;
        std::sort(sortedDesc.begin(), sortedDesc.end(), std::greater<int>());
        std::size_t k = seed * 5 % (v.size() + 1);
        std::vector<int> expected(sortedDesc.begin(), sortedDesc.begin() + k);
        CAPTURE(seed);
        CAPTURE(k);
        CHECK_EQ(firstMismatch(kLargest(v, k), expected), -1);
    }
}

WOODPECKER_TEST_MAIN(-1, -1)
