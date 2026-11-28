#import "sablon.typ": *
#show: feladat.with(sorszam: 9, cim: "Piros-fekete fa")

= A feladat áttekintése

A feladat egy halmaz (minden kulcs legfeljebb egyszer) megvalósítása *piros-fekete fával*, a klasszikus, *alulról felfelé javító* beszúrással: előbb a szokásos keresőfás beszúrás történik, majd a beszúrt csúcstól felfelé haladva átszínezéssel és forgatásokkal áll helyre a piros-fekete tulajdonság. A törlés *bónusz* feladat. Az `RBTree` osztálysablon a `rb_tree.hpp` fájlban található:

```cpp
template <typename T>
class RBTree {
public:
    enum class Color { Red, Black };
    struct Node { T key; Color color; Node* left; Node* right; Node* parent; };
    // ...
private:
    Node* root = nullptr;
    std::size_t count = 0;
};
```

A NIL leveleket `nullptr` jelöli (nincs külön őrszem csúcs), ezek feketék. Minden csúcs `parent` mutatója a szülőjére mutat, a gyökéré `nullptr`. A kulcsok összehasonlítására az `operator<` használható. Minden művelet után teljesülnie kell a piros-fekete tulajdonságoknak (keresőfa, fekete gyökér, nincs piros–piros szülő–gyerek pár, minden gyökér–levél úton ugyanannyi fekete csúcs).

= Megvalósítandó tagfüggvények

#table(
  columns: (auto, 1fr),
  [Tagfüggvény], [Leírás],
  [`bool insert(const T& key)`], [Beszúrja a kulcsot (az új csúcs piros), majd helyreállítja a tulajdonságokat. `true`, ha a kulcs új volt; ha már szerepelt, `false`, és a fa nem változik.],
  [`bool contains(const T& key) const`], [Szerepel-e a kulcs; $O(log n)$.],
  [`bool erase(const T& key)` *(bónusz)*], [Törli a kulcsot, majd helyreállítja a tulajdonságokat; `true`, ha a kulcs szerepelt.],
  [`~RBTree()`], [Felszabadítja az összes csúcsot (a `destroy` segédfüggvénnyel).],
)

A `size()` és a `getRoot()` kész; a `size()` a `count` adattagot adja vissza, ezt a műveleteknek karban kell tartaniuk. A javasolt segédfüggvények: `rotateLeft`, `rotateRight`, `insertFixup`, `destroy`, valamint a törléshez `transplant`, `eraseFixup` és `minimum`. A forgatásoknál a `parent` mutatókat és szükség esetén a `root`-ot is frissíteni kell.

= A tesztek kimenete

A tesztek a `getRoot()` segítségével bejárják a fát, és ellenőrzik a tulajdonságokat (a `parent` mutatókat és a `size()` értékét is). Hiba esetén szövegesen kiírják, melyik szabály sérült. Kis esetekben a fa pontos alakját is ellenőrzik, a következő jelöléssel: kulcs, majd szín (`B`: fekete, `R`: piros), zárójelben a bal és a jobb részfa, a hiányzó gyerek jele `-`.

#table(
  columns: (auto, 1fr),
  [Beszúrási sorrend], [Elvárt alak],
  [`1, 2, 3` (és `3, 2, 1`, `1, 3, 2`, `3, 1, 2`)], [`2B(1R,3R)`],
  [`1, 2, 3, 4`], [`2B(1B,3B(-,4R))`],
  [`11, 2, 14, 1, 7, 15, 5, 8`], [`11B(2R(1B,7B(5R,8R)),14B(-,15R))`],
  [… majd `4`], [`7B(2R(1B,5B(4R,-)),11R(8B,14B(-,15R)))`],
)

A nagyobb tesztek 1000 elemet növekvő sorrendben, illetve 5000 véletlen elemet szúrnak be, és azt is ellenőrzik, hogy a fa magassága legfeljebb $2 log_2(n+1)$. A bónusz tesztek nevét `[Bónusz]` előtag jelöli.

= Megkötések

- A `std::set`, `std::map`, `std::multiset` és `std::multimap` *nem használható*.

#forditas(
  hpp: "rb_tree.hpp",
  cel: "f09_piros_fekete_fa",
  tesztek: 13,
)

= Gondold végig

- Mi történik forgatáskor, ha a forgatott csúcs a gyökér? Mely csúcsok `parent` mutatói változnak?
- Mikor ér véget a beszúrás utáni javítás? Mi a teendő a gyökér színével a végén?
- A „nagybácsi” (a szülő testvére) lehet `nullptr` is. Milyen színűnek számít ilyenkor?
- Törlésnél a javítandó `x` csúcs lehet `nullptr`. Honnan tudható ilyenkor a szülője és a testvére?

== Ellenőrző kérdések (elmélet)

+ Miért piros az újonnan beszúrt csúcs? Melyik tulajdonság sérülhet a beszúrás után?
+ Milyen esetek fordulhatnak elő a beszúrás utáni javításkor (a nagybácsi színe és a csúcs helyzete szerint)?
+ Legfeljebb hány forgatás történik egy beszúráskor, illetve egy törléskor?
+ Mennyi a beszúrás, a keresés és a törlés futási ideje? Miért?
