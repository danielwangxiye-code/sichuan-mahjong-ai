# Step 3 · Discard choice

[← Winning draws](02-waits.en.md) · [Learning index](../learning.en.md) · [简体中文](03-discard.md)

**Question**　I hold the Step 2 hand, `1112399w123789p`, with bamboo as the missing suit. If I draw `5w`, what should I discard?

<a name="rank"></a>

## 3.1　Why do seven improving tiles after discarding 5w beat 28 after discarding 9w?

Run `make run` and enter these two lines.

```text
11123599w123789p
1
```

| Discard | Shanten | Improving draws | Copies left | What does the next improving tile do? |
| --- | ---: | --- | ---: | --- |
| `5w` | 0 | `1w`, `4w`, `9w` | 7 | Wins |
| `2w` | 0 | `4w` | 4 | Wins |
| `9w` | 1 | `1w` through `9w` | 28 | Reaches a ready hand |

[Step 2](02-waits.en.md#count) accounts for the seven winning tiles after discarding `5w`. The 28 tiles after discarding `9w` do something different. For example, draw `4w` and discard the remaining `9w`. The resulting `1112345w123789p` is now ready.

**Shanten** measures how many steps remain to a ready hand. A score of −1 means a win, and 0 means ready. **Ukeire** counts the available tiles that lower that score. The program compares distance first and then counts how many tiles get us one step closer.

<a name="search"></a>

## 3.2　How does a yes-or-no DFS become a search for minimum shanten?

[Win check](../../win/main.cpp#L30-L66) · [Standard-hand shanten](../../win/main.cpp#L195-L249)

A win check can return as soon as one decomposition works. The shanten search keeps the best score across branches. I once updated that score but forgot to return it to the caller. The compiler caught it with `-Wreturn-type`.

The seven choices are a triplet, a sequence, a pair kept as a partial set, two adjacent tiles, two tiles separated by one rank, the hand's final pair, or an isolated tile. Each branch removes tiles, recurses and restores the counts.

| State | Decision |
| --- | --- |
| `meld + taatsu > 4` or `pair > 1` | Prune this path by returning 100. |
| `meld + taatsu == 4` | Keep going. The remaining tiles might still supply the final pair. |
| No tiles left | Score the decomposition as `8 - 2 * meld - taatsu - pair`. |

Here `meld` counts complete sets, `taatsu` counts partial sets and `pair` records whether the final pair is reserved. [`calculateShanten`](../../win/main.cpp#L251-L274) takes the lower of the standard-hand DFS and [seven-pairs DP](#seven-pairs) scores, applies the missing-suit bound and checks for live waits. A hand with [two groups of four matching tiles](#cases) still exposes a problem with the DFS.

One missing branch changed the answer for `123456789w1377t`. Three sequences and a pair leave `13t`. Recognizing that gap brings the hand from an incorrect score of 1 to 0. Drawing `2t` wins.

<a name="discard"></a>

## 3.3　If I hold four copies of 1w and discard one, why can’t I draw another?

[Discard options](../../win/main.cpp#L111-L126) · [Improving draws](../../win/main.cpp#L276-L286)

Enter `11112223w134789t` and clear dots. My first version checked only the 13 tiles left after a discard. It saw three copies of `1w` and listed a fourth as an improving draw. I now use `visibleTiles` to track known copies outside the hand.

```cpp
tiles[i]--;
visibleTiles[i]++;
auto shanten = calculateShanten(tiles, missingSuit, visibleTiles);
auto effectiveTiles = getEffectiveTiles(tiles, missingSuit, shanten, visibleTiles);
tiles[i]++;
visibleTiles[i]--;
```

| When | Copies of 1w in hand | Exposed | At most left to draw |
| --- | ---: | ---: | ---: |
| Before the trial | 4 | 0 | 0 |
| After discarding 1w | 3 | 1 | 0 |
| After restoring the hand | 4 | 0 | 0 |

The discard changes where a tile is. The total number of known copies stays constant. I evaluate shanten with 13 tiles and can compute `4 - tiles[i] - visibleTiles[i]` after restoring both arrays. In this example the list shrank from eight types to **seven**. The total stayed at **22 copies** because the extra type had none left.

The CLI initializes all visible counts to zero and tracks the discard being simulated. I can pass earlier discards directly to the [winning-draw function](02-waits.en.md#count) in a test.

<a name="sort"></a>

## 3.4　How do I sort and print the options?

[Sorting and formatting](../../win/main.cpp#L128-L155)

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

## 3.5　Why does the editor flag code that compiles?

The [root Makefile](../../Makefile) delegates to [win/Makefile](../../win/Makefile). I use `make` to build and `make run` to build and run. Adding prompts made it clear when `cin` was waiting for input.

- **Forward declarations** let `calculateShanten` call the seven-pairs DP before its definition. When adding `visibleTiles`, I needed to check the [declarations](../../win/main.cpp#L25-L28), function definitions and calls together.
- **Editor settings** are separate from the build. Clang accepted `optional` and `nullopt` while VS Code reported three errors. Matching the local extension's `C_Cpp.default.cppStandard` to the Makefile's C++20 setting cleared them.
- **Warnings** helped catch an unused variable, a missing return and a hard-to-read mix of `&&` and `||`. I use `make -B` for a fresh build with `-Wall -Wextra`.

<a name="missing-suit"></a>

## 3.6　With four tiles still to clear, why is the lower bound sometimes 4 and sometimes 3?

Try `123456789w22345t` and clear bamboo. Discarding `2t` leaves `2345t`. The original DFS treated `234t` as a sequence and `5t` as a wait for the pair. It reported zero shanten even though all four bamboo tiles had to go.

The [current calculation](../../win/main.cpp#L251-L274) counts the total tiles and the tiles to clear before removing that suit from the hand used to evaluate its shape.

```cpp
int lowerBound = (totalCount == 14) ? missingCount - 1 : missingCount;
int result = max(shanten, lowerBound);
```

- **13 tiles**　Clearing four bamboo tiles takes at least four draws and discards.
- **14 tiles**　Draw `1p` and the hand still has four bamboo tiles. One can go immediately, leaving at least three more turns.
- **A winning hand**　With 14 tiles and the missing suit cleared, the bound is −1. A winning score stays at −1.

The conditional operator `? :` selects the bound. One turn can improve the shape and clear a tile at the same time. I combine those constraints with `max`. Either hand type can win, so I use `min` to choose between a standard hand and seven pairs.

<a name="seven-pairs"></a>

## 3.7　Why switch from counting pairs to dynamic programming?

[Original count](../../win/main.cpp#L187-L193) · [Seven-pairs DP in use](../../win/main.cpp#L303-L325)

Take `11224455w77889t` with dots cleared. The hand has six pairs and a single `9t`. With the other three copies of `9t` exposed, I need a different target. For example, two more copies of `1w` turn the four copies into two pairs. In a direct test, adding the three exposed tiles raised seven-pairs shanten **from 0 to 1**.

**State**　`dp[i][j]` is the fewest draws needed to make `j` pairs from the first `i` tile types. Set `dp[0][0] = 0` and initialize the rest to `INF`. Type `i` in this table uses the zero-based count `tiles[i - 1]`.

**Transition**　I worked through `111223w` by hand, aiming for four pairs from three types. I have one copy of `3w`. Let it contribute `k` pairs.

| Pairs from 3w | Pairs needed from the first two types | Total draws |
| --- | --- | --- |
| 0 | 4 | `dp[2][4] + 0 = 3` |
| 1 | 3 | `dp[2][3] + 1 = 2` |
| 2 | 2 | `dp[2][2] + 3 = 3` |

The minimum is two draws. I initially used column `k` in the previous row. Once the current type contributes `k` pairs, the earlier types need to supply **`j - k`**. Here `x = tiles[i - 1]` is the count already in hand.

```cpp
for (int k = 0; k <= 2 && k <= j; k++) {
    if ((i - 1) / 9 == missingSuit && k > 0) continue;
    int need = max(0, 2 * k - x);
    if (need > 4 - x - visibleTiles[i - 1]) continue;
    dp[i][j] = min(dp[i][j], dp[i - 1][j - k] + need);
}
```

**Return value**　The full target is seven pairs. If `dp[TILE_TYPES][7]` is reachable, subtract one draw because the last draw wins. Otherwise preserve `INF` so that 100 stays 100.

**Local check**　I compared the DP with an independent count of the extra tiles needed for the first and second pair of each type. In 5,000 randomized hands with visible tiles, all 4,707 reachable scores agreed and all 293 impossible targets returned `INF`. This check covered seven pairs only.

<a name="cases"></a>

## 3.8　Why does one shanten sometimes come with zero improving draws?

**Open problem · Standard-hand DP**　Run `make run`, enter `1111678w1111678p` and choose `1`. The hand has all four copies of both `1w` and `1p`. Drawing bamboo would force an immediate discard of that same tile, so the check below tries only characters and dots.

| Discard | Current output | Enumerating the next draw and discard |
| --- | --- | --- |
| `1w` | One shanten, 58 improving tiles | 16 draw types can lead to a ready hand |
| `6w` | One shanten, zero improving tiles | None of the 123 legal draw/discard combinations reaches a ready hand |

Discarding `6w` leaves `111178w1111678p`. Draw `6w`, discard `1w`, draw `5w` and discard `1p`. The result is `1115678w111678p`, waiting for `5w` or `8w`. One turn cannot do it and two suffice. The correct score here is **two shanten**.

**Where to resume**　Seven pairs only needs a choice of how many pairs each type contributes. Sequences span three consecutive ranks. If I start `123w` at `1w`, what must the DP remember when it reaches `2w` and `3w` to avoid using a tile twice?

[← Step 2 · Winning draws](02-waits.en.md) · [Learning index](../learning.en.md) · [Project home](../../README.en.md)
