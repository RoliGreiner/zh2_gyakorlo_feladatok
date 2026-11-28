#include <cstddef>
#include <random>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "woodpecker.hpp"
#include "hash_map.hpp"

// ---------------------------------------------------------------------------
//  Segédeszközök a tesztekhez (nem kell módosítani)
// ---------------------------------------------------------------------------
namespace helper {

// Minden kulcsot ugyanabba a vödörbe tesz: csupa ütközés.
struct ConstantHash {
    std::size_t operator()(int) const { return 42; }
};

// Csak 4 különböző hasítóértéket ad.
struct Mod4Hash {
    std::size_t operator()(int x) const { return static_cast<std::size_t>(((x % 4) + 4) % 4); }
};

} // namespace helper

using namespace helper;

// ---------------------------------------------------------------------------
//  Alapműveletek
// ---------------------------------------------------------------------------
TEST("insert, find, contains") {
    HashMap<int, std::string> m;
    CHECK_EQ(m.size(), 0u);
    CHECK_EQ(m.find(1) == nullptr, true);
    CHECK_EQ(m.contains(1), false);

    CHECK_EQ(m.insert(1, "egy"), true);
    CHECK_EQ(m.insert(2, "ketto"), true);
    CHECK_EQ(m.insert(-7, "minusz het"), true);
    CHECK_EQ(m.size(), 3u);

    CHECK_EQ(m.contains(1), true);
    CHECK_EQ(m.contains(2), true);
    CHECK_EQ(m.contains(-7), true);
    CHECK_EQ(m.contains(3), false);

    const std::string* p = m.find(2);
    CHECK_EQ(p != nullptr, true);
    CHECK_EQ(*p, std::string("ketto"));

    // Létező kulcs: nem írja felül
    CHECK_EQ(m.insert(1, "masik"), false);
    CHECK_EQ(m.size(), 3u);
    CHECK_EQ(m.find(1) != nullptr, true);
    CHECK_EQ(*m.find(1), std::string("egy"));
}

TEST("erase") {
    HashMap<int, int> m;
    for (int i = 0; i < 5; ++i) m.insert(i, i * i);
    CHECK_EQ(m.size(), 5u);

    CHECK_EQ(m.erase(2), true);
    CHECK_EQ(m.size(), 4u);
    CHECK_EQ(m.contains(2), false);
    CHECK_EQ(m.find(2) == nullptr, true);
    CHECK_EQ(m.erase(2), false);
    CHECK_EQ(m.erase(100), false);
    CHECK_EQ(m.size(), 4u);

    CHECK_EQ(m.contains(0), true);
    CHECK_EQ(m.contains(1), true);
    CHECK_EQ(m.contains(3), true);
    CHECK_EQ(m.contains(4), true);

    // Újra beszúrható
    CHECK_EQ(m.insert(2, 222), true);
    CHECK_EQ(m.size(), 5u);
    CHECK_EQ(m.find(2) != nullptr, true);
    CHECK_EQ(*m.find(2), 222);
}

TEST("find: módosítás a mutatón keresztül, const változat") {
    HashMap<std::string, int> m;
    m.insert("alma", 1);
    m.insert("korte", 2);

    int* p = m.find("alma");
    CHECK_EQ(p != nullptr, true);
    if (p != nullptr) *p = 100;

    const HashMap<std::string, int>& cm = m;
    const int* cp = cm.find("alma");
    CHECK_EQ(cp != nullptr, true);
    CHECK_EQ(*cp, 100);
    CHECK_EQ(cm.find("szilva") == nullptr, true);
    CHECK_EQ(cm.contains("korte"), true);
}

TEST("operator[]: beszúrás alapértékkel, szógyakoriság") {
    HashMap<std::string, int> m;
    CHECK_EQ(m["nincs"], 0);  // beszúrja 0-val
    CHECK_EQ(m.size(), 1u);
    CHECK_EQ(m.contains("nincs"), true);

    m["x"] = 5;
    m["x"] += 2;
    CHECK_EQ(m["x"], 7);
    CHECK_EQ(m.size(), 2u);

    HashMap<std::string, int> freq;
    std::istringstream text("a b a c b a d a");
    std::string word;
    while (text >> word) ++freq[word];
    CHECK_EQ(freq.size(), 4u);
    CHECK_EQ(freq["a"], 4);
    CHECK_EQ(freq["b"], 2);
    CHECK_EQ(freq["c"], 1);
    CHECK_EQ(freq["d"], 1);
}

// ---------------------------------------------------------------------------
//  Ütközések
// ---------------------------------------------------------------------------
TEST("Ütközések: minden kulcs ugyanabba a vödörbe kerül") {
    HashMap<int, int, ConstantHash> m;
    for (int i = 0; i < 100; ++i) CHECK_EQ(m.insert(i, -i), true);
    CHECK_EQ(m.size(), 100u);
    for (int i = 0; i < 100; ++i) {
        CAPTURE(i);
        CHECK_EQ(m.find(i) != nullptr, true);
        CHECK_EQ(*m.find(i), -i);
    }
    for (int i = 0; i < 100; i += 2) CHECK_EQ(m.erase(i), true);
    CHECK_EQ(m.size(), 50u);
    for (int i = 0; i < 100; ++i) {
        CAPTURE(i);
        CHECK_EQ(m.contains(i), i % 2 == 1);
    }
}

TEST("Ütközések: kevés hasítóérték, negatív kulcsok") {
    HashMap<int, int, Mod4Hash> m;
    for (int i = -50; i <= 50; ++i) m.insert(i, i * 10);
    CHECK_EQ(m.size(), 101u);
    for (int i = -50; i <= 50; ++i) {
        CAPTURE(i);
        CHECK_EQ(m.find(i) != nullptr, true);
        CHECK_EQ(*m.find(i), i * 10);
    }
    CHECK_EQ(m.contains(51), false);
    CHECK_EQ(m.contains(-51), false);
}

// ---------------------------------------------------------------------------
//  Újrahasítás
// ---------------------------------------------------------------------------
TEST("Újrahasítás: a vödrök száma duplázódik") {
    HashMap<int, int> m;  // 8 vödör
    CHECK_EQ(m.bucketCount(), 8u);
    for (int i = 1; i <= 8; ++i) m.insert(i, i);
    CHECK_EQ(m.bucketCount(), 8u);  // 8 / 8 = 1.0 még nem lépi túl
    m.insert(9, 9);
    CHECK_EQ(m.bucketCount(), 16u);
    for (int i = 10; i <= 1000; ++i) {
        m.insert(i, i);
        CAPTURE(i);
        CHECK_LE(m.loadFactor(), (HashMap<int, int>::MAX_LOAD_FACTOR));
    }
    CHECK_EQ(m.bucketCount(), 1024u);
    CHECK_EQ(m.size(), 1000u);
    for (int i = 1; i <= 1000; ++i) {
        CAPTURE(i);
        CHECK_EQ(m.find(i) != nullptr, true);
        CHECK_EQ(*m.find(i), i);
    }
}

TEST("Újrahasítás: egyedi kezdőméret, operator[] is újrahasíthat") {
    HashMap<int, int> m(1);
    CHECK_EQ(m.bucketCount(), 1u);
    m.insert(10, 1);
    CHECK_EQ(m.bucketCount(), 1u);
    m.insert(20, 2);
    CHECK_EQ(m.bucketCount(), 2u);
    m[30] = 3;
    CHECK_EQ(m.bucketCount(), 4u);
    m[40] = 4;
    CHECK_EQ(m.bucketCount(), 4u);
    m[50] = 5;
    CHECK_EQ(m.bucketCount(), 8u);
    m.insert(10, 999);  // nem új kulcs: nincs változás
    CHECK_EQ(m.size(), 5u);
    CHECK_EQ(m.bucketCount(), 8u);
    CHECK_EQ(m[10] + m[20] + m[30] + m[40] + m[50], 15);
}

// ---------------------------------------------------------------------------
//  Vegyes, nagy tesztek
// ---------------------------------------------------------------------------
TEST("Véletlen műveletsor (összevetés std::unordered_map-pel)") {
    HashMap<int, int> m;
    std::unordered_map<int, int> ref;
    std::mt19937 gen(2025);
    for (int step = 0; step < 20000; ++step) {
        int key = static_cast<int>(gen() % 2000) - 1000;
        int op = static_cast<int>(gen() % 4);
        CAPTURE(step);
        if (op == 0) {
            bool expected = ref.insert({key, step}).second;
            CHECK_EQ(m.insert(key, step), expected);
        } else if (op == 1) {
            bool expected = ref.erase(key) > 0;
            CHECK_EQ(m.erase(key), expected);
        } else if (op == 2) {
            auto it = ref.find(key);
            const int* p = m.find(key);
            CHECK_EQ(p != nullptr, it != ref.end());
            if (p != nullptr && it != ref.end()) CHECK_EQ(*p, it->second);
        } else {
            ref[key] += 3;
            m[key] += 3;
            CHECK_EQ(m[key], ref[key]);
        }
        CHECK_EQ(m.size(), ref.size());
    }
}

TEST("Sok elem (hatékonyság)") {
    HashMap<int, int> m;
    const int N = 50000;
    bool allFound = true;
    MEASURE("50000 beszúrás + 50000 keresés + 25000 törlés", 1000ms) {
        for (int i = 0; i < N; ++i) m.insert(i * 7919, i);
        for (int i = 0; i < N; ++i) {
            const int* p = m.find(i * 7919);
            if (p == nullptr || *p != i) allFound = false;
        }
        for (int i = 0; i < N; i += 2) m.erase(i * 7919);
    }
    CHECK_EQ(allFound, true);
    CHECK_EQ(m.size(), static_cast<std::size_t>(N / 2));
}

WOODPECKER_TEST_MAIN(-1, -1)
