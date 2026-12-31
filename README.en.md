# Sichuan Mahjong AI · 川麻 AI

[简体中文](README.md) · **English** · [C++ learning notes](docs/learning.en.md) · [Source](win/main.cpp)

**Step 4 of 8 · Four-player simulation**　[Sections 4.1–4.7 are complete](docs/learning/04-simulation.en.md). The code can build and shuffle the wall, deal four hands, choose a suit to clear and evaluate a hand with declared sets. [Resume at 4.8.1, drawing a tile](#next).

| What works | Local check |
| --- | --- |
| [Build, shuffle and deal](docs/learning/04-simulation.en.md#wall) | Four players receive 13 tiles each. The wall holds 56, with exactly four of each type across all hands and the wall. |
| [Choose the missing suit](docs/learning/04-simulation.en.md#choice) | For `68w22345688t159p`, clearing dots gives 3 shanten. Clearing the shorter suit, characters, gives 4. |
| [Account for declared sets](docs/learning/04-simulation.en.md#melds) | With bamboo cleared and a pung or kong of `9w` already declared, `123456w55789p` scores −1, a win. |

## Build status

Run `make` in the repository root with Make, `clang++` and a C++20 standard library supporting `<format>`. [The current `main`](win/main.cpp#L292-L341) exits silently. I tested the functions separately. Playing a full round and declaring sets during play are still ahead. The [Step 3 command-line analyzer](#cli) remains available for interactive examples.

<a name="next"></a>

## Next up · 4.8.1 Drawing a tile

The next exercise is [`optional<int> drawTile(vector<int>& wall, Player& player)`](docs/learning/04-simulation.en.md#draw). The dealer's first draw should leave 55 tiles in the wall and 14 in hand. An empty wall should leave the hand unchanged.

## [Learning notes by step](docs/learning.en.md)

| Step | Question | Topics |
| --- | --- | --- |
| [1 · Winning hands](docs/learning/01-win.en.md) | Can I win if I draw `4w`? | Tile counts, references, parsing, DFS and backtracking |
| [2 · Winning draws](docs/learning/02-waits.en.md) | Take out `4w`. How do three winning draws give seven copies? | Draw enumeration, visible tiles and available copies |
| [3 · Discard choice](docs/learning/03-discard.en.md) | What should I discard if I draw `5w` instead? | Missing suit, seven-pairs DP, improving draws and sorting |
| [3 continued · Standard-hand DP](docs/learning/03-standard-dp.en.md) | How do I count copies of `5w` shared across overlapping sequences? | Five state variables, pruning and [lambda captures](docs/learning/03-standard-dp.en.md#lambda) |
| [4 · Four-player simulation](docs/learning/04-simulation.en.md) | How can I reproduce a deal and account for a pung or a kong? | Random engines, references, `enum class`, DP initialization and linking |

## Eight-step roadmap

| Step | Goal | Status |
| --- | --- | --- |
| 1 · Winning hands | Check standard hands, seven pairs and the missing suit. | A shanten of −1 identifies a win. |
| 2 · Winning draws | Try all 27 tile types and skip those with four known copies. | Lists winning draws and estimated copies left. |
| 3 · Discard choice | Take a win when available. Otherwise, compare legal discards. | Both hand types use DP. The case with two groups of four matching tiles is fixed. |
| 4 · Local simulation | Run a complete game with four random players and reproduce it using a fixed seed. | 4.1–4.7 complete. Next up is the first draw. |
| 5 · Rule-based player | Record only what the player can see and the discard it chooses. Split training and test data by whole games. | Planned |
| 6 · Imitation learning | Train a small classifier in Python and restrict its choices to tiles in hand. | Planned |
| 7 · Head-to-head evaluation | Rotate seats across the same starting deals and compare average scores or win rates. | Planned |
| 8 · Self-play | Learn from game outcomes and compare against the baseline on held-out games. | Planned |

<a name="cli"></a>

## Run the interactive Step 3 analyzer

[Download the Step 3 source ZIP](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/archive/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306.zip) and unzip it. From the extracted directory containing the root [Makefile](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/Makefile), run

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

<details>
<summary>More Step 3 examples and expected output</summary>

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

Two [input validation cases](docs/learning/01-win.en.md#cases) remain open.

</details>
