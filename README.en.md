# Sichuan Mahjong AI · 川麻 AI

[简体中文](README.md) · **English** · [C++ learning notes](docs/learning.en.md) · [Source](win/main.cpp)

**Step 3 of 8 · Discard choice**　The command-line program checks for a win first. Otherwise it tries each legal discard and ranks the results by shanten and improving draws. It can now compare options even when none of them leaves a ready hand.

This project follows my transition from competitive programming to building a C++ application. The next challenge is handling the missing suit and the four-copy limit. Four-player simulation, rule-based players and model training are still ahead.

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

The estimate subtracts only the 14 tiles held before discarding. The program has no information about previous discards or other players' exposed tiles.

## What I learned

- [Representing a hand](docs/learning.en.md#hand) · Using `std::array` and distinguishing indices, counts and references.
- [From win checks to shanten](docs/learning.en.md#search) · Turning a yes-or-no DFS into a minimization problem with backtracking and pruning.
- [Why undo a discard before counting?](docs/learning.en.md#discard) · Using different hand states to evaluate progress and count remaining copies.
- [From structs to a table](docs/learning.en.md#sort) · Comparing multiple fields with `std::sort` and aligning output with `std::format`.

## Eight-step roadmap

| Step | Goal | Status |
| --- | --- | --- |
| 1 · Winning hands | Use depth-first search and backtracking for standard hands. Check seven pairs and the missing-suit rule separately. | Basic checks implemented |
| 2 · Winning draws | Try all 27 tile types, skipping any for which the hand already holds four copies. | Implemented. The example matches the manual calculation. |
| 3 · Discard choice | Take a win when available. Otherwise, compare legal discards. | Shanten and improving draws are integrated. Edge cases remain. |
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
| `123x456w789t12345p` | 2 | Invalid hand format |
| `111112345w23456t` | 2 | Invalid tile count |
| `123456789w22345t` | 5 | Invalid suit number |

## Next steps

The program restricts discards to the missing suit while any remain, but the shanten calculation can still use those tiles. Four copies of the same tile can produce false waits or an improving draw with no copies left. Input validation also accepts some malformed strings. [See the reproducible cases and debugging notes](docs/learning.en.md#cases).
