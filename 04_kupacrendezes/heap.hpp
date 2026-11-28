#ifndef HEAP_HPP
#define HEAP_HPP

#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>

// ===========================================================================
//  4. gyakorló feladat: Bináris kupac (heap), kupacrendezés és alkalmazásai
//
//  A kupacot tömbben (std::vector) tároljuk, 0-tól indexelve:
//      az i. elem gyerekei: 2i+1 és 2i+2,  szülője: (i-1)/2.
//  Maximum-kupac: minden elem >= a gyerekeinél (operator< szerint).
//
//  Nem használható: std::sort, std::stable_sort, std::make_heap,
//  std::push_heap, std::pop_heap, std::sort_heap, std::priority_queue,
//  std::set, std::multiset.
//
//  A (void)x; sorok csak a "nem használt paraméter" figyelmeztetést nyomják el,
//  a megoldás megírása után nyugodtan törölhetők.
// ===========================================================================

// ---------------------------------------------------------------------------
//  Süllyesztés (sift down) maximum-kupacban.
//  Csak a v[0..n-1] rész számít kupacnak (n <= v.size()); az n-től kezdődő
//  elemekhez nem nyúlhat. Feltételezzük, hogy i két részfája már kupac;
//  a függvény v[i]-t addig cseréli a NAGYOBBIK gyerekével, amíg az nagyobb nála.
// ---------------------------------------------------------------------------
template <typename T>
void siftDown(std::vector<T>& v, std::size_t i, std::size_t n) {
    // TODO
    (void)v;
    (void)i;
    (void)n;
}

// ---------------------------------------------------------------------------
//  Maximum-kupac építése helyben, O(n) időben (alulról felfelé süllyesztéssel,
//  NEM egyesével történő beszúrásokkal).
// ---------------------------------------------------------------------------
template <typename T>
void buildMaxHeap(std::vector<T>& v) {
    // TODO
    (void)v;
}

// ---------------------------------------------------------------------------
//  Kupacrendezés: helyben, növekvő sorrendbe, O(n log n) időben és O(1)
//  extra memóriával (segédvektor nélkül).
// ---------------------------------------------------------------------------
template <typename T>
void heapSort(std::vector<T>& v) {
    // TODO
    (void)v;
}

// ---------------------------------------------------------------------------
//  Általános bináris kupac (prioritási sor).
//  comp(a, b) == true jelentése: a KISEBB prioritású, mint b.
//    - Heap<int>                         -> maximum-kupac (top a legnagyobb)
//    - Heap<int, std::greater<int>>      -> minimum-kupac (top a legkisebb)
//  A heap vektor mindig érvényes kupac legyen (ezt a tesztek a data()
//  függvényen keresztül ellenőrzik).
// ---------------------------------------------------------------------------
template <typename T, typename Compare = std::less<T>>
class Heap {
public:
    Heap() = default;

    // Kupac építése a megadott elemekből, O(n) időben.
    explicit Heap(const std::vector<T>& elems) {
        // TODO
        (void)elems;
    }

    // Új elem beszúrása, O(log n).
    void push(const T& x) {
        // TODO
        (void)x;
    }

    // A legnagyobb prioritású elem. Üres kupac esetén std::out_of_range.
    const T& top() const {
        // TODO
        throw std::logic_error("TODO: top() nincs megírva");
    }

    // A legnagyobb prioritású elem törlése, O(log n).
    // Üres kupac esetén std::out_of_range.
    void pop() {
        // TODO
    }

    std::size_t size() const {
        // TODO
        return 0;
    }

    bool empty() const {
        // TODO
        return true;
    }

    // A belső tömb (csak olvasásra, a tesztek használják).
    const std::vector<T>& data() const { return heap; }

private:
    std::vector<T> heap;
    Compare comp;

    // Javasolt segédfüggvények:
    void siftUp(std::size_t i) {
        // TODO
        (void)i;
    }

    void siftDown(std::size_t i) {
        // TODO
        (void)i;
    }
};

// ---------------------------------------------------------------------------
//  A k legnagyobb elem CSÖKKENŐ sorrendben, O(n log k) időben.
//  Ha k >= v.size(), az összes elemet adja vissza csökkenő sorrendben.
//  Tipp: egy legfeljebb k elemű minimum-kupac (Heap<T, std::greater<T>>).
// ---------------------------------------------------------------------------
template <typename T>
std::vector<T> kLargest(const std::vector<T>& v, std::size_t k) {
    // TODO
    (void)v;
    (void)k;
    return {};
}

#endif // HEAP_HPP
