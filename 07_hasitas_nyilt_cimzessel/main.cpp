#include <cstddef>
#include <random>
#include <string>
#include <unordered_set>

#include "woodpecker.hpp"
#include "open_hash_set.hpp"

// ---------------------------------------------------------------------------
//  Segédeszközök a tesztekhez (nem kell módosítani)
// ---------------------------------------------------------------------------
namespace helper {

// h(x) = x  -> pontosan tudjuk, melyik cellába kerül az elem.
struct IdentityHash {
    std::size_t operator()(int x) const { return static_cast<std::size_t>(x); }
};

// Minden elem ugyanarra a kezdőcellára hasítódik.
struct ConstantHash {
    std::size_t operator()(int) const { return 3; }
};

} // namespace helper

using namespace helper;

// ---------------------------------------------------------------------------
//  Alapműveletek
// ---------------------------------------------------------------------------
TEST("insert és contains") {
    OpenHashSet<int> s;
    CHECK_EQ(s.size(), 0u);
    CHECK_EQ(s.contains(5), false);

    CHECK_EQ(s.insert(5), true);
    CHECK_EQ(s.insert(13), true);
    CHECK_EQ(s.insert(-2), true);
    CHECK_EQ(s.size(), 3u);
    CHECK_EQ(s.insert(5), false);
    CHECK_EQ(s.insert(-2), false);
    CHECK_EQ(s.size(), 3u);

    CHECK_EQ(s.contains(5), true);
    CHECK_EQ(s.contains(13), true);
    CHECK_EQ(s.contains(-2), true);
    CHECK_EQ(s.contains(6), false);
}

TEST("erase") {
    OpenHashSet<int> s;
    s.insert(1);
    s.insert(2);
    s.insert(3);
    CHECK_EQ(s.erase(2), true);
    CHECK_EQ(s.size(), 2u);
    CHECK_EQ(s.contains(2), false);
    CHECK_EQ(s.erase(2), false);
    CHECK_EQ(s.erase(42), false);
    CHECK_EQ(s.contains(1), true);
    CHECK_EQ(s.contains(3), true);
    CHECK_EQ(s.insert(2), true);
    CHECK_EQ(s.contains(2), true);
    CHECK_EQ(s.size(), 3u);
}

// ---------------------------------------------------------------------------
//  Ütközések és sírkövek
// ---------------------------------------------------------------------------
TEST("Ütközési lánc törlés után is bejárható (sírkövek)") {
    OpenHashSet<int, IdentityHash> s;  // kapacitás 8: 1, 9, 17 mind az 1-es cellára hasítódik
    CHECK_EQ(s.insert(1), true);   // 1. cella
    CHECK_EQ(s.insert(9), true);   // 2. cella
    CHECK_EQ(s.insert(17), true);  // 3. cella
    CHECK_EQ(s.capacity(), 8u);

    CHECK_EQ(s.erase(9), true);    // a 2. cella sírkő lesz
    CHECK_EQ(s.contains(17), true);  // a keresésnek át kell lépnie a sírkövön
    CHECK_EQ(s.contains(1), true);
    CHECK_EQ(s.contains(9), false);

    // A 17 még benne van, a sírkő mögött: nem szabad másodszor beszúrni!
    CHECK_EQ(s.insert(17), false);
    CHECK_EQ(s.size(), 2u);

    CHECK_EQ(s.erase(17), true);
    CHECK_EQ(s.contains(17), false);
    CHECK_EQ(s.size(), 1u);
}

TEST("Sírkő újrafelhasználása beszúráskor") {
    OpenHashSet<int, ConstantHash> s;
    CHECK_EQ(s.insert(10), true);
    CHECK_EQ(s.insert(20), true);
    CHECK_EQ(s.insert(30), true);
    CHECK_EQ(s.erase(10), true);
    CHECK_EQ(s.erase(20), true);
    CHECK_EQ(s.contains(30), true);
    CHECK_EQ(s.insert(30), false);
    CHECK_EQ(s.insert(40), true);
    CHECK_EQ(s.contains(40), true);
    CHECK_EQ(s.contains(30), true);
    CHECK_EQ(s.contains(10), false);
    CHECK_EQ(s.contains(20), false);
    CHECK_EQ(s.size(), 2u);
}

TEST("Körbefordulás a tábla végén") {
    OpenHashSet<int, IdentityHash> s;  // kapacitás 8
    CHECK_EQ(s.insert(7), true);   // 7. cella
    CHECK_EQ(s.insert(15), true);  // 7. foglalt -> 0. cella
    CHECK_EQ(s.insert(23), true);  // -> 1. cella
    CHECK_EQ(s.capacity(), 8u);
    CHECK_EQ(s.contains(15), true);
    CHECK_EQ(s.contains(23), true);
    CHECK_EQ(s.erase(7), true);
    CHECK_EQ(s.contains(15), true);
    CHECK_EQ(s.contains(23), true);
    CHECK_EQ(s.contains(31), false);
}

// ---------------------------------------------------------------------------
//  Újrahasítás
// ---------------------------------------------------------------------------
TEST("Újrahasítás: a kapacitás duplázódik") {
    OpenHashSet<int> s;
    for (int i = 1; i <= 4; ++i) s.insert(i);
    CHECK_EQ(s.capacity(), 8u);   // 4 elem / 8 cella = 0.5
    s.insert(5);
    CHECK_EQ(s.capacity(), 16u);
    s.insert(5);                  // már benne van: nincs újrahasítás
    CHECK_EQ(s.capacity(), 16u);
    for (int i = 6; i <= 1000; ++i) {
        s.insert(i * 31);
        CAPTURE(i);
        CHECK_LE(static_cast<double>(s.size()), static_cast<double>(s.capacity()) * 0.5);
    }
    CHECK_EQ(s.size(), 1000u);
    CHECK_EQ(s.capacity(), 2048u);
    for (int i = 1; i <= 5; ++i) CHECK_EQ(s.contains(i), true);
    for (int i = 6; i <= 1000; ++i) {
        CAPTURE(i);
        CHECK_EQ(s.contains(i * 31), true);
    }
}

TEST("Újrahasítás: egyedi kezdőkapacitás") {
    OpenHashSet<std::string> s(2);
    CHECK_EQ(s.capacity(), 2u);
    s.insert("a");
    CHECK_EQ(s.capacity(), 2u);
    s.insert("b");
    CHECK_EQ(s.capacity(), 4u);
    s.insert("c");
    CHECK_EQ(s.capacity(), 8u);
    CHECK_EQ(s.contains("a"), true);
    CHECK_EQ(s.contains("b"), true);
    CHECK_EQ(s.contains("c"), true);
    CHECK_EQ(s.contains("d"), false);
}

TEST("Sírkövek takarítása (nem nő a tábla, a keresés megáll)") {
    OpenHashSet<int> s;
    bool ok = true;
    MEASURE("100000 x (insert + erase)", 1000ms) {
        for (int i = 0; i < 100000; ++i) {
            if (!s.insert(i)) ok = false;
            if (!s.erase(i)) ok = false;
        }
    }
    CHECK_EQ(ok, true);
    CHECK_EQ(s.size(), 0u);
    CHECK_EQ(s.capacity(), 8u);
    CHECK_EQ(s.contains(-1), false);
    CHECK_EQ(s.contains(99999), false);
    for (int i = 0; i < 4; ++i) CHECK_EQ(s.insert(i), true);
    CHECK_EQ(s.capacity(), 8u);
}

TEST("Sírkövek takarítása nagy táblában") {
    OpenHashSet<int> s;
    for (int i = 0; i < 1000; ++i) s.insert(i);
    for (int i = 0; i < 1000; ++i) s.erase(i);
    CHECK_EQ(s.size(), 0u);
    CHECK_EQ(s.capacity(), 2048u);
    // Takarítás nélkül a tábla megtelne sírkövekkel, és minden keresés
    // a teljes táblát bejárná.
    bool ok = true;
    MEASURE("100000 x (insert + erase) 2048-as táblában", 500ms) {
        for (int i = 1000; i < 101000; ++i) {
            if (!s.insert(i)) ok = false;
            if (!s.erase(i)) ok = false;
        }
    }
    CHECK_EQ(ok, true);
    CHECK_EQ(s.size(), 0u);
    CHECK_EQ(s.capacity(), 2048u);
}

// ---------------------------------------------------------------------------
//  Vegyes, nagy teszt
// ---------------------------------------------------------------------------
TEST("Véletlen műveletsor (összevetés std::unordered_set-tel)") {
    OpenHashSet<int> s;
    std::unordered_set<int> ref;
    std::mt19937 gen(31415);
    for (int step = 0; step < 30000; ++step) {
        int x = static_cast<int>(gen() % 3000) - 1500;
        int op = static_cast<int>(gen() % 3);
        CAPTURE(step);
        CAPTURE(x);
        if (op == 0) CHECK_EQ(s.insert(x), ref.insert(x).second);
        else if (op == 1) CHECK_EQ(s.erase(x), ref.erase(x) > 0);
        else CHECK_EQ(s.contains(x), ref.count(x) > 0);
        CHECK_EQ(s.size(), ref.size());
    }
}

WOODPECKER_TEST_MAIN(-1, -1)
