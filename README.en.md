# Sichuan Mahjong AI · 川麻 AI

[简体中文](README.md) · **English** · [C++ learning notes](docs/learning.en.md) · [Source](win/main.cpp)

**Step 3 of 8 · Discard choice**　Given 14 tiles and the suit to clear, the program checks for a win. If the hand has yet to win, it ranks each legal discard by shanten and improving draws.

This project follows my transition from competitive programming to building a C++ application. The analyzer now uses [dynamic programming (DP) for seven pairs](docs/learning/03-discard.en.md#seven-pairs) and checks that a ready hand has a winning draw left. It still estimates standard hands with depth-first search (DFS). Next I’ll explore [how to represent sequences in a DP](docs/learning/03-discard.en.md#cases).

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

**Shanten** measures the distance to a ready hand. Zero means ready. One means a single improving draw and discard can get you there. **Ukeire** counts the available tiles that reduce shanten.

After discarding `5w`, any of three draws wins immediately, with an estimated `1 + 4 + 2 = 7` copies left. Discarding `9w` offers 28 improving tiles, but the hand is still one step from ready. The program favors lower shanten first. It breaks ties by more remaining copies, then more distinct improving draws, then lower discard index.

For each tile type, the estimate is `4 - copies in hand - visible copies`. A simulated discard moves one copy from the hand to `visibleTiles`. The command line starts with no exposed tiles and accepts only the hand and suit number. It does not read prior discards or other players’ exposed sets.

## [Learning notes by step](docs/learning.en.md)

| Step | Question | Topics |
| --- | --- | --- |
| [1 · Winning hands](docs/learning/01-win.en.md) | Can I win if I draw `4w`? | Tile counts, references, parsing, DFS and backtracking |
| [2 · Winning draws](docs/learning/02-waits.en.md) | Take out `4w`. How do three winning draws give seven copies? | Draw enumeration, visible tiles and live waits |
| [3 · Discard choice](docs/learning/03-discard.en.md) | What should I discard if I draw `5w` instead? | Missing suit, seven-pairs DP, standard-hand DFS and sorting |

## Eight-step roadmap

| Step | Goal | Status |
| --- | --- | --- |
| 1 · Winning hands | Use depth-first search and backtracking for standard hands. Check seven pairs and the missing-suit rule separately. | Basic checks implemented |
| 2 · Winning draws | Try all 27 tile types and skip those with four known copies. | Checks waits with 13 tiles and legal discards with 14. |
| 3 · Discard choice | Take a win when available. Otherwise, compare legal discards. | Seven-pairs DP is in use. Standard-hand DFS can still underestimate shanten. |
| 4 · Local simulation | Run a complete game with four random players and reproduce it using a fixed seed. | Planned |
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
| `123x456w789t12345p` | 2 | Invalid hand format |
| `111112345w23456t` | 2 | Invalid tile count |
| `123456789w22345t` | 5 | Invalid suit number |

## Next steps

**A starting point for standard-hand DP.** Enter `1111678w1111678p` and clear bamboo. After discarding `6w`, the program reports one shanten with zero improving tiles. Enumerating the possible moves shows that reaching a ready hand takes at least two draws and discards. [See the counterexample and the next question](docs/learning/03-discard.en.md#cases). Two [input validation cases](docs/learning/01-win.en.md#cases) also remain open.
