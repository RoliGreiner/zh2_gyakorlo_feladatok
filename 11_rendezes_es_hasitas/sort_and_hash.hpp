#ifndef SORT_AND_HASH_HPP
#define SORT_AND_HASH_HPP

#include <cstddef>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

// ===========================================================================
//  11. gyakorló feladat: Rendezés és hasítás együtt
//
//  Hasításhoz HASZNÁLHATÓ: std::unordered_map, std::unordered_set
//  (vagy a 6-7. feladatban megírt saját hasítótábla).
//  A rendezést viszont neked kell megírnod -- NEM használható:
//  std::sort, std::stable_sort, std::partial_sort, std::nth_element,
//  std::make_heap / std::sort_heap, std::priority_queue,
//  std::map, std::multimap, std::set, std::multiset.
//  Saját segédfüggvényeket (pl. egy rendezőt) nyugodtan írhatsz ebbe a fájlba.
//
//  A (void)x; sorok csak a "nem használt paraméter" figyelmeztetést nyomják el,
//  a megoldás megírása után nyugodtan törölhetők.
// ===========================================================================

// ---------------------------------------------------------------------------
//  1. Gyakoriság szerinti rendezés
//  Az elemeket előfordulásuk száma szerint CSÖKKENŐ sorrendbe rendezi; minden
//  érték annyiszor szerepel az eredményben, ahányszor a bemenetben, egymás
//  mellett. Azonos gyakoriságú értékek az ELSŐ ELŐFORDULÁSUK sorrendjében
//  követik egymást.
//      [4, 6, 2, 6, 4, 4, 8]  ->  [4, 4, 4, 6, 6, 2, 8]
//  Várható futási idő: O(n). (Mekkora lehet legfeljebb egy gyakoriság?)
// ---------------------------------------------------------------------------
inline std::vector<int> sortByFrequency(const std::vector<int>& v) {
    // TODO
    (void)v;
    return {};
}

// ---------------------------------------------------------------------------
//  2. Anagrammák
//  Két szó anagramma, ha ugyanazokból a betűkből (ugyanannyiból) áll.
//  A szavak csak 'a'..'z' kisbetűket tartalmazhatnak; más karakter esetén
//  std::invalid_argument kivétel.
//
//  anagramKey: a szó betűi ábécérendben, pl. "listen" -> "eilnst".
//  LESZÁMLÁLÓ rendezéssel készüljön, O(hossz + 26) időben.
//
//  groupAnagrams: az anagrammák csoportjai. A csoportok az első tagjuk
//  előfordulásának sorrendjében, a csoporton belül a szavak a bemeneti
//  sorrendben (ismétlődő szavak is) követik egymást.
//      [eat, tea, tan, ate, nat, bat] -> [[eat, tea, ate], [tan, nat], [bat]]
//  Várható futási idő: O(a szavak összhossza).
// ---------------------------------------------------------------------------
inline std::string anagramKey(const std::string& word) {
    // TODO
    (void)word;
    return "TODO";
}

inline std::vector<std::vector<std::string>> groupAnagrams(const std::vector<std::string>& words) {
    // TODO
    (void)words;
    return {};
}

// ---------------------------------------------------------------------------
//  3. Leghosszabb egymást követő számsorozat
//  A leghosszabb olyan k, hogy valamely x-re x, x+1, ..., x+k-1 mind
//  szerepel a vektorban (a sorrendjük és az ismétlődések nem számítanak).
//      [100, 4, 200, 1, 3, 2]  ->  4   (1, 2, 3, 4)
//  Üres vektorra 0. Figyelj a teljes int tartományra (INT_MIN, INT_MAX)!
//
//  Két megoldást kell írni:
//    - longestRunSorting: saját rendezéssel (pl. a korábbi feladatok
//      valamelyik algoritmusával), majd egy lineáris bejárással;
//    - longestRunHashing: rendezés nélkül, hasító halmazzal, várhatóan O(n)
//      időben.
// ---------------------------------------------------------------------------
inline std::size_t longestRunSorting(std::vector<int> v) {
    // TODO
    (void)v;
    return 12345;
}

inline std::size_t longestRunHashing(const std::vector<int>& v) {
    // TODO
    (void)v;
    return 12345;
}

// ---------------------------------------------------------------------------
//  4. A k leggyakoribb szó
//  A k leggyakoribb szó, gyakoriság szerint CSÖKKENŐ sorrendben; azonos
//  gyakoriság esetén ÁBÉCÉRENDBEN (std::string operator< szerint).
//  Ha k nagyobb a különböző szavak számánál, az összes különböző szót adja.
//  Várható futási idő: O(n + m log m), ahol m a különböző szavak száma
//  (vagy jobb).
// ---------------------------------------------------------------------------
inline std::vector<std::string> topKFrequent(const std::vector<std::string>& words, std::size_t k) {
    // TODO
    (void)words;
    (void)k;
    return {};
}

#endif // SORT_AND_HASH_HPP
