#include <algorithm>
#include <climits>
#include <cstddef>
#include <map>
#include <random>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "woodpecker.hpp"
#include "sort_and_hash.hpp"

// ---------------------------------------------------------------------------
//  Segédfüggvények és referencia-megoldások a tesztekhez (nem kell módosítani).
//  A tesztkód használhat std::sort-ot és std::map-et, a megoldás nem!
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

inline std::string groupsToStr(const std::vector<std::vector<std::string>>& g) {
    std::string s = "[";
    for (std::size_t i = 0; i < g.size(); ++i) {
        if (i > 0) s += ", ";
        s += toStr(g[i]);
    }
    return s + "]";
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

inline std::vector<std::string> randomWords(std::size_t n, std::size_t minLen, std::size_t maxLen,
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

inline std::vector<int> refSortByFrequency(const std::vector<int>& v) {
    std::unordered_map<int, std::pair<int, std::size_t>> info;  // érték -> (gyakoriság, első index)
    std::vector<int> distinct;
    for (std::size_t i = 0; i < v.size(); ++i) {
        auto it = info.find(v[i]);
        if (it == info.end()) {
            info[v[i]] = {1, i};
            distinct.push_back(v[i]);
        } else {
            ++it->second.first;
        }
    }
    std::stable_sort(distinct.begin(), distinct.end(),
                     [&](int a, int b) { return info[a].first > info[b].first; });
    std::vector<int> out;
    for (int x : distinct) out.insert(out.end(), static_cast<std::size_t>(info[x].first), x);
    return out;
}

inline std::vector<std::vector<std::string>> refGroups(const std::vector<std::string>& words) {
    std::map<std::string, std::size_t> index;
    std::vector<std::vector<std::string>> groups;
    for (const auto& w : words) {
        std::string key = w;
        std::sort(key.begin(), key.end());
        auto it = index.find(key);
        if (it == index.end()) {
            index[key] = groups.size();
            groups.push_back({w});
        } else {
            groups[it->second].push_back(w);
        }
    }
    return groups;
}

inline std::size_t refLongestRun(const std::vector<int>& v) {
    std::set<long long> s(v.begin(), v.end());
    std::size_t best = 0, cur = 0;
    long long prev = 0;
    for (long long x : s) {
        cur = (cur > 0 && x == prev + 1) ? cur + 1 : 1;
        best = std::max(best, cur);
        prev = x;
    }
    return best;
}

inline std::vector<std::string> refTopK(const std::vector<std::string>& words, std::size_t k) {
    std::map<std::string, int> cnt;
    for (const auto& w : words) ++cnt[w];
    std::vector<std::pair<int, std::string>> v;
    for (const auto& [w, c] : cnt) v.push_back({-c, w});
    std::sort(v.begin(), v.end());
    std::vector<std::string> out;
    for (std::size_t i = 0; i < v.size() && i < k; ++i) out.push_back(v[i].second);
    return out;
}

} // namespace helper

using namespace helper;

// ---------------------------------------------------------------------------
//  1. Gyakoriság szerinti rendezés
// ---------------------------------------------------------------------------
TEST("sortByFrequency: kis példák") {
    CHECK_EQ(toStr(sortByFrequency({4, 6, 2, 6, 4, 4, 8})), "[4, 4, 4, 6, 6, 2, 8]");
    CHECK_EQ(toStr(sortByFrequency({3, 1, 3, 1, 2})), "[3, 3, 1, 1, 2]");
    CHECK_EQ(toStr(sortByFrequency({1, 2, 3})), "[1, 2, 3]");
    CHECK_EQ(toStr(sortByFrequency({5, 7, 7, 5, 9, 9, 9})), "[9, 9, 9, 5, 5, 7, 7]");
    CHECK_EQ(toStr(sortByFrequency({-1, 0, -1})), "[-1, -1, 0]");
    CHECK_EQ(toStr(sortByFrequency({42})), "[42]");
    CHECK_EQ(toStr(sortByFrequency({})), "[]");
}

TEST("sortByFrequency: véletlen vektorok") {
    for (unsigned seed = 1; seed <= 30; ++seed) {
        const std::vector<int> v = randomVector(seed * 20, -static_cast<int>(seed), static_cast<int>(seed) * 3, seed);
        CAPTURE(seed);
        CHECK_EQ(firstMismatch(sortByFrequency(v), refSortByFrequency(v)), -1);
    }
}

TEST("sortByFrequency: nagy bemenet (hatékonyság)") {
    std::vector<int> v = randomVector(50000, 0, 1000000000, 404);   // szinte mind különböző
    std::vector<int> few = randomVector(10000, 0, 50, 405);         // néhány gyakori érték
    v.insert(v.end(), few.begin(), few.end());
    std::vector<int> ref = refSortByFrequency(v);
    std::vector<int> got;
    MEASURE("sortByFrequency 60000 elem", 500ms) {
        got = sortByFrequency(v);
    }
    CHECK_EQ(firstMismatch(got, ref), -1);
}

// ---------------------------------------------------------------------------
//  2. Anagrammák
// ---------------------------------------------------------------------------
TEST("anagramKey") {
    CHECK_EQ(anagramKey("listen"), std::string("eilnst"));
    CHECK_EQ(anagramKey("silent"), std::string("eilnst"));
    CHECK_EQ(anagramKey("banana"), std::string("aaabnn"));
    CHECK_EQ(anagramKey("zyxa"), std::string("axyz"));
    CHECK_EQ(anagramKey("q"), std::string("q"));
    CHECK_EQ(anagramKey(""), std::string(""));
    CHECK_EXC(std::invalid_argument, anagramKey("Alma"));
    CHECK_EXC(std::invalid_argument, anagramKey("ab c"));
    CHECK_EXC(std::invalid_argument, anagramKey("abc1"));
}

TEST("groupAnagrams: kis példák") {
    CHECK_EQ(groupsToStr(groupAnagrams({"eat", "tea", "tan", "ate", "nat", "bat"})),
             "[[eat, tea, ate], [tan, nat], [bat]]");
    CHECK_EQ(groupsToStr(groupAnagrams({"abc", "abc", "cab", "x"})), "[[abc, abc, cab], [x]]");
    CHECK_EQ(groupsToStr(groupAnagrams({"ab", "abb", "ba", "bab"})), "[[ab, ba], [abb, bab]]");
    CHECK_EQ(groupsToStr(groupAnagrams({"", "a", ""})), "[[, ], [a]]");
    CHECK_EQ(groupsToStr(groupAnagrams({})), "[]");
}

TEST("groupAnagrams: véletlen szavak") {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        const std::vector<std::string> words = randomWords(200 + seed * 10, 0, 5, "abcd", seed + 50);
        CAPTURE(seed);
        CHECK_EQ(groupsToStr(groupAnagrams(words)), groupsToStr(refGroups(words)));
    }
}

TEST("groupAnagrams: hibás szó") {
    CHECK_EXC(std::invalid_argument, groupAnagrams({"abc", "aBc"}));
    CHECK_EXC(std::invalid_argument, groupAnagrams({"ok", "nem-ok"}));
}

// ---------------------------------------------------------------------------
//  3. Leghosszabb egymást követő számsorozat
// ---------------------------------------------------------------------------
TEST("longestRunSorting: kis példák") {
    CHECK_EQ(longestRunSorting({100, 4, 200, 1, 3, 2}), 4u);
    CHECK_EQ(longestRunSorting({}), 0u);
    CHECK_EQ(longestRunSorting({7}), 1u);
    CHECK_EQ(longestRunSorting({1, 2, 2, 3}), 3u);
    CHECK_EQ(longestRunSorting({0, -1, -2, 5, 6}), 3u);
    CHECK_EQ(longestRunSorting({10, 30, 20}), 1u);
    CHECK_EQ(longestRunSorting({INT_MAX, INT_MIN, INT_MAX - 1}), 2u);
    CHECK_EQ(longestRunSorting({INT_MIN, INT_MIN + 1, INT_MAX}), 2u);
}

TEST("longestRunHashing: kis példák") {
    CHECK_EQ(longestRunHashing({100, 4, 200, 1, 3, 2}), 4u);
    CHECK_EQ(longestRunHashing({}), 0u);
    CHECK_EQ(longestRunHashing({7}), 1u);
    CHECK_EQ(longestRunHashing({1, 2, 2, 3}), 3u);
    CHECK_EQ(longestRunHashing({0, -1, -2, 5, 6}), 3u);
    CHECK_EQ(longestRunHashing({10, 30, 20}), 1u);
    CHECK_EQ(longestRunHashing({INT_MAX, INT_MIN, INT_MAX - 1}), 2u);
    CHECK_EQ(longestRunHashing({INT_MIN, INT_MIN + 1, INT_MAX}), 2u);
}

TEST("longestRun: véletlen vektorok, mindkét megoldás") {
    for (unsigned seed = 1; seed <= 40; ++seed) {
        const std::vector<int> v = randomVector(seed * 15, -static_cast<int>(seed) * 5, static_cast<int>(seed) * 5, seed + 300);
        std::size_t expected = refLongestRun(v);
        CAPTURE(seed);
        CHECK_EQ(longestRunSorting(v), expected);
        CHECK_EQ(longestRunHashing(v), expected);
    }
}

TEST("longestRunHashing: hatékonyság") {
    std::vector<int> v(10000);
    for (int i = 0; i < 10000; ++i) v[i] = i * 3 % 10000;  // 0..9999 összekeverve
    v.push_back(20000);
    std::size_t got = 0;
    MEASURE("longestRunHashing 10001 elem", 100ms) {
        got = longestRunHashing(v);
    }
    CHECK_EQ(got, 10000u);
}

// ---------------------------------------------------------------------------
//  4. A k leggyakoribb szó
// ---------------------------------------------------------------------------
TEST("topKFrequent: kis példák") {
    const std::vector<std::string> a{"i", "love", "leetcode", "i", "love", "coding"};
    CHECK_EQ(toStr(topKFrequent(a, 2)), "[i, love]");
    CHECK_EQ(toStr(topKFrequent(a, 3)), "[i, love, coding]");
    CHECK_EQ(toStr(topKFrequent(a, 10)), "[i, love, coding, leetcode]");
    CHECK_EQ(toStr(topKFrequent(a, 0)), "[]");

    const std::vector<std::string> b{"the", "day", "is", "sunny", "the", "the",
                                     "the", "sunny", "is", "is"};
    CHECK_EQ(toStr(topKFrequent(b, 4)), "[the, is, sunny, day]");
    CHECK_EQ(toStr(topKFrequent({}, 3)), "[]");
}

TEST("topKFrequent: véletlen szavak") {
    for (unsigned seed = 1; seed <= 20; ++seed) {
        const std::vector<std::string> words = randomWords(300 + seed * 20, 1, 3, "abc", seed + 700);
        std::size_t k = seed % 12;
        CAPTURE(seed);
        CAPTURE(k);
        CHECK_EQ(firstMismatch(topKFrequent(words, k), refTopK(words, k)), -1);
    }
}

TEST("topKFrequent: nagy bemenet (hatékonyság)") {
    const std::vector<std::string> words = randomWords(40000, 1, 5, "abcdefgh", 999);
    std::vector<std::string> ref = refTopK(words, 100);
    std::vector<std::string> got;
    MEASURE("topKFrequent 40000 szó", 500ms) {
        got = topKFrequent(words, 100);
    }
    CHECK_EQ(firstMismatch(got, ref), -1);
}

WOODPECKER_TEST_MAIN(-1, -1)
