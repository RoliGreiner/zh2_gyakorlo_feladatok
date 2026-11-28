#import "sablon.typ": *
#show: feladat.with(sorszam: 11, cim: "Rendezés és hasítás együtt")

= A feladat áttekintése

Sok gyakorlati probléma megoldásához egyszerre kell hasítás (gyors keresés, számlálás, csoportosítás) és rendezés. A feladatban négy ilyen problémát kell megoldani a `sort_and_hash.hpp` fájlban. A hasításhoz *használható* a `std::unordered_map` és a `std::unordered_set` (vagy a 6–7. feladatban megírt saját hasítótábla). A rendezést viszont *saját kódnak* kell végeznie: használható például a korábbi feladatok valamelyik algoritmusa.

= Megvalósítandó függvények

```cpp
std::vector<int> sortByFrequency(const std::vector<int>& v);

std::string anagramKey(const std::string& word);
std::vector<std::vector<std::string>>
    groupAnagrams(const std::vector<std::string>& words);

std::size_t longestRunSorting(std::vector<int> v);
std::size_t longestRunHashing(const std::vector<int>& v);

std::vector<std::string>
    topKFrequent(const std::vector<std::string>& words, std::size_t k);
```

== `sortByFrequency` – gyakoriság szerinti rendezés
Az elemeket előfordulásuk száma szerint *csökkenő* sorrendbe rendezi. Minden érték annyiszor szerepel az eredményben, ahányszor a bemenetben, egymás mellett. Azonos gyakoriságú értékek az *első előfordulásuk* sorrendjében követik egymást. A várható futási idő $O(n)$; gondold végig, mekkora lehet legfeljebb egy gyakoriság!

#align(center)[`[4, 6, 2, 6, 4, 4, 8]` #h(0.3em) ⟶ #h(0.3em) `[4, 4, 4, 6, 6, 2, 8]`]

== `anagramKey` és `groupAnagrams` – anagrammák
Két szó anagramma, ha ugyanazokból a betűkből áll, ugyanannyiból. A szavak csak `a`–`z` kisbetűket tartalmazhatnak, más karakter esetén mindkét függvény `std::invalid_argument` kivételt dob.
- Az `anagramKey` a szó betűit ábécérendben adja vissza (`"listen"` ⟶ `"eilnst"`). *Leszámláló rendezéssel* dolgozzon, $O("hossz" + 26)$ időben.
- A `groupAnagrams` csoportosítja az anagrammákat. A csoportok az első tagjuk előfordulásának sorrendjében, a csoporton belül a szavak a bemeneti sorrendben következnek (az ismétlődő szavak is). Várható futási ideje a szavak összhosszában lineáris.

#align(center)[`[eat, tea, tan, ate, nat, bat]` #h(0.3em) ⟶ #h(0.3em) `[[eat, tea, ate], [tan, nat], [bat]]`]

== `longestRunSorting` és `longestRunHashing` – leghosszabb egymást követő számsorozat
A legnagyobb $k$, amelyre valamely $x$ esetén $x, x+1, dots, x+k-1$ mind szerepel a vektorban. Az elemek sorrendje és ismétlődése nem számít, üres vektorra az eredmény 0. Például `[100, 4, 200, 1, 3, 2]` esetén az eredmény 4 (1, 2, 3, 4). Ugyanezt két módszerrel kell megoldani:
- `longestRunSorting`: saját rendezéssel, majd egy lineáris bejárással;
- `longestRunHashing`: rendezés nélkül, hasító halmazzal, *várhatóan $O(n)$* időben. Egy 10 000 elemű bemenetre 100 ms az időkorlát.

A teljes `int` tartomány előfordulhat (`INT_MIN`, `INT_MAX` is): vigyázz a túlcsordulásra!

== `topKFrequent` – a $k$ leggyakoribb szó
A $k$ leggyakoribb szót adja vissza gyakoriság szerint *csökkenő* sorrendben, azonos gyakoriság esetén *ábécérendben*. Ha $k$ nagyobb a különböző szavak számánál, az összes különböző szót visszaadja. A futási idő $O(n + m log m)$ legyen, ahol $m$ a különböző szavak száma.

#align(center)[`[i, love, leetcode, i, love, coding]`, $k = 3$ #h(0.3em) ⟶ #h(0.3em) `[i, love, coding]`]

= Megkötések

- Nem használható: `std::sort`, `std::stable_sort`, `std::partial_sort`, `std::nth_element`, `std::make_heap` / `std::sort_heap`, `std::priority_queue`, `std::map`, `std::multimap`, `std::set`, `std::multiset`.
- Használható: `std::unordered_map`, `std::unordered_set`, `std::vector`, `std::string`.

#forditas(
  hpp: "sort_and_hash.hpp",
  cel: "f11_rendezes_es_hasitas",
  tesztek: 14,
  extra: [Az időmérő tesztek korlátai bőkezűek, egy helyes megoldás Debug módban is a korlát töredéke alatt fut. A négyzetes megoldás viszont `TIMEOUT` üzenettel elbukik.],
)

= Gondold végig

- `sortByFrequency`: melyik lineáris idejű rendezés illik ide, ha a rendezési kulcs (a gyakoriság) $1$ és $n$ közé esik?
- `longestRunHashing`: ha minden elemtől felfelé lépkedve számolsz, miért lehet négyzetes a futási idő? Honnan érdemes egyáltalán elindulni?
- `topKFrequent`: a rendezésnél két kulcs is van. Hogyan írható meg ez egyetlen összehasonlító függvénnyel?

== Ellenőrző kérdések (elmélet)

+ Hasonlítsd össze a „rendezés, majd lineáris bejárás” és a „hasítás” megközelítést futási idő, memóriaigény és legrosszabb eset szempontjából!
+ Miért csak *várhatóan* $O(n)$ a hasításos megoldás? Milyen bemenet ronthatja el?
+ Hogyan dönthető el egy tömbről, hogy van-e benne ismétlődő elem, rendezéssel és hasítással? Mennyi a két módszer futási ideje?
+ Miért kell a hasítótábla kulcsához (`anagramKey`) rendezett alakot választani? Mi lenne egy jó alternatív kulcs?
