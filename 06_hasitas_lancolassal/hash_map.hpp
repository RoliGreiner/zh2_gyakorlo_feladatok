#ifndef HASH_MAP_HPP
#define HASH_MAP_HPP

#include <cstddef>
#include <functional>
#include <list>
#include <stdexcept>
#include <utility>
#include <vector>

// ===========================================================================
//  6. gyakorló feladat: Hasítótábla láncolással (separate chaining)
//
//  Kulcs-érték párokat tároló asszociatív tömb (map). Minden kulcs legfeljebb
//  egyszer szerepelhet. Az ütközéseket láncolással kezeljük: minden vödör
//  (bucket) egy lista, amely az oda hasított párokat tartalmazza.
//
//  Vödör indexe:  hasher(key) % bucketCount()
//
//  Újrahasítás (rehash): ha egy BESZÚRÁS után  size() > bucketCount() * MAX_LOAD_FACTOR,
//  akkor a vödrök száma DUPLÁZÓDJON, és minden elem kerüljön át az új
//  (új méret szerinti) helyére. Törléskor nem kell zsugorítani.
//
//  Nem használható: std::unordered_map, std::unordered_set, std::map, std::set.
//
//  A (void)x; sorok csak a "nem használt paraméter" figyelmeztetést nyomják el,
//  a megoldás megírása után nyugodtan törölhetők.
// ===========================================================================

template <typename K, typename V, typename Hash = std::hash<K>>
class HashMap {
public:
    static constexpr double MAX_LOAD_FACTOR = 1.0;

    // Üres tábla a megadott számú vödörrel (legalább 1).
    explicit HashMap(std::size_t initialBuckets = 8)
        : buckets(initialBuckets == 0 ? 1 : initialBuckets), count(0) {}

    // Beszúrja a (key, value) párt. Ha a kulcs már szerepel, NEM módosít
    // semmit és false-t ad vissza; egyébként true.
    bool insert(const K& key, const V& value) {
        // TODO
        if (contains(key))
            return false;

        buckets[bucketIndex(key)].push_back({key, value});
        ++count;

        if (MAX_LOAD_FACTOR * bucketCount() < count)
            rehash(2 * bucketCount());

        return true;
    }

    // A kulcshoz tartozó értékre mutató pointer, vagy nullptr, ha nincs ilyen kulcs.
    V* find(const K& key) {
        // TODO
        for (std::pair<K, V>& pair : buckets[bucketIndex(key)]) {
            if (pair.first == key)
                return &pair.second;
        }
        return nullptr;
    }

    const V* find(const K& key) const {
        // TODO
        for (const std::pair<K, V>& pair : buckets[bucketIndex(key)]) {
            if (pair.first == key)
                return &pair.second;
        }
        return nullptr;
    }

    bool contains(const K& key) const {
        // TODO
        return find(key) != nullptr;
    }

    // Törli a kulcsot (és az értékét). true, ha volt ilyen kulcs; egyébként false.
    bool erase(const K& key) {
        // TODO
        std::list<std::pair<K, V>>& bucket = buckets[bucketIndex(key)];
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if ((*it).first == key) {
                bucket.erase(it);
                --count;
                return true;
            }
        }

        return false;
    }

    // A kulcshoz tartozó érték referenciája. Ha a kulcs még nem szerepel,
    // előbb beszúrja V{} (alapértelmezett) értékkel -- akárcsak std::unordered_map.
    V& operator[](const K& key) {
        // TODO
        V* item = find(key);
        if (item == nullptr) {
            insert(key, V{});
            item = find(key);
        }

        return *item;
    }

    std::size_t size() const { return count; }
    std::size_t bucketCount() const { return buckets.size(); }
    double loadFactor() const {
        return static_cast<double>(count) / static_cast<double>(buckets.size());
    }

private:
    std::vector<std::list<std::pair<K, V>>> buckets;
    std::size_t count;
    Hash hasher;

    // Javasolt segédfüggvények:

    // A kulcs vödrének indexe.
    std::size_t bucketIndex(const K& key) const {
        // TODO
        return hasher(key) % bucketCount();
    }

    // Az összes elem áthelyezése egy newBucketCount méretű vödörtömbbe.
    void rehash(std::size_t newBucketCount) {
        // TODO
        std::vector<std::list<std::pair<K, V>>> newBackets(newBucketCount);

        for (std::list<std::pair<K, V>>& bucket : buckets) {
            for (std::pair<K, V>& pair : bucket) {
                size_t idx = hasher(pair.first) % newBucketCount;
                newBackets[idx].push_back(pair);
            }
        }

        buckets = std::move(newBackets);
    }
};

#endif // HASH_MAP_HPP
