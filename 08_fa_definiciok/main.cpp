#include <climits>
#include <deque>

#include "woodpecker.hpp"
#include "tree_definitions.hpp"

// ---------------------------------------------------------------------------
//  Faépítő segédeszközök a tesztekhez (nem kell módosítani)
//  A csúcsokat a pool birtokolja, így a teszt végén automatikusan felszabadulnak.
// ---------------------------------------------------------------------------
namespace helper {

struct RBPool {
    std::deque<RBNode> nodes;
    RBNode* B(int key, RBNode* l = nullptr, RBNode* r = nullptr) {
        nodes.push_back(RBNode{key, Color::Black, l, r});
        return &nodes.back();
    }
    RBNode* R(int key, RBNode* l = nullptr, RBNode* r = nullptr) {
        nodes.push_back(RBNode{key, Color::Red, l, r});
        return &nodes.back();
    }
    // Tökéletesen kiegyensúlyozott, csupa fekete fa a [lo, hi] kulcsokkal.
    RBNode* perfectBlack(int lo, int hi) {
        if (lo > hi) return nullptr;
        int mid = lo + (hi - lo) / 2;
        return B(mid, perfectBlack(lo, mid - 1), perfectBlack(mid + 1, hi));
    }
};

struct Pool23 {
    std::deque<Node23> nodes;
    Node23* raw(int keyCount, int k0, int k1, Node23* c0, Node23* c1, Node23* c2) {
        nodes.push_back(Node23{keyCount, {k0, k1}, {c0, c1, c2}});
        return &nodes.back();
    }
    Node23* L(int a) { return raw(1, a, 0, nullptr, nullptr, nullptr); }
    Node23* L(int a, int b) { return raw(2, a, b, nullptr, nullptr, nullptr); }
    Node23* N(int a, Node23* c0, Node23* c1) { return raw(1, a, 0, c0, c1, nullptr); }
    Node23* N(int a, int b, Node23* c0, Node23* c1, Node23* c2) { return raw(2, a, b, c0, c1, c2); }
};

} // namespace helper

using namespace helper;

// ---------------------------------------------------------------------------
//  Piros-fekete fák
// ---------------------------------------------------------------------------
TEST("blackHeight: kis fák") {
    RBPool p;
    CHECK_EQ(blackHeight(nullptr), 0);
    CHECK_EQ(blackHeight(p.B(5)), 1);
    CHECK_EQ(blackHeight(p.R(5)), 0);
    CHECK_EQ(blackHeight(p.B(2, p.R(1), p.R(3))), 1);
    CHECK_EQ(blackHeight(p.perfectBlack(1, 7)), 3);
    CHECK_EQ(blackHeight(p.B(10, p.R(5, p.B(3), p.B(7)), p.B(15))), 2);
}

TEST("blackHeight: eltérő fekete magasságok") {
    RBPool p;
    CHECK_EQ(blackHeight(p.B(10, p.B(5), p.B(15))), 2);  // helyes alap
    CHECK_EQ(blackHeight(p.B(10, p.B(5), nullptr)), -1);
    CHECK_EQ(blackHeight(p.B(10, nullptr, p.B(15))), -1);
    // A 5-ös csúcs jobb NIL levele felé csak 1 fekete van, máshol 2:
    CHECK_EQ(blackHeight(p.B(10, p.R(5, p.B(3), nullptr), p.B(15))), -1);
    // Mélyen elrejtett eltérés:
    CHECK_EQ(blackHeight(p.B(8, p.perfectBlack(1, 7), p.B(12, p.B(10, p.B(9), nullptr), p.B(14, p.B(13), p.B(15))))), -1);
}

TEST("isBST") {
    RBPool p;
    CHECK_EQ(isBST(nullptr), true);
    CHECK_EQ(isBST(p.B(2, p.R(1), p.R(3))), true);
    CHECK_EQ(isBST(p.perfectBlack(1, 31)), true);
    CHECK_EQ(isBST(p.B(10, p.R(12), p.R(15))), false);
    // Lokálisan minden rendben, de a 11 a 10 BAL részfájában van:
    CHECK_EQ(isBST(p.B(10, p.B(5, nullptr, p.R(11)), p.B(15))), false);
    // A 9 a 10 JOBB részfájában van:
    CHECK_EQ(isBST(p.B(10, p.B(5), p.B(15, p.R(9), nullptr))), false);
    // Ismétlődő kulcs:
    CHECK_EQ(isBST(p.B(5, p.R(5), nullptr)), false);
    CHECK_EQ(isBST(p.B(5, nullptr, p.R(5))), false);
    // Szélsőséges kulcsok:
    CHECK_EQ(isBST(p.B(0, p.R(INT_MIN), p.R(INT_MAX))), true);
}

TEST("isRedBlack: érvényes fák") {
    RBPool p;
    CHECK_EQ(isRedBlack(nullptr), true);
    CHECK_EQ(isRedBlack(p.B(5)), true);
    CHECK_EQ(isRedBlack(p.B(2, p.R(1), p.R(3))), true);
    CHECK_EQ(isRedBlack(p.B(2, p.R(1), nullptr)), true);
    CHECK_EQ(isRedBlack(p.perfectBlack(1, 63)), true);

    //            13(F)
    //         /         \.
    //      8(P)          17(P)
    //     /    \        /     \.
    //   1(F)  11(F)  15(F)    25(F)
    //     \                  /    \.
    //     6(P)            22(P)   27(P)
    RBNode* t = p.B(13, p.R(8, p.B(1, nullptr, p.R(6)), p.B(11)),
                        p.R(17, p.B(15), p.B(25, p.R(22), p.R(27))));
    CHECK_EQ(isRedBlack(t), true);
    CHECK_EQ(blackHeight(t), 2);
}

TEST("isRedBlack: hibás fák") {
    RBPool p;
    // Alapeset: érvényes
    CHECK_EQ(isRedBlack(p.B(10, p.R(5), p.R(15))), true);
    // Piros gyökér
    CHECK_EQ(isRedBlack(p.R(10, p.B(5), p.B(15))), false);
    CHECK_EQ(isRedBlack(p.R(7)), false);
    // Piros-piros (a fekete magasság egyébként rendben van)
    CHECK_EQ(isRedBlack(p.B(10, p.R(5, p.R(2), nullptr), p.R(15))), false);
    // Eltérő fekete magasság
    CHECK_EQ(isRedBlack(p.B(10, p.B(5), nullptr)), false);
    // Keresőfa-tulajdonság sérül (a 14 a 13 bal részfájában)
    RBNode* badOrder = p.B(13, p.R(8, p.B(1, nullptr, p.R(6)), p.B(14)),
                               p.R(17, p.B(15), p.B(25, p.R(22), p.R(27))));
    CHECK_EQ(isRedBlack(badOrder), false);
    // Mélyen elrejtett piros-piros (22 -> 21)
    RBNode* deepRed = p.B(13, p.R(8, p.B(1, nullptr, p.R(6)), p.B(11)),
                              p.R(17, p.B(15), p.B(25, p.R(22, p.R(21), nullptr), p.R(27))));
    CHECK_EQ(blackHeight(deepRed), 2);
    CHECK_EQ(isRedBlack(deepRed), false);
}

// ---------------------------------------------------------------------------
//  2-3 fák
// ---------------------------------------------------------------------------
TEST("is23Tree: érvényes fák") {
    Pool23 p;
    CHECK_EQ(is23Tree(nullptr), true);
    CHECK_EQ(is23Tree(p.L(5)), true);
    CHECK_EQ(is23Tree(p.L(3, 7)), true);
    CHECK_EQ(is23Tree(p.N(10, p.L(5), p.L(15))), true);
    CHECK_EQ(is23Tree(p.N(10, 20, p.L(5), p.L(15), p.L(25, 30))), true);

    //                 [50]
    //          /               \.
    //      [20, 35]            [70]
    //     /    |    \         /     \.
    //  [10]  [25,30] [40]  [60,65]  [80]
    Node23* t = p.N(50, p.N(20, 35, p.L(10), p.L(25, 30), p.L(40)),
                        p.N(70, p.L(60, 65), p.L(80)));
    CHECK_EQ(is23Tree(t), true);
}

TEST("is23Tree: hibás csúcsok") {
    Pool23 p;
    CHECK_EQ(is23Tree(p.N(10, p.L(5), p.L(15))), true);  // alapeset
    CHECK_EQ(is23Tree(p.raw(0, 0, 0, nullptr, nullptr, nullptr)), false);  // 0 kulcs
    CHECK_EQ(is23Tree(p.raw(3, 1, 2, nullptr, nullptr, nullptr)), false);  // 3 kulcs
    CHECK_EQ(is23Tree(p.L(7, 3)), false);  // rendezetlen kulcsok
    CHECK_EQ(is23Tree(p.L(5, 5)), false);  // egyenlő kulcsok
    // 2-csúcs, de csak egy gyereke van
    CHECK_EQ(is23Tree(p.raw(1, 10, 0, p.L(5), nullptr, nullptr)), false);
    CHECK_EQ(is23Tree(p.raw(1, 10, 0, nullptr, p.L(15), nullptr)), false);
    // 2-csúcs, három gyerekkel
    CHECK_EQ(is23Tree(p.raw(1, 10, 0, p.L(5), p.L(15), p.L(20))), false);
    // 3-csúcs, csak két gyerekkel
    CHECK_EQ(is23Tree(p.raw(2, 10, 20, p.L(5), p.L(15), nullptr)), false);
    // levélnek "látszó" csúcs a harmadik helyen lógó gyerekkel
    CHECK_EQ(is23Tree(p.raw(1, 10, 0, nullptr, nullptr, p.L(1))), false);
    // hibás csúcs mélyebben
    CHECK_EQ(is23Tree(p.N(10, p.L(5), p.L(15, 12))), false);
}

TEST("is23Tree: minden levél azonos mélységben") {
    Pool23 p;
    CHECK_EQ(is23Tree(p.N(10, p.L(5), p.N(15, p.L(12), p.L(20)))), false);
    CHECK_EQ(is23Tree(p.N(10, 30, p.L(5), p.L(20), p.N(40, p.L(35), p.L(45)))), false);
    Node23* t = p.N(50, p.N(20, p.L(10), p.L(30)),
                        p.N(70, p.L(60), p.N(80, p.L(75), p.L(90))));
    CHECK_EQ(is23Tree(t), false);
    Node23* ok = p.N(50, p.N(20, p.L(10), p.L(30)), p.N(70, p.L(60), p.L(80)));
    CHECK_EQ(is23Tree(ok), true);
}

TEST("is23Tree: rendezettség") {
    Pool23 p;
    CHECK_EQ(is23Tree(p.N(10, p.L(5), p.L(9))), false);
    CHECK_EQ(is23Tree(p.N(10, p.L(11), p.L(15))), false);
    CHECK_EQ(is23Tree(p.N(10, p.L(5), p.L(10))), false);
    CHECK_EQ(is23Tree(p.N(10, 20, p.L(5), p.L(25), p.L(30))), false);  // középső rossz
    CHECK_EQ(is23Tree(p.N(10, 20, p.L(5), p.L(15), p.L(18))), false);  // jobb rossz
    // Lokálisan jó, de a 60 az 50 BAL részfájában van:
    Node23* deep = p.N(50, p.N(20, p.L(10), p.L(60)), p.N(70, p.L(65), p.L(80)));
    CHECK_EQ(is23Tree(deep), false);
    Node23* ok = p.N(50, p.N(20, p.L(10), p.L(30)), p.N(70, p.L(65), p.L(80)));
    CHECK_EQ(is23Tree(ok), true);
}

TEST("height23, minKeys23, maxKeys23") {
    Pool23 p;
    CHECK_EQ(height23(nullptr), 0);
    CHECK_EQ(height23(p.L(1, 2)), 1);
    CHECK_EQ(height23(p.N(10, p.L(5), p.L(15))), 2);
    CHECK_EQ(height23(p.N(50, p.N(20, 35, p.L(10), p.L(25, 30), p.L(40)),
                              p.N(70, p.L(60, 65), p.L(80)))), 3);

    CHECK_EQ(minKeys23(0), 0LL);
    CHECK_EQ(maxKeys23(0), 0LL);
    CHECK_EQ(minKeys23(1), 1LL);
    CHECK_EQ(maxKeys23(1), 2LL);
    CHECK_EQ(minKeys23(2), 3LL);
    CHECK_EQ(maxKeys23(2), 8LL);
    CHECK_EQ(minKeys23(3), 7LL);
    CHECK_EQ(maxKeys23(3), 26LL);
    CHECK_EQ(minKeys23(20), 1048575LL);
    CHECK_EQ(maxKeys23(20), 3486784400LL);
    CHECK_EQ(maxKeys23(39), 4052555153018976266LL);
}

TEST("minHeight23, maxHeight23") {
    CHECK_EQ(minHeight23(0), 0);
    CHECK_EQ(maxHeight23(0), 0);
    CHECK_EQ(minHeight23(1), 1);
    CHECK_EQ(maxHeight23(1), 1);
    CHECK_EQ(minHeight23(2), 1);
    CHECK_EQ(maxHeight23(2), 1);
    CHECK_EQ(minHeight23(3), 2);
    CHECK_EQ(maxHeight23(3), 2);
    CHECK_EQ(minHeight23(7), 2);
    CHECK_EQ(maxHeight23(7), 3);
    CHECK_EQ(minHeight23(26), 3);
    CHECK_EQ(maxHeight23(26), 4);
    CHECK_EQ(minHeight23(27), 4);
    CHECK_EQ(minHeight23(1000000), 13);
    CHECK_EQ(maxHeight23(1000000), 19);
}

WOODPECKER_TEST_MAIN(-1, -1)
