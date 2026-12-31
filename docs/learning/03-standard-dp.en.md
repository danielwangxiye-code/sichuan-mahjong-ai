# Step 3 continued · Standard-hand DP and lambdas

[← The hand with two groups of four](03-discard.en.md#cases) · [Learning index](../learning.en.md) · [简体中文](03-standard-dp.md) · [Source](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L166-L211)

> The source links and terminal examples on this page use the [Step 3 interactive version](../../README.en.md#cli). [Step 4](04-simulation.en.md) adds four players and a fixed meld count.

**How many copies would a winning hand need?** The old DFS could split four copies of `1w` into a triplet and a single tile, then wait for a fifth copy. This time I build a target hand one tile type at a time. Copies already in hand are free. I count the copies I still need and reject any target that needs more than are available.

<a name="standard-dp"></a>

## 3.9　What does the DP have to remember about unfinished sequences?

Run `make run` and enter these two lines. The program prints `可以胡牌`, meaning the hand wins. Where do the four copies of `5w` go?

```text
33444555566799w
1
```

One solution is `345w + 345w + 456w + 567w + 99w`. Two sequences starting at `3w` each need a `5w` to finish. The sequence starting at `4w` needs one in the middle. The last copy starts `567w`.

**Only the two preceding ranks can have unfinished sequences.** Let `a` and `b` count how many started two ranks back and one rank back. Let `c` count the sequences starting here.

| Tile | Incoming `(a, b)` | New starts `c` | Copies used in sequences | Outgoing `(b, c)` |
| --- | --- | ---: | ---: | --- |
| `3w` | (0, 0) | 2 | 2 | (0, 2) |
| `4w` | (0, 2) | 1 | 3 | (2, 1) |
| `5w` | (2, 1) | 1 | 4 | (1, 1) |
| `6w` | (1, 1) | 0 | 2 | (1, 0) |
| `7w` | (1, 0) | 0 | 1 | (0, 0) |

At `6w` the two `345w` sequences are complete. We need the end of `456w` and the middle of `567w`. That explains the shift from `(a, b)` to `(b, c)`. At `9w` we choose the pair.

The [state table](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L166-L185) `dp[i][meld][pair][a][b]` stores the minimum cost of reaching each state after processing `i` tile types. Cost is the number of missing copies accumulated so far minus one. [Section 3.12](#score) explains the offset.

| Index | Meaning | Range |
| --- | --- | --- |
| `i` | Types processed. The next type has index `i`. | 0 through 27, with 27 marking the end |
| `meld` | Sets chosen so far, counting each sequence when it starts | 0 through 4 |
| `pair` | Whether the pair has been chosen | 0 or 1 |
| `a`, `b` | Sequences started at `i - 2` and `i - 1` respectively | 0 through 4 each, both initially 0 |

The array dimensions are `[28][5][2][5][5]`. Layer 0 covers the empty prefix. Up to four sets means five possible counts, including zero.

<a name="transition"></a>

## 3.10　How many copies do I need, and which choices can I prune?

With `c` fixed, set `t` to 1 to take a triplet here, and `q` to 1 to take the pair. Each sequence that ends, continues or starts here uses one copy.

```cpp
int required = a + b + c + 3 * t + 2 * q;
int need = max(0, required - tiles[i]);
```

`required` counts the copies in the target. `need` counts the extra copies to draw. The row for `5w` needs four copies. With three in hand I need one more. If one is visible, only `4 - 3 - 1 = 0` are available and I reject this choice. Surplus tiles can be discarded, so `need` never drops below zero.

[Pruning and updates](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L184-L203) follow five checks.

1. Skip `current == INF`. No path has reached this state.
2. At ranks 8 and 9 only `c == 0` is legal. They can still complete `789`. Preventing new starts here also keeps sequences inside one suit.
3. Limit `meld + c + t` to four and `pair + q` to one. The earlier starts in `a` and `b` already count toward `meld`.
4. Allow only `required == 0` in the suit to clear. This zero-use choice carries the state to layer `i + 1`. Skipping the whole layer would make every later state unreachable.
5. Require `need <= 4 - tiles[i] - visibleTiles[i]`. This rules out a fifth copy.

The destination is `dp[i + 1][meld + c + t][pair + q][b][c]`. If several choices reach the same cell, keep the smallest `current + need`.

<a name="lambda"></a>

## 3.11　Why use a lambda here? What do `[&]` and `return` do?

There are only three possible choices for `(t, q)`. Use `(0, 0)` for sequences alone, `(0, 1)` to add the pair or `(1, 0)` to add a triplet. The triplet and pair in `(1, 1)` would already take five copies. A local callable named `transfer` lets all three choices share the same checks.

```cpp
auto transfer = [&](int t, int q) { // lambda expression
    if (meld + c + t > 4) return;
    if (pair + q > 1) return;
    int required = a + b + c + 3 * t + 2 * q;
    if (i / 9 == missingSuit && required > 0) return;
    int need = max(0, required - tiles[i]);
    if (need > 4 - tiles[i] - visibleTiles[i]) return;
    // Update the state after the checks above.
    int& next = dp[i + 1][meld + c + t][pair + q][b][c]; // Reference
    next = min(next, current + need);
};
transfer(0, 0);
transfer(0, 1);
transfer(1, 0);
```

- `auto` lets the compiler infer the type of the closure created by the lambda expression. The caller supplies `t` and `q` each time.
- `[&]` captures the local variables used here by reference by default. The lambda reads the current loop variables, including `i` and `c`, and writes to the original `dp`. All calls happen while those variables are still alive.
- `int& next` names the destination cell. With `int next` the assignment would only update a local copy.
- `return;` exits this call to `transfer`. If the hand already has a pair, `transfer(0, 1)` returns early and `transfer(1, 0)` still runs. The surrounding loops use `continue` to advance to the next iteration.

**Try predicting the output.** Empty brackets `[]` capture no local variables. The [sorting lambda](03-discard.en.md#sort) only needs its arguments. Both lambdas below also read `x`.

```cpp
int x = 10;
auto byValue = [=]() { return x; };
auto byRef = [&]() { return x; };
x = 20;
std::cout << byValue() << ' ' << byRef() << '\n';  // 10 20
```

`[=]` copies `x` when the closure is created. `[&]` reads the original `x` when called. A lambda normally cannot modify an `int` it captured by value. Adding `mutable` lets it update its own copy across calls.

```cpp
int n = 10;
auto bump = [=]() mutable { return n += 5; };
std::cout << bump() << ' ' << bump() << ' ' << n << '\n';  // 15 20 10
```

<a name="score"></a>

## 3.12　Why start at −1, and how can shanten tell me when I win?

The last draw wins. Needing one more tile means the hand is ready, so its shanten is 0. Needing none means a win, or −1. That gives **shanten = minimum draws needed − 1**. The offset comes from the definition of shanten and is independent of array indexing.

| Method | Initial state | Final result |
| --- | --- | --- |
| [Seven pairs](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L142-L164) | `dp[0][0] = 0` | Return `draws - 1` if reachable, otherwise `INF`. |
| [Standard hand](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L166-L211) | `dp[0][0][0][0][0] = -1` | Return `dp[27][4][1][0][0]` directly. |

The target has four sets, one pair and no unfinished sequences. Every reachable path starts at −1. Untouched cells stay at `INF`, which saves a check **at the return statement**. The transition loop still uses `if (current == INF) continue;`.

[`calculateShanten`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L125-L128) takes the lower of the two scores. For a validated 14-tile hand, a score of −1 means some legal target needs no extra tiles. [`main` checks that score directly](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L240-L243). With 13 tiles at zero shanten, the [improving draws](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L130-L140) are exactly the winning draws that lower the score to −1. The DFS and wait checks remain as [commented examples](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L253-L402).

**Local checks**　I independently enumerated standard winning hands with four sets and a pair across the two allowed suits and counted missing copies for each target. The DP agreed on 18 selected cases and 5,000 randomized hands with visible tiles. In 810 of the random cases no standard hand was reachable. Win checks also agreed with the original `canWin` on 10,000 hands.

[← Back to 3.8](03-discard.en.md#cases) · [Learning index](../learning.en.md) · [Step 4 · Build the wall and deal →](04-simulation.en.md)
