#ifndef RB_TREE_HPP
#define RB_TREE_HPP

#include <cstddef>

// ===========================================================================
//  9. gyakorló feladat: Piros-fekete fa
//
//  Halmaz piros-fekete fával megvalósítva (minden kulcs legfeljebb egyszer).
//  A kulcsok összehasonlítására az operator< használható.
//  A NIL leveleket nullptr jelöli (nincs külön őrszem csúcs), ezek feketék.
//  Minden csúcs parent mutatója a szülőjére mutat; a gyökéré nullptr.
//
//  Minden művelet után teljesülnie kell a piros-fekete tulajdonságoknak:
//    1. minden csúcs piros vagy fekete,
//    2. a gyökér fekete,
//    3. piros csúcsnak nincs piros gyereke,
//    4. minden csúcsból bármely NIL levélig ugyanannyi fekete csúcs vezet,
//  továbbá a fa bináris keresőfa.
//
//  Nem használható: std::set, std::map, std::multiset, std::multimap.
//
//  A (void)x; sorok csak a "nem használt paraméter" figyelmeztetést nyomják el,
//  a megoldás megírása után nyugodtan törölhetők.
// ===========================================================================

template <typename T>
class RBTree {
public:
    enum class Color { Red, Black };

    struct Node {
        T key;
        Color color;
        Node* left;
        Node* right;
        Node* parent;
    };

    RBTree() = default;
    ~RBTree() { destroy(root); }

    RBTree(const RBTree&) = delete;
    RBTree& operator=(const RBTree&) = delete;

    // Beszúrja a kulcsot: előbb a szokásos keresőfás beszúrás (az új csúcs
    // PIROS), majd a piros-fekete tulajdonságok helyreállítása átszínezéssel
    // és forgatásokkal.
    // true, ha a kulcs új volt; false, ha már szerepelt (ekkor semmi sem változik).
    bool insert(const T& key) {
        // TODO
        (void)key;
        return false;
    }

    bool contains(const T& key) const {
        // TODO
        (void)key;
        return false;
    }

    // [BÓNUSZ] Törli a kulcsot, majd helyreállítja a piros-fekete
    // tulajdonságokat. true, ha a kulcs szerepelt.
    bool erase(const T& key) {
        // TODO
        (void)key;
        return false;
    }

    std::size_t size() const { return count; }

    // A tesztek ezen keresztül ellenőrzik a fa szerkezetét.
    const Node* getRoot() const { return root; }

private:
    Node* root = nullptr;
    std::size_t count = 0;

    // Javasolt segédfüggvények:

    // Balra forgatás x körül: x jobb gyereke kerül x helyére, x pedig annak
    // bal gyereke lesz. (A parent mutatókat és szükség esetén a root-ot is
    // frissíteni kell!)
    void rotateLeft(Node* x) {
        // TODO
        (void)x;
    }

    // Jobbra forgatás x körül (a balra forgatás tükörképe).
    void rotateRight(Node* x) {
        // TODO
        (void)x;
    }

    // A z (piros, frissen beszúrt) csúcstól felfelé haladva helyreállítja
    // a piros-fekete tulajdonságokat.
    void insertFixup(Node* z) {
        // TODO
        (void)z;
    }

    // Felszabadítja az x gyökerű részfa összes csúcsát.
    void destroy(Node* x) {
        // TODO
        (void)x;
    }

    // --- [BÓNUSZ] a törléshez ---

    // Az u gyökerű részfát a v gyökerű részfára cseréli u szülőjénél.
    void transplant(Node* u, Node* v) {
        // TODO
        (void)u;
        (void)v;
    }

    // Törlés utáni javítás. Mivel a NIL nullptr, x lehet nullptr is,
    // ezért a szülőjét külön paraméterben kapja.
    void eraseFixup(Node* x, Node* xParent) {
        // TODO
        (void)x;
        (void)xParent;
    }

    // Az x gyökerű részfa legkisebb kulcsú csúcsa.
    static Node* minimum(Node* x) {
        // TODO
        (void)x;
        return nullptr;
    }
};

#endif // RB_TREE_HPP
