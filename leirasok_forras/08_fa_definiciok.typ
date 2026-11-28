#import "sablon.typ": *
#show: feladat.with(sorszam: 8, cim: "Piros-fekete fák és 2-3 fák definíciója")

= A feladat áttekintése

Ebben a feladatban nem kell fát építeni vagy módosítani. A kapott fákról kell eldönteni, hogy megfelelnek-e a piros-fekete fa, illetve a 2-3 fa definíciójának, és ki kell számolni néhány, a definícióból következő korlátot. A függvények a `tree_definitions.hpp` fájlban találhatók; a csúcsok szerkezete adott.

= Piros-fekete fák

```cpp
enum class Color { Red, Black };
struct RBNode { int key; Color color; RBNode* left; RBNode* right; };
```

A `nullptr` gyerek a (fekete) NIL levelet jelenti. Egy bináris fa akkor *piros-fekete fa*, ha
+ bináris keresőfa: minden csúcsra a *bal részfa összes* kulcsa kisebb, a *jobb részfa összes* kulcsa nagyobb a csúcs kulcsánál (ismétlődő kulcs nem lehet);
+ a gyökér fekete (az üres fa is érvényes);
+ piros csúcsnak nincs piros gyereke;
+ minden gyökér–levél úton ugyanannyi fekete csúcs van.

*Fekete magasság* (ebben a feladatban): a gyökértől egy NIL levélig vezető úton lévő fekete csúcsok száma, *a gyökeret is beleszámolva*, a NIL leveleket nem. Az üres fáé 0.

```text
            13(F)                 Érvényes piros-fekete fa,
         /         \              fekete magassága: 2
      8(P)          17(P)         (pl. a 13 -> 8 -> 1 -> NIL úton
     /    \        /     \         a 13 és az 1 fekete)
   1(F)  11(F)  15(F)    25(F)
     \                  /    \
     6(P)            22(P)   27(P)
```

#table(
  columns: (auto, 1fr),
  [Függvény], [Leírás],
  [`int blackHeight(const RBNode* root)`], [A fekete magasság; ha nem minden gyökér–levél úton ugyanannyi a fekete csúcs, akkor −1. (Csak a színeket nézi.)],
  [`bool isBST(const RBNode* root)`], [Bináris keresőfa-e (1. feltétel). A kulcsok a teljes `int` tartományból jöhetnek!],
  [`bool isRedBlack(const RBNode* root)`], [Érvényes piros-fekete fa-e (mind a 4 feltétel).],
)

= 2-3 fák

```cpp
struct Node23 { int keyCount; int keys[2]; Node23* children[3]; };
```

A `keyCount == 1` *2-csúcsot* jelöl: egy kulcsa (`keys[0]`) és legfeljebb két gyereke (`children[0]`, `children[1]`) van. A `keyCount == 2` *3-csúcsot* jelöl: két kulcsa és legfeljebb három gyereke van. Egy fa akkor *2-3 fa* (az üres fa is az), ha
+ minden csúcs 2-csúcs vagy 3-csúcs (`keyCount` értéke 1 vagy 2), és egy 3-csúcsban `keys[0] < keys[1]`;
+ levélnek *minden* gyerekmutatója `nullptr`; belső csúcsnak *pontosan* `keyCount + 1` nem-null gyereke van (az első `keyCount + 1` helyen), a többi mutató `nullptr`;
+ rendezett: a `children[0]` összes kulcsa `<` `keys[0]` `<` a `children[1]` összes kulcsa (3-csúcsban még `<` `keys[1]` `<` a `children[2]` összes kulcsa);
+ minden levél ugyanazon a szinten van.

#table(
  columns: (auto, 1fr),
  [Függvény], [Leírás],
  [`bool is23Tree(const Node23* root)`], [Érvényes 2-3 fa-e.],
  [`int height23(const Node23* root)`], [Egy érvényes 2-3 fa szintjeinek száma (üres fa: 0, egyetlen levél: 1).],
  [`long long minKeys23(int h)` \ `long long maxKeys23(int h)`], [Egy $h$ szintű 2-3 fában tárolható kulcsok minimális, illetve maximális száma ($h >= 0$).],
  [`int minHeight23(long long n)` \ `int maxHeight23(long long n)`], [Az $n$ kulcsot tartalmazó 2-3 fa legkisebb, illetve legnagyobb lehetséges szintszáma: a legkisebb $h$, amelyre `maxKeys23(h)` $>= n$, illetve a legnagyobb $h$, amelyre `minKeys23(h)` $<= n$.],
)

#forditas(
  hpp: "tree_definitions.hpp",
  cel: "f08_fa_definiciok",
  tesztek: 11,
)

= Gondold végig

- Miért nem elég a keresőfa-tulajdonságot csak a szülő–gyerek párokra ellenőrizni? Adj ellenpéldát!
- Hogyan kezelhetők a kulcsok határai, ha `INT_MIN` és `INT_MAX` is előfordulhat kulcsként?
- Elég-e egyetlen bejárás a fekete magasság kiszámításához és ellenőrzéséhez?

== Ellenőrző kérdések (elmélet)

+ Legfeljebb milyen magas lehet egy $n$ belső csúcsú piros-fekete fa? Miért?
+ Hogyan feleltethető meg egy piros-fekete fa egy 2-3-4 fának (illetve speciális esetben egy 2-3 fának)?
+ Hány kulcsot tartalmazhat legalább és legfeljebb egy $h$ szintű 2-3 fa? Mi következik ebből a magasságára?
+ Milyen műveletekkel tartható karban a 2-3 fa kiegyensúlyozottsága beszúráskor?
