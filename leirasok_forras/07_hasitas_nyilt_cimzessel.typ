#import "sablon.typ": *
#show: feladat.with(sorszam: 7, cim: "Hasítás nyílt címzéssel")

= A feladat áttekintése

A feladat egy halmaz (minden elem legfeljebb egyszer szerepel) megvalósítása *nyílt címzésű* hasítótáblával: az elemek közvetlenül a tábla celláiban vannak, ütközéskor pedig egy próbasorozat szerint másik cellát keresünk. Az `OpenHashSet` osztálysablon a `open_hash_set.hpp` fájlban található.

*Lineáris próbálást* használunk: az `x` elemhez tartozó `i`-edik próba (`i = 0, 1, 2, ...`) cellája

#align(center)[`(hasher(x) + i) % capacity()`]

Egy keresés legfeljebb `capacity()` próbát tehet. Minden cella háromféle állapotú lehet:

#table(
  columns: (auto, 1fr),
  [Állapot], [Jelentés],
  [`Empty`], [Soha nem volt benne elem; itt a keresés megállhat.],
  [`Occupied`], [Érvényes elemet tartalmaz.],
  [`Deleted`], [Törölt elem helye („sírkő”). A keresés átlép rajta, beszúráskor viszont újra felhasználható.],
)

= Megvalósítandó tagfüggvények

#table(
  columns: (auto, 1fr),
  [Tagfüggvény], [Leírás],
  [`bool insert(const T& x)`], [Beszúrja `x`-et; `true`, ha új elem volt. Ha már szerepelt, `false`, és semmi sem változik (újrahasítás sem).],
  [`bool contains(const T& x) const`], [Szerepel-e `x`.],
  [`bool erase(const T& x)`], [Törli `x`-et (a cellája `Deleted` lesz); `true`, ha szerepelt.],
)

A konstruktor, a `size()` és a `capacity()` kész; a javasolt `probe` és `rehash` segédfüggvényeket is meg kell írni.

== Újrahasítás
A `MAX_LOAD_FACTOR` értéke 0,5. Egy *új* elem beszúrása *előtt*:
+ ha `size() + 1 > capacity() * MAX_LOAD_FACTOR`, akkor `rehash(2 * capacity())`;
+ különben ha `size() + deletedCount + 1 > capacity() * MAX_LOAD_FACTOR`, akkor `rehash(capacity())`. Ez azonos méretű újrahasítás, amely csak a sírköveket takarítja el.

Újrahasításkor minden érvényes elem az új tábla szerinti helyére kerül. Így 8-as kezdőkapacitásnál 4 elemig marad 8, az 5. elemnél 16 lesz, 1000 elemnél pedig 2048.

== Példa
Legyen `hasher(x) = x` és a kapacitás 8. Az 1, 9 és 17 mind az 1-es cellára hasítódik, ezért sorban az 1., 2. és 3. cellába kerülnek. A 9 törlése után a 2. cella `Deleted` lesz. A `contains(17)` keresésnek át kell lépnie ezen a sírkövön, és meg kell találnia a 17-et. Az `insert(17)` hívásnak is `false`-t kell adnia, mert a 17 a sírkő mögött még a halmazban van.

#forditas(
  hpp: "open_hash_set.hpp",
  cel: "f07_hasitas_nyilt_cimzessel",
  tesztek: 10,
  extra: [Az időmérő tesztek a sírkövek takarítását ellenőrzik: takarítás nélkül a tábla megtelik sírkövekkel, és minden keresés a teljes táblát bejárja.],
)

#megjegyzes(cim: "Figyelem")[Ha a keresés csak az első `Empty` celláig fut, és nincs lépésszám-korlátja, akkor egy sírkövekkel teli táblában végtelen ciklusba kerülhet. Ilyenkor a tesztprogram „lefagy” annál a tesztnél, amelynek a neve utoljára megjelent.]

= Megkötések

- A `std::unordered_set`, `std::unordered_map`, `std::set` és `std::map` *nem használható*.

= Gondold végig

- Miért nem lehet törléskor egyszerűen `Empty`-re állítani a cellát?
- Beszúráskor az első sírkőbe tehető az új elem, de csak miután kiderült, hogy az elem még nem szerepel. Miért?
- Mi történik a tábla végén (körbefordulás)?

== Ellenőrző kérdések (elmélet)

+ Mi az elsődleges csomósodás (primary clustering), és miért jellemző a lineáris próbálásra?
+ Hogyan működik a négyzetes próbálás és a kettős hasítás? Milyen feltétel mellett járják be az összes cellát?
+ Miért kell nyílt címzésnél a kitöltöttséget 1 alatt tartani? Hogyan függ a sikertelen keresés várható lépésszáma az $alpha$ kitöltöttségtől?
+ Mik a nyílt címzés előnyei és hátrányai a láncoláshoz képest?
