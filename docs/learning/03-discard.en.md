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

[Win check](../../win/main.cpp#L23-L59) · [Shanten search](../../win/main.cpp#L178-L244)

A win check can return as soon as one decomposition works. The shanten search keeps the best score across branches. I once updated that score but forgot to return it to the caller. The compiler caught it with `-Wreturn-type`.

The seven choices are a triplet, a sequence, a pair kept as a partial set, two adjacent tiles, two tiles separated by one rank, the hand's final pair, or an isolated tile. Each branch removes tiles, recurses and restores the counts.

| State | Decision |
| --- | --- |
| `meld + taatsu > 4` or `pair > 1` | Prune this path by returning 100. |
| `meld + taatsu == 4` | Keep going. The remaining tiles might still supply the final pair. |
| No tiles left | Score the decomposition as `8 - 2 * meld - taatsu - pair`. |

Here `taatsu` counts partial sets and `pair` records whether the final pair is reserved. For seven pairs, this project treats four identical tiles as two pairs. It computes `6 - sum(count / 2)` with integer division and takes the lower score across the two hand types. The approximation has [known limitations](#cases).

One missing branch changed the answer for `123456789w1377t`. Three sequences and a pair leave `13t`. Recognizing that gap brings the hand from an incorrect score of 1 to 0. Drawing `2t` wins.

<a name="discard"></a>

## 3.3　Why use 13 tiles for shanten and 14 for availability?

[Discard options](../../win/main.cpp#L96-L117) · [Improving draws](../../win/main.cpp#L246-L256)

```cpp
tiles[i]--;
auto shanten = calculateShanten(tiles);
auto effectiveTiles = getEffectiveTiles(tiles, missingSuit, shanten);
tiles[i]++;
```

Each candidate leaves a different 13-tile hand. I evaluate that hand, then try each possible draw to see whether it lowers the score. Passing the baseline score to `getEffectiveTiles` saves a duplicate DFS.

Restoring the hand too early gave every discard the same score. But I do need the original 14 tiles when estimating availability. If I hold two copies of `2t` and discard one, one remains in my hand and one is on the table. Only `4 - 2 = 2` copies can remain elsewhere. This is why `countRemainingTiles` runs after the restoration.

<a name="sort"></a>

## 3.4　How do I sort and print the options?

[Sorting and formatting](../../win/main.cpp#L119-L146)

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

- **Forward declarations** let the compiler check a call before reaching the function body. [Two declarations](../../win/main.cpp#L20-L21) make the shanten and improving-draw functions visible to the discard generator.
- **Editor settings** are separate from the build. Clang accepted `optional` and `nullopt` while VS Code reported three errors. Matching the local extension's `C_Cpp.default.cppStandard` to the Makefile's C++20 setting cleared them.
- **Warnings** helped catch an unused variable, a missing return and a hard-to-read mix of `&&` and `||`. I use `make -B` for a fresh build with `-Wall -Wextra`.

<a name="cases"></a>

## Two open issues in this step

| Input | Observed behavior | Where to look |
| --- | --- | --- |
| `123456789w22345t 1` | Every bamboo discard shows zero shanten. | The [discard loop](../../win/main.cpp#L104-L117) restricts discards to bamboo, but the shanten search still uses the four bamboo tiles that must go. |
| `11112223w134789t 2` | Discarding `1w` still lists `1w` as an improving draw. | The remaining count for this tile is zero. [Draw enumeration](../../win/main.cpp#L246-L256) should count the discard among the known tiles and exclude exhausted types from the tie-break. |

The earlier steps cover [input validation](01-win.en.md#cases) and [waiting for a fifth copy](02-waits.en.md#cases). Check the input and winning draws before checking the final order.

[← Step 2 · Winning draws](02-waits.en.md) · [Learning index](../learning.en.md) · [Project home](../../README.en.md)
