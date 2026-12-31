# Sichuan Mahjong AI · 川麻 AI

[简体中文](README.md) · **English** · [C++ learning notes](docs/learning.en.md) · [Source](win/main.cpp)

**Step 3 of 8 · Discard choice complete for hands with no declared sets**　Given 14 tiles and the suit to clear, the program checks for a win. If the hand has yet to win, it ranks each legal discard by shanten and improving draws.

This project follows my transition from competitive programming to building a C++ application. Both [standard hands](docs/learning/03-standard-dp.en.md#standard-dp) and [seven pairs](docs/learning/03-discard.en.md#seven-pairs) now use dynamic programming (DP). Both calculations exclude the missing suit and check how many copies are available. This resolves [the hand that showed one shanten with no improving draws](docs/learning/03-discard.en.md#cases).

## Quick start

From the repository root, run the following command with Make, `clang++` and a standard library that supports C++20 `<format>`.

```sh
make run
```

The prompts are in Chinese. Enter 14 tiles with no declared sets, then the suit to clear on the next line. Each group of digits ends with a suit letter. Characters (万), bamboo (条) and dots (筒) use `w`, `t` and `p` respectively. Their suit numbers are `0`, `1` and `2`.

```text
11123599w123789p
1
```

## Why does discarding 5w beat discarding 9w?

The example clears bamboo. Here are the first three rows translated from the program's output.

| Discard | Shanten | Estimated copies left | Improving draws |
| --- | ---: | ---: | --- |
| `5w` | 0 | 7 | `1w`, `4w`, `9w` |
| `2w` | 0 | 4 | `4w` |
| `9w` | 1 | 28 | `1w` through `9w` |

**Shanten** measures the distance to a ready hand. A score of −1 means a win. Zero means ready. One means a single improving draw and discard can get you there. **Ukeire** counts the available tiles that reduce shanten.

After discarding `5w`, any of three draws wins immediately, with an estimated `1 + 4 + 2 = 7` copies left. Discarding `9w` offers 28 improving tiles, but the hand is still one step from ready. The program favors lower shanten first. It breaks ties by more remaining copies, then more distinct improving draws, then lower discard index.

For each tile type, the estimate is `4 - copies in hand - visible copies`. A simulated discard moves one copy from the hand to `visibleTiles`. The command line starts with no exposed tiles and accepts only the hand and suit number. It does not read prior discards or other players’ exposed sets.

## [Learning notes by step](docs/learning.en.md)

| Step | Question | Topics |
| --- | --- | --- |
| [1 · Winning hands](docs/learning/01-win.en.md) | Can I win if I draw `4w`? | Tile counts, references, parsing, DFS and backtracking |
| [2 · Winning draws](docs/learning/02-waits.en.md) | Take out `4w`. How do three winning draws give seven copies? | Draw enumeration, visible tiles and available copies |
| [3 · Discard choice](docs/learning/03-discard.en.md) | What should I discard if I draw `5w` instead? | Missing suit, seven-pairs DP, improving draws and sorting |
| [3 continued · Standard-hand DP](docs/learning/03-standard-dp.en.md) | How do I count copies of `5w` shared across overlapping sequences? | Five state variables, pruning and [lambda captures](docs/learning/03-standard-dp.en.md#lambda) |

## Eight-step roadmap

| Step | Goal | Status |
| --- | --- | --- |
| 1 · Winning hands | Check standard hands, seven pairs and the missing suit. | A shanten of −1 identifies a win. |
| 2 · Winning draws | Try all 27 tile types and skip those with four known copies. | Lists winning draws and estimated copies left. |
| 3 · Discard choice | Take a win when available. Otherwise, compare legal discards. | Both hand types use DP. The case with two groups of four matching tiles is fixed. |
| 4 · Local simulation | Run a complete game with four random players and reproduce it using a fixed seed. | Next up are the wall, shuffle and deal. |
| 5 · Rule-based player | Record only what the player can see and the discard it chooses. Split training and test data by whole games. | Planned |
| 6 · Imitation learning | Train a small classifier in Python and restrict its choices to tiles in hand. | Planned |
| 7 · Head-to-head evaluation | Rotate seats across the same starting deals and compare average scores or win rates. | Planned |
| 8 · Self-play | Learn from game outcomes and compare against the baseline on held-out games. | Planned |

## Examples to try

Enter the hand and suit number on separate lines for each run.

| Hand | Suit to clear | Observed result |
| --- | ---: | --- |
| `11123499w123789p` | 1 | Standard win. Prints `可以胡牌` and exits. |
| `11224455w778899t` | 2 | Seven pairs. Prints `可以胡牌` and exits. |
| `12345689w134779t` | 2 | Discarding either `1t` or `9t` leaves one shanten. The 12 improving tiles are copies of `7w`, `2t` and `5t`. |
| `123456789w22345t` | 1 | Only bamboo discards are legal. Each leaves four bamboo tiles and a shanten of 4. |
| `1111w123456789t9p` | 2 | Discarding `9p` leaves one shanten. A fifth `1w` is no longer counted as a wait. |
| `11112223w134789t` | 2 | Discarding `1w` leaves 22 improving tiles across seven types. The list excludes `1w`. |
| `33444555566799w` | 1 | Four overlapping sequences and a pair of `9w` form a win. |
| `1111678w1111678p` | 1 | Discarding `1w` leaves one shanten. Discarding `6w` leaves two. Both have 58 improving tiles. |
| `123x456w789t12345p` | 2 | Invalid hand format |
| `111112345w23456t` | 2 | Invalid tile count |
| `123456789w22345t` | 5 | Invalid suit number |

<a name="next"></a>

## Next up · Step 4 begins with the deal

1. Write `vector<int> buildWall()` to put four copies of each index from 0 through 26 into an ordered wall of 108 tiles.
2. Seed `std::mt19937` with a fixed value and shuffle with `std::shuffle`. Repeating the run with the same build and seed should reproduce the deal.
3. Deal 13 tiles to each of four players. Before the dealer's first draw, the wall should hold `108 - 4 × 13 = 56` tiles. Count the hands and wall together and check that each type still occurs exactly four times.

Two [input validation cases](docs/learning/01-win.en.md#cases) also remain open.
