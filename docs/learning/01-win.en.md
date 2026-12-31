# Step 1 · Winning hands

[Learning index](../learning.en.md) · [简体中文](01-win.md) · [Next · Winning draws →](02-waits.en.md)

> The source links and terminal examples on this page use the [Step 3 interactive version](../../README.en.md#cli). [Step 4](04-simulation.en.md) adds four players and a fixed meld count.

**Question**　I hold `1112399w123789p` and have chosen to clear bamboo. Can I win by drawing `4w`?

**Result**　Yes. Keep `99w` as the pair. The remaining tiles form `111w + 234w + 123p + 789p`, and there is no bamboo left.

> This page keeps the original DFS and backtracking exercises. Those functions are now commented out. [`main`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L240-L243) checks `calculateShanten(...) == -1` for a win. [Why does this work?](03-standard-dp.en.md#score)

Run `make run` from the repository root. Enter the hand and then the suit to clear. Characters, bamboo and dots use `w / t / p` and suit numbers `0 / 1 / 2`.

```text
11123499w123789p
1
```

The program prints `可以胡牌` (winning hand) and exits. Here is how it gets there.

<a name="hand"></a>

## 1.1　Why store a hand as 27 counts?

[Types](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L9-L24) · [Parser](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L94-L113)

Moving from contest code to Clang on a Mac gave me a reason to learn which headers provide the library features I use. The project includes `<array>`, `<vector>`, `<optional>` and `<format>` directly. The snippets follow the source file's `using namespace std;`.

```cpp
constexpr int TILE_TYPES = 27;
using TileCount = array<int, TILE_TYPES>;
TileCount hand{};
```

`constexpr` supplies the array size at compile time. `using` names the type. Only the third line creates a hand and zero-initializes its counts. The number of tile types is fixed, while the number of legal discards varies. That distinction led me to `std::array` for a hand and `std::vector` for the options.

I first stored a list of individual tile IDs. The win check needs a frequency table. In `1123w` the first three slots hold `2, 1, 1`. The second copy of `1w` increments the first slot again.

The index is `suit * 9 + rank - 1`. For example, `5t` goes into slot 13. In `for (int i : hand)`, each `i` is a count between 0 and 4. Using it as an index would never reach slot 13. A range-based loop works nicely when I only need the counts, as in `pairs += count / 2`.

<a name="parse"></a>

## 1.2　Why parse backwards, and how do I signal a failed parse?

[parseHand](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L94-L113) · [Input checks](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L213-L243)

Reading `123w456t` backwards tells me the suit before I reach its digits. A starting suit of `-1` catches a missing final suit marker in `123w456`.

I tried `auto i = input.size() - 1` with the loop condition `i >= 0`. The inferred type was unsigned, so decrementing zero wrapped around. The current loop uses `int`. A safer C++20 alternative is to include `<iterator>` and use a signed size **before** subtraction.

```cpp
for (auto i = std::ssize(input) - 1; i >= 0; --i) {
    // Read input[i].
}
```

C++17's `std::optional<TileCount>` reminds me of Haskell's `Maybe`. Parsing returns a hand on success or `std::nullopt` on failure. After `if (!result)` handles the empty case, `*result` accesses the stored value through an overloaded dereference operator. `TileCount tiles = *result;` copies the hand.

The program then checks for exactly 14 tiles and at most four of each type. A successful process exits with status 0. The project uses status 2 for a malformed hand. In the first version, the Boolean returned by `canWin` answered a separate question about the hand itself.

<a name="reference"></a>

## 1.3　When should a recursive function use a copy or a reference?

[Pair selection](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L363-L373) · [Recursive search](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L337-L361) · [Seven pairs](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L375-L383)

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

<a name="win"></a>

## 1.4　In what order do I check the missing suit, seven pairs and a standard win?

The [original win check](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L387-L389) starts with the missing suit. If any of its tiles remain, `&&` short-circuits. Otherwise, seven pairs or a standard winning hand is enough.

**Seven pairs** requires 14 tiles with all counts even. This project counts four identical tiles as two pairs. For example, `11224455w778899t` wins with dots as the missing suit.

**A standard win** requires a pair and four sets. Try each possible pair and use depth-first search (DFS) to group the remaining tiles. Here is what happens with the opening hand.

| Pair tried | Remaining characters | Result |
| --- | --- | --- |
| `11w` | `123499w` | Removing `123w` leaves `499w`, which cannot form a set. |
| `99w` | `111234w` | The hand splits into `111w + 234w` and the two sequences in dots. |

I first put the search branches inside the loop that skips empty slots. When the first slot held a tile, the loop never ran. Now the loop only locates the first remaining tile. The search begins after it.

```cpp
while (index < TILE_TYPES && tiles[index] == 0) {
    ++index;
}
```

Checking the bound first prevents a read of `tiles[27]`. If the first tile is `5w`, all smaller character tiles are gone. Only `567w` can form a sequence with it.

**Restore the hand before returning from a branch.** I once subtracted three tiles twice, taking a count of 3 down to −3. Saving the recursive result lets me restore the counts even on success.

```cpp
tiles[index] -= 3;
const bool result = dfs(tiles);
tiles[index] += 3;
if (result) return true;
```

<a name="cases"></a>

## Input cases still open

| Input | Observed behavior | What to check next |
| --- | --- | --- |
| `11123499ww123789p 1` | Two consecutive suit markers pass validation. | Require digits before each suit marker. |
| `11123499w123789p 1abc` | Integer extraction accepts the leading 1. | Check the entire token and handle failed reads. |

**Next**　Remove the `4w` and check which of the 27 tile types would complete the hand.

[Learning index](../learning.en.md) · [Step 2 · Winning draws →](02-waits.en.md)
