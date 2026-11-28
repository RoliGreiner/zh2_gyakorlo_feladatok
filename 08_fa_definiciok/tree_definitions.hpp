#ifndef TREE_DEFINITIONS_HPP
#define TREE_DEFINITIONS_HPP

#include <climits>
#include <cstddef>

// ===========================================================================
//  8. gyakorló feladat: Piros-fekete fák és 2-3 fák definíciója
//
//  A feladatban NEM kell fát építeni vagy módosítani: a kapott fákról kell
//  eldönteni, hogy megfelelnek-e a definíciónak, illetve a definícióból
//  következő korlátokat kell kiszámolni.
//
//  A (void)x; sorok csak a "nem használt paraméter" figyelmeztetést nyomják el,
//  a megoldás megírása után nyugodtan törölhetők.
// ===========================================================================

// ---------------------------------------------------------------------------
//  Piros-fekete fa csúcsa. A nullptr gyerek a (fekete) NIL levelet jelenti.
// ---------------------------------------------------------------------------
enum class Color { Red, Black };

struct RBNode {
    int key;
    Color color;
    RBNode* left;
    RBNode* right;
};

// Fekete magasság: a gyökértől egy NIL levélig vezető úton lévő FEKETE csúcsok
// száma, a gyökeret is beleszámolva, a NIL leveleket nem.
//   - Üres fa (nullptr): 0.
//   - Ha nem minden gyökér-levél úton ugyanannyi a fekete csúcs: -1.
// (Csak a színeket nézi, a kulcsokat és a piros-piros szabályt nem.)
inline int blackHeight(const RBNode* root) {
    // TODO
    (void)root;
    return -2;
}

// Bináris keresőfa-e: minden csúcsra a BAL részfa összes kulcsa kisebb, a JOBB
// részfa összes kulcsa nagyobb a csúcs kulcsánál (ismétlődő kulcs nem lehet).
// Üres fa: true.
inline bool isBST(const RBNode* root) {
    // TODO
    (void)root;
    return false;
}

// Érvényes piros-fekete fa-e:
//   1. bináris keresőfa (isBST),
//   2. a gyökér fekete (üres fa is érvényes),
//   3. piros csúcsnak nincs piros gyereke,
//   4. minden gyökér-levél úton ugyanannyi fekete csúcs van.
inline bool isRedBlack(const RBNode* root) {
    // TODO
    (void)root;
    return false;
}

// ---------------------------------------------------------------------------
//  2-3 fa csúcsa.
//    keyCount == 1: "2-csúcs", kulcsa keys[0], legfeljebb 2 gyereke van
//                   (children[0], children[1]); children[2] == nullptr.
//    keyCount == 2: "3-csúcs", kulcsai keys[0] < keys[1], legfeljebb 3 gyereke van.
//  A keyCount bármely más értéke hibás.
//
//  Érvényes 2-3 fa (üres fa is az):
//    - minden csúcs 2-csúcs vagy 3-csúcs;
//    - levél: MINDEN gyerekmutatója nullptr;
//      belső csúcs: PONTOSAN keyCount + 1 nem-null gyereke van (az első
//      keyCount + 1 helyen), a többi mutató nullptr;
//    - rendezettség: children[0] összes kulcsa < keys[0] < children[1] összes
//      kulcsa (< keys[1] < children[2] összes kulcsa 3-csúcs esetén);
//    - minden levél ugyanazon a szinten (mélységben) van.
// ---------------------------------------------------------------------------
struct Node23 {
    int keyCount;
    int keys[2];
    Node23* children[3];
};

inline bool is23Tree(const Node23* root) {
    // TODO
    (void)root;
    return false;
}

// Egy (érvényes) 2-3 fa szintjeinek száma. Üres fa: 0, egyetlen levél: 1.
inline int height23(const Node23* root) {
    // TODO
    (void)root;
    return -1;
}

// Egy h szintű 2-3 fában tárolható kulcsok minimális / maximális száma (h >= 0).
inline long long minKeys23(int h) {
    // TODO
    (void)h;
    return -1;
}

inline long long maxKeys23(int h) {
    // TODO
    (void)h;
    return -1;
}

// n kulcsot (n >= 0) tartalmazó 2-3 fa lehetséges legkisebb / legnagyobb
// szintszáma: a legkisebb h, amelyre maxKeys23(h) >= n, illetve
// a legnagyobb h, amelyre minKeys23(h) <= n.
inline int minHeight23(long long n) {
    // TODO
    (void)n;
    return -1;
}

inline int maxHeight23(long long n) {
    // TODO
    (void)n;
    return -1;
}

#endif // TREE_DEFINITIONS_HPP
