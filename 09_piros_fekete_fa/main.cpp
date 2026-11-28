#include <algorithm>
#include <cmath>
#include <cstddef>
#include <random>
#include <set>
#include <string>
#include <vector>

#include "woodpecker.hpp"
#include "rb_tree.hpp"

// ---------------------------------------------------------------------------
//  Ellenőrző segédfüggvények a tesztekhez (nem kell módosítani)
// ---------------------------------------------------------------------------
namespace helper {

template <typename T>
struct Checker {
    using Tree = RBTree<T>;
    using Node = typename Tree::Node;
    using Color = typename Tree::Color;

    std::string error;
    std::size_t nodes = 0;
    std::vector<T> keys;

    // Visszaadja a fekete magasságot, hiba esetén beállítja az error-t.
    int walk(const Node* n, const Node* parent, int depth = 0) {
        if (!error.empty()) return 0;
        if (n == nullptr) return 0;
        ++nodes;
        if (depth > 3000) {
            error = "túl mély fa (kör van a fában?)";
            return 0;
        }
        if (n->parent != parent) {
            error = "hibás parent mutató";
            return 0;
        }
        if (n->color != Color::Red && n->color != Color::Black) {
            error = "érvénytelen szín";
            return 0;
        }
        if (n->color == Color::Red &&
            ((n->left && n->left->color == Color::Red) || (n->right && n->right->color == Color::Red))) {
            error = "piros csúcsnak piros gyereke van";
            return 0;
        }
        int lh = walk(n->left, n, depth + 1);
        keys.push_back(n->key);
        int rh = walk(n->right, n, depth + 1);
        if (!error.empty()) return 0;
        if (lh != rh) {
            error = "eltérő fekete magasság";
            return 0;
        }
        return lh + (n->color == Color::Black ? 1 : 0);
    }

    std::string check(const Tree& t) {
        const Node* r = t.getRoot();
        if (r != nullptr && r->color != Color::Black) return "a gyökér nem fekete";
        walk(r, nullptr);
        if (!error.empty()) return error;
        for (std::size_t i = 1; i < keys.size(); ++i)
            if (!(keys[i - 1] < keys[i])) return "nem keresőfa (inorder bejárás nem szigorúan növekvő)";
        if (nodes != t.size()) return "size() nem egyezik a csúcsok számával";
        return "OK";
    }
};

// "OK", ha a fa érvényes piros-fekete fa; különben a hiba leírása.
template <typename T>
std::string validate(const RBTree<T>& t) {
    Checker<T> c;
    return c.check(t);
}

// Szintek száma (üres fa: 0). Csak érvényesnek talált fára hívjuk.
template <typename Node>
int height(const Node* n) {
    if (n == nullptr) return 0;
    return 1 + std::max(height(n->left), height(n->right));
}

// A fa szerkezete szövegesen, pl. "2B(1R,3R)"; a hiányzó gyerek jele "-".
template <typename Node>
std::string shape(const Node* n, int depth = 0) {
    if (n == nullptr) return "-";
    if (depth > 50) return "...";
    std::string s = std::to_string(n->key) + (n->color == decltype(n->color)::Black ? "B" : "R");
    if (n->left != nullptr || n->right != nullptr)
        s += "(" + shape(n->left, depth + 1) + "," + shape(n->right, depth + 1) + ")";
    return s;
}

inline std::vector<int> shuffled(int n, unsigned seed) {
    std::vector<int> v(n);
    for (int i = 0; i < n; ++i) v[i] = i;
    std::mt19937 gen(seed);
    std::shuffle(v.begin(), v.end(), gen);
    return v;
}

} // namespace helper

using namespace helper;

// ---------------------------------------------------------------------------
//  Beszúrás
// ---------------------------------------------------------------------------
TEST("Üres fa és egy elem") {
    RBTree<int> t;
    CHECK_EQ(t.size(), 0u);
    CHECK_EQ(t.getRoot() == nullptr, true);
    CHECK_EQ(t.contains(5), false);

    CHECK_EQ(t.insert(5), true);
    CHECK_EQ(t.size(), 1u);
    CHECK_EQ(t.contains(5), true);
    CHECK_EQ(t.contains(4), false);
    CHECK_EQ(shape(t.getRoot()), "5B");
    CHECK_EQ(validate(t), "OK");
}

TEST("Ismétlődő kulcs") {
    RBTree<int> t;
    CHECK_EQ(t.insert(5), true);
    CHECK_EQ(t.insert(3), true);
    CHECK_EQ(t.insert(5), false);
    CHECK_EQ(t.insert(3), false);
    CHECK_EQ(t.size(), 2u);
    CHECK_EQ(shape(t.getRoot()), "5B(3R,-)");
    CHECK_EQ(validate(t), "OK");
}

TEST("Forgatás balra: 1, 2, 3") {
    RBTree<int> t;
    t.insert(1);
    t.insert(2);
    t.insert(3);
    CHECK_EQ(shape(t.getRoot()), "2B(1R,3R)");
    CHECK_EQ(validate(t), "OK");
}

TEST("Forgatás jobbra: 3, 2, 1") {
    RBTree<int> t;
    t.insert(3);
    t.insert(2);
    t.insert(1);
    CHECK_EQ(shape(t.getRoot()), "2B(1R,3R)");
    CHECK_EQ(validate(t), "OK");
}

TEST("Dupla forgatás: 1, 3, 2 és 3, 1, 2") {
    RBTree<int> a;
    a.insert(1);
    a.insert(3);
    a.insert(2);
    CHECK_EQ(shape(a.getRoot()), "2B(1R,3R)");
    CHECK_EQ(validate(a), "OK");

    RBTree<int> b;
    b.insert(3);
    b.insert(1);
    b.insert(2);
    CHECK_EQ(shape(b.getRoot()), "2B(1R,3R)");
    CHECK_EQ(validate(b), "OK");
}

TEST("Átszínezés: 1, 2, 3, 4") {
    RBTree<int> t;
    for (int x : {1, 2, 3, 4}) t.insert(x);
    CHECK_EQ(shape(t.getRoot()), "2B(1B,3B(-,4R))");
    CHECK_EQ(validate(t), "OK");
}

TEST("Klasszikus példa: 11, 2, 14, 1, 7, 15, 5, 8, majd 4") {
    RBTree<int> t;
    for (int x : {11, 2, 14, 1, 7, 15, 5, 8}) t.insert(x);
    CHECK_EQ(validate(t), "OK");
    CHECK_EQ(shape(t.getRoot()), "11B(2R(1B,7B(5R,8R)),14B(-,15R))");
    t.insert(4);
    CHECK_EQ(validate(t), "OK");
    CHECK_EQ(shape(t.getRoot()), "7B(2R(1B,5B(4R,-)),11R(8B,14B(-,15R)))");
}

TEST("Növekvő sorrend: mindig érvényes és kiegyensúlyozott") {
    RBTree<int> t;
    for (int i = 1; i <= 1000; ++i) {
        CAPTURE(i);
        CHECK_EQ(t.insert(i), true);
        CHECK_EQ(validate(t), "OK");
        CHECK_LE(height(t.getRoot()), static_cast<int>(2 * std::log2(i + 1.0)));
    }
    CHECK_EQ(t.size(), 1000u);
}

TEST("Véletlen sorrend, contains") {
    RBTree<int> t;
    std::set<int> ref;
    std::mt19937 gen(8080);
    for (int i = 0; i < 5000; ++i) {
        int x = static_cast<int>(gen() % 10000);
        CAPTURE(x);
        CHECK_EQ(t.insert(x), ref.insert(x).second);
    }
    CHECK_EQ(validate(t), "OK");
    CHECK_EQ(t.size(), ref.size());
    for (int x = -10; x < 10010; ++x) {
        CAPTURE(x);
        CHECK_EQ(t.contains(x), ref.count(x) > 0);
    }
    CHECK_LE(height(t.getRoot()), static_cast<int>(2 * std::log2(t.size() + 1.0)));
}

TEST("Szöveges kulcsok") {
    RBTree<std::string> t;
    for (const char* w : {"mango", "alma", "korte", "barack", "eper", "dio", "citrom", "fuge"})
        CHECK_EQ(t.insert(w), true);
    CHECK_EQ(t.insert("alma"), false);
    CHECK_EQ(t.size(), 8u);
    CHECK_EQ(t.contains("eper"), true);
    CHECK_EQ(t.contains("szilva"), false);
    CHECK_EQ(validate(t), "OK");
}

// ---------------------------------------------------------------------------
//  [BÓNUSZ] Törlés
// ---------------------------------------------------------------------------
TEST("[Bónusz] erase: alapesetek") {
    RBTree<int> t;
    for (int i = 1; i <= 10; ++i) t.insert(i);
    CHECK_EQ(t.erase(42), false);
    CHECK_EQ(t.size(), 10u);

    CHECK_EQ(t.erase(10), true);  // levél
    CHECK_EQ(validate(t), "OK");
    CHECK_EQ(t.erase(1), true);
    CHECK_EQ(validate(t), "OK");
    CHECK_EQ(t.erase(4), true);   // belső csúcs (a gyökér)
    CHECK_EQ(validate(t), "OK");
    CHECK_EQ(t.erase(4), false);
    CHECK_EQ(t.size(), 7u);
    for (int x : {2, 3, 5, 6, 7, 8, 9}) {
        CAPTURE(x);
        CHECK_EQ(t.contains(x), true);
    }
    for (int x : {1, 4, 10}) {
        CAPTURE(x);
        CHECK_EQ(t.contains(x), false);
    }
    CHECK_EQ(t.insert(4), true);
    CHECK_EQ(validate(t), "OK");
}

TEST("[Bónusz] erase: minden elem törlése véletlen sorrendben") {
    RBTree<int> t;
    for (int x : shuffled(1000, 1)) t.insert(x);
    CHECK_EQ(t.size(), 1000u);
    std::size_t expectedSize = 1000;
    for (int x : shuffled(1000, 2)) {
        CAPTURE(x);
        CHECK_EQ(t.erase(x), true);
        --expectedSize;
        CHECK_EQ(t.size(), expectedSize);
        CHECK_EQ(t.contains(x), false);
        CHECK_EQ(validate(t), "OK");
    }
    CHECK_EQ(t.getRoot() == nullptr, true);
}

TEST("[Bónusz] erase: vegyes műveletsor (összevetés std::set-tel)") {
    RBTree<int> t;
    std::set<int> ref;
    std::mt19937 gen(4242);
    for (int step = 0; step < 20000; ++step) {
        int x = static_cast<int>(gen() % 500);
        CAPTURE(step);
        CAPTURE(x);
        if (gen() % 2 == 0) CHECK_EQ(t.insert(x), ref.insert(x).second);
        else CHECK_EQ(t.erase(x), ref.erase(x) > 0);
        CHECK_EQ(t.size(), ref.size());
        if (step % 50 == 0) CHECK_EQ(validate(t), "OK");
    }
    CHECK_EQ(validate(t), "OK");
}

WOODPECKER_TEST_MAIN(-1, -1)
