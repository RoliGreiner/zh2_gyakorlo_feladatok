#import "sablon.typ": *
#show: feladat.with(sorszam: 6, cim: "Hasítótábla láncolással")

= A feladat áttekintése

A feladat egy kulcs–érték párokat tároló asszociatív tömb (map) megvalósítása hasítótáblával. Minden kulcs legfeljebb egyszer szerepelhet. Az ütközéseket *láncolással* kezeljük: a tábla vödrök (bucketek) tömbje, és minden vödör egy lista, amely az oda hasított párokat tartalmazza. A `HashMap` osztálysablon a `hash_map.hpp` fájlban található, belső szerkezete adott:

```cpp
template <typename K, typename V, typename Hash = std::hash<K>>
class HashMap {
    std::vector<std::list<std::pair<K, V>>> buckets;  // a vödrök
    std::size_t count;                                 // a tárolt párok száma
    Hash hasher;                                       // a hasítófüggvény
    // ...
};
```

A `key` kulcs vödrének indexe: `hasher(key) % bucketCount()`. A `Hash` sablonparaméter lehetővé teszi, hogy a tesztek saját hasítófüggvényt adjanak meg; az egyik például minden kulcsra ugyanazt az értéket adja, így minden pár egyetlen vödörbe kerül.

= Megvalósítandó tagfüggvények

#table(
  columns: (auto, 1fr),
  [Tagfüggvény], [Leírás],
  [`bool insert(const K& key, const V& value)`], [Beszúrja a párt, és `true`-t ad vissza. Ha a kulcs már szerepel, *nem módosít semmit*, és `false`-t ad vissza.],
  [`V* find(const K& key)` \ `const V* find(const K& key) const`], [Mutató a kulcshoz tartozó értékre (ezen keresztül módosítható is), vagy `nullptr`, ha nincs ilyen kulcs.],
  [`bool contains(const K& key) const`], [Szerepel-e a kulcs.],
  [`bool erase(const K& key)`], [Törli a kulcsot és az értékét; `true`, ha a kulcs szerepelt.],
  [`V& operator[](const K& key)`], [A kulcshoz tartozó érték referenciája. Ha a kulcs még nem szerepel, előbb beszúrja `V{}` értékkel (mint a `std::unordered_map`).],
)

A konstruktor, a `size()`, a `bucketCount()` és a `loadFactor()` már kész. A javasolt `bucketIndex` és `rehash` segédfüggvényeket is meg kell írni.

== Újrahasítás (rehash)
A kitöltöttségi tényező (load factor) $alpha = "size" \/ "bucketCount"$. Ha egy *új pár beszúrása után* $alpha > 1$ (`MAX_LOAD_FACTOR`), akkor a vödrök száma *duplázódik*, és minden pár átkerül az új vödörszám szerinti helyére. Ez a `operator[]` általi beszúrásra is érvényes. Törléskor nem kell zsugorítani.

#align(center)[8 vödör: 8 elemig marad 8 vödör, a 9. beszúrás után 16, a 17. után 32 vödör lesz; 1000 elemnél 1024.]

= Megkötések

- A `std::unordered_map`, `std::unordered_set`, `std::map` és `std::set` *nem használható* (a `std::list` és a `std::vector` igen).

#forditas(
  hpp: "hash_map.hpp",
  cel: "f06_hasitas_lancolassal",
  tesztek: 10,
)

= Gondold végig

- Miért nem elég újrahasításkor csak megnövelni a vödrök tömbjét?
- Mi történik negatív `int` kulcsokkal? (`std::hash` eredménye `std::size_t`.)
- Hogyan írható meg a `find` két (const és nem const) változata kódismétlés nélkül?
- Az `operator[]` által visszaadott referencia érvényes marad-e, ha a beszúrás újrahasítást vált ki? (Gondold végig, hogyan mozognak az elemek!)

== Ellenőrző kérdések (elmélet)

+ Mennyi a keresés várható és legrosszabb futási ideje láncolt hasítótáblában az $alpha$ kitöltöttség függvényében?
+ Mi a jó hasítófüggvény ismérve? Mutass példát osztó és szorzó módszerre!
+ Miért érdemes a vödrök számát duplázni (és nem például eggyel növelni)? Mennyi így egy beszúrás amortizált költsége?
+ Mik a láncolás előnyei és hátrányai a nyílt címzéshez képest?
