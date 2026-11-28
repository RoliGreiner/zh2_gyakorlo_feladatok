#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "woodpecker.hpp"
#include "radix_sort.hpp"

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

inline std::vector<std::uint32_t> randomU32(std::size_t n, std::uint32_t maxValue, unsigned seed) {
    std::mt19937 gen(seed);
    std::uniform_int_distribution<std::uint32_t> dist(0, maxValue);
    std::vector<std::uint32_t> v(n);
    for (auto& x : v) x = dist(gen);
    return v;
}

// Hány jegyű x a base alapú számrendszerben (a 0 egyjegyű).
inline int digitCount(std::uint32_t x, std::uint32_t base) {
    int d = 1;
    std::uint64_t p = base;
    while (p <= x) {
        ++d;
        p *= base;
    }
    return d;
}

inline std::vector<std::string> randomStrings(std::size_t n, std::size_t minLen, std::size_t maxLen,
                                              const std::string& alphabet, unsigned seed) {
    std::mt19937 gen(seed);
    std::uniform_int_distribution<std::size_t> len(minLen, maxLen);
    std::uniform_int_distribution<std::size_t> ch(0, alphabet.size() - 1);
    std::vector<std::string> v(n);
    for (auto& s : v) {
        s.resize(len(gen));
        for (auto& c : s) c = alphabet[ch(gen)];
    }
    return v;
}

inline std::vector<int> ids(const std::vector<Date>& v) {
    std::vector<int> r;
    for (const Date& d : v) r.push_back(d.id);
    return r;
}

} // namespace helper

using namespace helper;

// ---------------------------------------------------------------------------
//  Tetszőleges alapú LSD radix sort
// ---------------------------------------------------------------------------
TEST("radixSortBase: 10-es alap, kis példa") {
    std::vector<std::uint32_t> v{170, 45, 75, 90, 802, 24, 2, 66};
    int passes = radixSortBase(v, 10);
    CHECK_EQ(toStr(v), "[2, 24, 45, 66, 75, 90, 170, 802]");
    CHECK_EQ(passes, 3);
}

TEST("radixSortBase: a menetek száma különböző alapokban") {
    const std::vector<std::uint32_t> base{170, 45, 75, 90, 802, 24, 2, 66};
    std::vector<std::uint32_t> v = base;
    CHECK_EQ(radixSortBase(v, 2), 10);     // 802 = 1100100010 (2)
    CHECK_EQ(toStr(v), "[2, 24, 45, 66, 75, 90, 170, 802]");
    v = base;
    CHECK_EQ(radixSortBase(v, 16), 3);     // 802 = 322 (16)
    v = base;
    CHECK_EQ(radixSortBase(v, 1000), 1);
    CHECK_EQ(toStr(v), "[2, 24, 45, 66, 75, 90, 170, 802]");

    std::vector<std::uint32_t> a{26, 5};
    CHECK_EQ(radixSortBase(a, 3), 3);      // 26 = 222 (3)
    std::vector<std::uint32_t> b{27, 5};
    CHECK_EQ(radixSortBase(b, 3), 4);      // 27 = 1000 (3)
    std::vector<std::uint32_t> zeros{0, 0, 0};
    CHECK_EQ(radixSortBase(zeros, 10), 1);
    std::vector<std::uint32_t> empty;
    CHECK_EQ(radixSortBase(empty, 10), 0);
}

TEST("radixSortBase: a legnagyobb 32 bites szám (túlcsordulás!)") {
    const std::vector<std::uint32_t> base{4294967295u, 0u, 1000000000u, 123456789u, 4000000000u};
    const std::string sorted = "[0, 123456789, 1000000000, 4000000000, 4294967295]";
    std::vector<std::uint32_t> v = base;
    CHECK_EQ(radixSortBase(v, 10), 10);
    CHECK_EQ(toStr(v), sorted);
    v = base;
    CHECK_EQ(radixSortBase(v, 16), 8);
    CHECK_EQ(toStr(v), sorted);
    v = base;
    CHECK_EQ(radixSortBase(v, 256), 4);
    CHECK_EQ(toStr(v), sorted);
    v = base;
    CHECK_EQ(radixSortBase(v, 65536), 2);
    CHECK_EQ(toStr(v), sorted);
    v = base;
    CHECK_EQ(radixSortBase(v, 7), 12);
    CHECK_EQ(toStr(v), sorted);
}

TEST("radixSortBase: hibás alap") {
    std::vector<std::uint32_t> v{3, 1, 2};
    CHECK_EXC(std::invalid_argument, radixSortBase(v, 0));
    CHECK_EXC(std::invalid_argument, radixSortBase(v, 1));
    CHECK_EXC(std::invalid_argument, radixSortBase(v, 65537));
}

TEST("radixSortBase: véletlen vektorok, sokféle alap") {
    const std::uint32_t bases[] = {2, 3, 7, 10, 16, 100, 256, 1000, 65536};
    unsigned seed = 1;
    for (std::uint32_t b : bases) {
        for (std::uint32_t maxValue : {50u, 100000u, 4294967295u}) {
            std::vector<std::uint32_t> v = randomU32(300 + seed * 7, maxValue, seed);
            std::vector<std::uint32_t> ref = v;
            std::sort(ref.begin(), ref.end());
            int expectedPasses = digitCount(ref.back(), b);
            int passes = radixSortBase(v, b);
            CAPTURE(b);
            CAPTURE(maxValue);
            CHECK_EQ(firstMismatch(v, ref), -1);
            CHECK_EQ(passes, expectedPasses);
            ++seed;
        }
    }
}

TEST("radixSortBase: nagy bemenet (hatékonyság)") {
    std::vector<std::uint32_t> v = randomU32(500000, 4294967295u, 2024);
    std::vector<std::uint32_t> w = v;
    std::vector<std::uint32_t> ref = v;
    std::sort(ref.begin(), ref.end());
    MEASURE("radixSortBase 500000 elem, 256-os alap", 1000ms) {
        radixSortBase(v, 256);
    }
    MEASURE("radixSortBase 500000 elem, 65536-os alap", 1000ms) {
        radixSortBase(w, 65536);
    }
    CHECK_EQ(firstMismatch(v, ref), -1);
    CHECK_EQ(firstMismatch(w, ref), -1);
}

// ---------------------------------------------------------------------------
//  Azonos hosszú sztringek: LSD
// ---------------------------------------------------------------------------
TEST("lsdSortStrings: kis példa") {
    std::vector<std::string> v{"dab", "cab", "fad", "bad", "dad", "ebb",
                               "ace", "add", "fed", "bed", "fee", "bee"};
    lsdSortStrings(v);
    CHECK_EQ(toStr(v), "[ace, add, bad, bed, bee, cab, dab, dad, ebb, fad, fed, fee]");

    std::vector<std::string> empty;
    lsdSortStrings(empty);
    CHECK_EQ(empty.size(), 0u);

    std::vector<std::string> plates{"KLM-123", "ABC-999", "KLM-122", "ABC-100", "XYZ-001"};
    lsdSortStrings(plates);
    CHECK_EQ(toStr(plates), "[ABC-100, ABC-999, KLM-122, KLM-123, XYZ-001]");
}

TEST("lsdSortStrings: véletlen sztringek") {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        std::size_t len = seed % 8;  // 0..7 hosszú sztringek
        std::vector<std::string> v =
            randomStrings(200 + seed * 13, len, len, "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-", seed);
        std::vector<std::string> ref = v;
        std::sort(ref.begin(), ref.end());
        lsdSortStrings(v);
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(v, ref), -1);
    }
}

TEST("lsdSortStrings: eltérő hosszúságú sztringek") {
    std::vector<std::string> v{"abc", "ab", "abd"};
    CHECK_EXC(std::invalid_argument, lsdSortStrings(v));
    std::vector<std::string> w{"a", "b", ""};
    CHECK_EXC(std::invalid_argument, lsdSortStrings(w));
}

// ---------------------------------------------------------------------------
//  Tetszőleges hosszú sztringek: MSD
// ---------------------------------------------------------------------------
TEST("msdSortStrings: kis példa") {
    std::vector<std::string> v{"she", "sells", "seashells", "by", "the", "sea", "shore",
                               "the", "shells", "she", "sells", "are", "surely", "seashells"};
    msdSortStrings(v);
    CHECK_EQ(toStr(v), "[are, by, sea, seashells, seashells, sells, sells, she, she, shells, "
                       "shore, surely, the, the]");
}

TEST("msdSortStrings: prefixek és üres sztring") {
    std::vector<std::string> v{"abc", "ab", "", "a", "abcd", "b", "ab", ""};
    msdSortStrings(v);
    CHECK_EQ(toStr(v), "[, , a, ab, ab, abc, abcd, b]");

    std::vector<std::string> one{"x"};
    msdSortStrings(one);
    CHECK_EQ(toStr(one), "[x]");

    std::vector<std::string> empty;
    msdSortStrings(empty);
    CHECK_EQ(empty.size(), 0u);
}

TEST("msdSortStrings: véletlen sztringek") {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        // kis ábécé -> sok közös prefix
        std::vector<std::string> v = randomStrings(300 + seed * 11, 0, 12, "abc", seed + 100);
        std::vector<std::string> ref = v;
        std::sort(ref.begin(), ref.end());
        msdSortStrings(v);
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(v, ref), -1);
    }
    std::string printable;
    for (char c = 32; c < 127; ++c) printable += c;
    for (unsigned seed = 1; seed <= 10; ++seed) {
        std::vector<std::string> v = randomStrings(500, 0, 20, printable, seed + 200);
        std::vector<std::string> ref = v;
        std::sort(ref.begin(), ref.end());
        msdSortStrings(v);
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(v, ref), -1);
    }
}

TEST("msdSortStrings: nagy bemenet (hatékonyság)") {
    std::vector<std::string> v = randomStrings(100000, 1, 15, "abcdefghijklmnopqrstuvwxyz", 777);
    std::vector<std::string> ref = v;
    std::sort(ref.begin(), ref.end());
    MEASURE("msdSortStrings 100000 sztring", 2000ms) {
        msdSortStrings(v);
    }
    CHECK_EQ(firstMismatch(v, ref), -1);
}

// ---------------------------------------------------------------------------
//  Több kulcs szerinti rendezés: dátumok
// ---------------------------------------------------------------------------
TEST("sortDates: kis példa") {
    std::vector<Date> v{
        {2024, 3, 15, 1}, {1999, 12, 31, 2}, {2024, 3, 2, 3},
        {2000, 1, 1, 4},  {2024, 1, 20, 5},  {1999, 12, 30, 6},
    };
    sortDates(v);
    CHECK_EQ(toStr(ids(v)), "[6, 2, 4, 5, 3, 1]");

    std::vector<Date> empty;
    sortDates(empty);
    CHECK_EQ(empty.size(), 0u);
}

TEST("sortDates: stabilitás és véletlen dátumok") {
    std::mt19937 gen(31);
    for (int round = 0; round < 10; ++round) {
        std::vector<Date> v(1000);
        for (int i = 0; i < 1000; ++i) {
            // kevés különböző érték -> sok egyforma dátum
            v[i] = Date{2000 + static_cast<int>(gen() % 3), 1 + static_cast<int>(gen() % 2),
                        1 + static_cast<int>(gen() % 3), i};
        }
        std::vector<Date> ref = v;
        std::stable_sort(ref.begin(), ref.end(), [](const Date& a, const Date& b) {
            if (a.year != b.year) return a.year < b.year;
            if (a.month != b.month) return a.month < b.month;
            return a.day < b.day;
        });
        sortDates(v);
        CAPTURE(round);
        CHECK_EQ(firstMismatch(ids(v), ids(ref)), -1);
    }
    std::vector<Date> full(5000);
    for (int i = 0; i < 5000; ++i)
        full[i] = Date{1900 + static_cast<int>(gen() % 200), 1 + static_cast<int>(gen() % 12),
                       1 + static_cast<int>(gen() % 31), i};
    std::vector<Date> ref = full;
    std::stable_sort(ref.begin(), ref.end(), [](const Date& a, const Date& b) {
        if (a.year != b.year) return a.year < b.year;
        if (a.month != b.month) return a.month < b.month;
        return a.day < b.day;
    });
    sortDates(full);
    CHECK_EQ(firstMismatch(ids(full), ids(ref)), -1);
}

TEST("sortDates: érvénytelen mező") {
    std::vector<Date> ok{{2000, 5, 5, 1}, {1900, 1, 1, 2}, {2099, 12, 31, 3}};
    sortDates(ok);
    CHECK_EQ(toStr(ids(ok)), "[2, 1, 3]");
    std::vector<std::vector<Date>> bad{
        {{1899, 5, 5, 1}}, {{2100, 5, 5, 1}}, {{2000, 0, 5, 1}},
        {{2000, 13, 5, 1}}, {{2000, 5, 0, 1}}, {{2000, 5, 32, 1}},
    };
    for (std::size_t i = 0; i < bad.size(); ++i) {
        CAPTURE(i);
        CHECK_EXC(std::out_of_range, sortDates(bad[i]));
    }
}

WOODPECKER_TEST_MAIN(-1, -1)
