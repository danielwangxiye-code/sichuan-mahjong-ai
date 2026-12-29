# From competitive programming to a Mahjong discard analyzer

[Project home](../README.en.md) · [简体中文](learning.md) · [C++ source](../win/main.cpp)

My first DFS answered one question. Can this hand win? Ranking discards added a harder one. When no discard leaves a ready hand, how do I compare the alternatives?

[Hand representation](#hand) · [References](#reference) · [Parsing](#parse) · [Search](#search) · [Draws](#discard) · [Sorting](#sort) · [Building](#build) · [Regression cases](#cases)

<a name="hand"></a>

## 1. What does the array store?

[Types](../win/main.cpp#L9-L21) · [Parser](../win/main.cpp#L148-L167)

Moving from contest code to Clang on a Mac gave me a reason to learn which headers provide the library features I use. The project includes `<array>`, `<vector>`, `<optional>` and `<format>` directly. The snippets follow the source file's `using namespace std;`.

```cpp
constexpr int TILE_TYPES = 27;
using TileCount = array<int, TILE_TYPES>;
TileCount hand{};
```

`constexpr` supplies the array size at compile time. `using` names the type. Only the third line creates a hand and zero-initializes its counts. The number of tile types is fixed, while the number of legal discards varies. That distinction led me to `std::array` for a hand and `std::vector` for the options.

I first stored a list of individual tile IDs. The win check needs a frequency table. In `1123w` the first three slots hold `2, 1, 1`. The second copy of `1w` increments the first slot again.

The index is `suit * 9 + rank - 1`. For example, `5t` goes into slot 13. In `for (int i : hand)`, each `i` is a count between 0 and 4. Using it as an index would never reach slot 13. A range-based loop works nicely when I only need the counts, as in `pairs += count / 2`.

<a name="reference"></a>

## 2. Which kind of parameter do I want?

[Pair selection](../win/main.cpp#L49-L59) · [Recursive search](../win/main.cpp#L23-L47) · [Seven pairs](../win/main.cpp#L61-L69)

| Parameter | Example | Effect |
| --- | --- | --- |
| `TileCount tiles` | `isStandardWin` | Passing a hand variable gives the function a copy to work on. |
| `TileCount& tiles` | `dfs` | Recursive calls share one array. Each branch must undo its changes. |
| `const TileCount& tiles` | `isSevenPairs` | The function reads the original hand and cannot modify it through this parameter. |
| `int missingSuit` | `canWin` | A suit number is cheap to pass by value. |

In a function parameter, `int a[27]` adjusts to `int* a`. A `TileCount` parameter keeps the length in its type and supports copying the entire array.

The difference between assignment and rebinding clicked for me with this example.

```cpp
int a = 18, b = 30;
int* p = &a;
int& r = a;
p = &b;
r = b;
b = 100;
```

Now `a` and `r` both read 30. The pointer follows `b`, so `*p` reads 100. Assigning to `r` wrote into `a` and left the reference bound to it.

<a name="parse"></a>

## 3. Which suit does the first digit belong to?

[parseHand](../win/main.cpp#L148-L167) · [Input checks](../win/main.cpp#L258-L286)

Reading `123w456t` backwards tells me the suit before I reach its digits. A starting suit of `-1` catches a missing final suit marker in `123w456`.

I tried `auto i = input.size() - 1` with the loop condition `i >= 0`. The inferred type was unsigned, so decrementing zero wrapped around. The current loop uses `int`. A safer C++20 alternative is to include `<iterator>` and use a signed size **before** subtraction.

```cpp
for (auto i = std::ssize(input) - 1; i >= 0; --i) {
    // Read input[i].
}
```

C++17's `std::optional<TileCount>` reminds me of Haskell's `Maybe`. Parsing returns a hand on success or `std::nullopt` on failure. After `if (!result)` handles the empty case, `*result` accesses the stored value through an overloaded dereference operator. `TileCount tiles = *result;` copies the hand.

The program then checks for exactly 14 tiles and at most four of each type. A successful process exits with status 0. The project uses status 2 for a malformed hand. Inside the program, the Boolean returned by `canWin` answers a separate question about the hand itself.

<a name="search"></a>

## 4. From finding a win to minimizing shanten

[Win check](../win/main.cpp#L23-L59) · [Shanten search](../win/main.cpp#L178-L244)

A win check can return as soon as one decomposition works. The shanten search keeps the best score across branches. I once updated that score but forgot to return it to the caller. The compiler caught it with `-Wreturn-type`.

Every call picks the **first remaining tile**. If it is `5w`, all the smaller character tiles are already gone. Only `567w` can form a sequence starting from this tile. Checking `index < TILE_TYPES` before reading `tiles[index]` also uses short-circuit evaluation to avoid reading past the end.

The seven choices are a triplet, a sequence, a pair kept as a partial set, two adjacent tiles, two tiles separated by one rank, the hand's final pair, or an isolated tile. Each branch removes tiles, recurses and restores the counts.

| State | Decision |
| --- | --- |
| `meld + taatsu > 4` or `pair > 1` | Prune this path by returning 100. |
| `meld + taatsu == 4` | Keep going. The remaining tiles might still supply the final pair. |
| No tiles left | Score the decomposition as `8 - 2 * meld - taatsu - pair`. |

Here `taatsu` counts partial sets and `pair` records whether the final pair is reserved. For seven pairs, this project treats four identical tiles as two pairs. It computes `6 - sum(count / 2)` with integer division and takes the lower score across the two hand types. The approximation has [known limitations](#cases).

One missing branch changed the answer for `123456789w1377t`. Three sequences and a pair leave `13t`. Recognizing that gap brings the hand from an incorrect score of 1 to 0. Drawing `2t` wins.

<a name="discard"></a>

## 5. Why use 13 tiles for shanten and 14 for availability?

[Discard options](../win/main.cpp#L96-L117) · [Improving draws](../win/main.cpp#L246-L256)

```cpp
tiles[i]--;
auto shanten = calculateShanten(tiles);
auto effectiveTiles = getEffectiveTiles(tiles, missingSuit, shanten);
tiles[i]++;
```

Each candidate leaves a different 13-tile hand. I evaluate that hand, then try each possible draw to see whether it lowers the score. Passing the baseline score to `getEffectiveTiles` saves a duplicate DFS.

Restoring the hand too early gave every discard the same score. But I do need the original 14 tiles when estimating availability. If I hold two copies of `2t` and discard one, one remains in my hand and one is on the table. Only `4 - 2 = 2` copies can remain elsewhere. This is why `countRemainingTiles` runs after the restoration.

<a name="sort"></a>

## 6. How do I order and print a list of options?

[Sorting and formatting](../win/main.cpp#L119-L146)

`DiscardOption` groups a discard, its shanten, its improving draws and their remaining count. A `vector<DiscardOption>` holds all options. Iterating with `const auto&` avoids copying the nested vector on every pass.

```cpp
sort(options.begin(), options.end(), compare);
```

`begin()` identifies the start and `end()` is one past the last element. The comparator answers whether the first option should precede the second. Lower shanten wins, then more copies left, then more distinct improving draws, then a lower tile index. Equal options must compare false, including when comparing one object with itself.

A small Lambda can illustrate the first criterion. The project uses a named function for the full comparison.

```cpp
auto fewerSteps = [](const auto& a, const auto& b) {
    return a.shanten < b.shanten;
};
```

The empty brackets capture no local variables. Haskell's `sortBy` expects a comparison returning an ordering. The C++ predicate returns a Boolean and `std::sort` reorders the vector in place.

C++20's `std::format` builds a string that `cout` prints. In the data rows, `{:<8}` aligns left, `{:^8}` centers and `{:>10}` aligns right. Widths are minimums. Putting the variable-length list of draws last keeps the numeric columns aligned.

```cpp
cout << format("{:<8}{:^8}{:>10}  {}\n", "5万", 0, 7, "1万 4万 9万");
```

<a name="build"></a>

## 7. Why did the editor flag code that compiled?

The [root Makefile](../Makefile) delegates to [win/Makefile](../win/Makefile). I use `make` to build and `make run` to build and run. Adding prompts made it clear when `cin` was waiting for input.

- **Forward declarations** let the compiler check a call before reaching the function body. [Two declarations](../win/main.cpp#L20-L21) make the shanten and improving-draw functions visible to the discard generator.
- **Editor settings** are separate from the build. Clang accepted `optional` and `nullopt` while VS Code reported three errors. Matching the local extension's `C_Cpp.default.cppStandard` to the Makefile's C++20 setting cleared them.
- **Warnings** helped catch an unused variable, a missing return and a hard-to-read mix of `&&` and `||`. I use `make -B` for a fresh build with `-Wall -Wextra`.

<a name="cases"></a>

## 8. Cases to keep for the next round of tests

These reproduce current limitations. Each entry combines the hand and suit number.

| Input | Observed behavior | What to check next |
| --- | --- | --- |
| `123456789w22345t 1` | Every bamboo discard shows zero shanten. | Four bamboo tiles still have to go. Exclude them from combinations the hand can keep. |
| `1111w123456789t9p 2` | Discarding `9p` shows zero shanten with no winning draw. | The hand already holds all four `1w` tiles. It cannot wait for a fifth. |
| `11112223w134789t 2` | Discarding `1w` still lists `1w` as an improving draw. | Count the discard among the known copies and exclude exhausted types from the list and tie-break. |
| `11123499ww123789p 1` | Two consecutive suit markers pass validation. | Require digits before each suit marker. |
| `11123499w123789p 1abc` | Integer extraction accepts the leading 1. | Check the entire token and handle failed reads. |

For a 13-tile hand that has cleared its missing suit and scores zero, a useful cross-check is to enumerate legal winning draws with `getWinningTiles`. That reuses the win check to catch cases where the shanten formula overlooks the four-copy limit.
