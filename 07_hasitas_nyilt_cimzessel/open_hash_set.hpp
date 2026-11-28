#ifndef OPEN_HASH_SET_HPP
#define OPEN_HASH_SET_HPP

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

// ===========================================================================
//  7. gyakorló feladat: Hasítás nyílt címzéssel (open addressing)
//
//  Halmaz (minden elem legfeljebb egyszer szerepel), amely az elemeket
//  közvetlenül egy tömb celláiban tárolja. Ütközés esetén LINEÁRIS PRÓBÁLÁS:
//
//      az x elemhez tartozó i. próba (i = 0, 1, 2, ...):  (hasher(x) + i) % capacity()
//
//  Minden cella háromféle állapotú lehet:
//      Empty    - soha nem volt benne elem (itt a keresés megállhat),
//      Occupied - érvényes elemet tartalmaz,
//      Deleted  - törölt elem helye ("sírkő"): a keresés átlép rajta,
//                 beszúráskor viszont újra felhasználható.
//  Egy keresés legfeljebb capacity() próbát tehet.
//
//  Újrahasítás: egy ÚJ elem beszúrása ELŐTT
//    - ha  size() + 1           > capacity() * MAX_LOAD_FACTOR,  akkor rehash(2 * capacity()),
//    - különben ha size() + deletedCount + 1 > capacity() * MAX_LOAD_FACTOR,
//      akkor rehash(capacity())  (azonos méret, csak a sírkövek eltűnnek).
//  Újrahasításkor minden érvényes elem az új tábla szerinti helyére kerül.
//  Ha az elem már szerepel a halmazban, az insert nem hasít újra.
//
//  Nem használható: std::unordered_set, std::unordered_map, std::set, std::map.
//
//  A (void)x; sorok csak a "nem használt paraméter" figyelmeztetést nyomják el,
//  a megoldás megírása után nyugodtan törölhetők.
// ===========================================================================

template <typename T, typename Hash = std::hash<T>>
class OpenHashSet {
public:
    static constexpr double MAX_LOAD_FACTOR = 0.5;

    // Üres tábla a megadott kapacitással (legalább 1).
    explicit OpenHashSet(std::size_t initialCapacity = 8)
        : table(initialCapacity == 0 ? 1 : initialCapacity), count(0), deletedCount(0) {}

    // Beszúrja x-et. true, ha x új elem volt; false, ha már szerepelt (ekkor
    // semmi sem változik).
    bool insert(const T& x) {
        // TODO
        (void)x;
        return false;
    }

    bool contains(const T& x) const {
        // TODO
        (void)x;
        return false;
    }

    // Törli x-et (a cellája Deleted állapotú lesz). true, ha x szerepelt.
    bool erase(const T& x) {
        // TODO
        (void)x;
        return false;
    }

    std::size_t size() const { return count; }
    std::size_t capacity() const { return table.size(); }

private:
    enum class State { Empty, Occupied, Deleted };

    struct Slot {
        T value{};
        State state = State::Empty;
    };

    std::vector<Slot> table;
    std::size_t count;         // Occupied cellák száma
    std::size_t deletedCount;  // Deleted cellák (sírkövek) száma
    Hash hasher;

    // Javasolt segédfüggvények:

    // Az x elem i. próbájához tartozó cella indexe.
    std::size_t probe(const T& x, std::size_t i) const {
        // TODO
        (void)x;
        (void)i;
        return 0;
    }

    // Az összes érvényes elem áthelyezése egy newCapacity méretű új táblába.
    void rehash(std::size_t newCapacity) {
        // TODO
        (void)newCapacity;
    }
};

#endif // OPEN_HASH_SET_HPP
