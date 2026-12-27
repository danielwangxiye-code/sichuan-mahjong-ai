# Sichuan Mahjong AI · 川麻 AI

[简体中文](README.md) · **English**

This is a personal learning project that starts with a C++ function for checking winning hands. My goal is to build a reproducible four-player Sichuan Mahjong simulator, train a model to imitate a rule-based player, and then let it learn through self-play. I'll use games the model has never seen to measure whether it actually plays better.

**Current progress · Step 3 of 8, comparing discards.** The local command-line version takes a 14-tile hand and the suit to clear. It ranks legal discards, lists the winning draws for each one, and estimates how many copies remain. If you still hold tiles of the chosen suit, it lists only discards from that suit.

> **Version note**　The [source in this repository](win/main.cpp) includes the functions for checking wins, finding winning draws, and ranking discards. Interactive input and printed results are currently available only in the local development version.

**Next up** is checking whether the hand already wins before suggesting a discard. After that, I plan to compare hands that are still short of ready by counting how many steps remain (shanten) and which draws bring them closer. Four-player simulation and model training have yet to start.

## What difference does one discard make?

Each digit represents one tile. The program uses `w` for characters (万), `t` for bamboo (条), and `p` for dots (筒). In this example, you must clear bamboo before you can win.

Suppose you hold `1112399w + 123789p`. Drawing `4w` completes the hand with `111w + 234w + 99w + 123p + 789p`. If you draw `5w` instead, enter `11123599w123789p` and choose `1` for bamboo. These are the two highest-ranked discards.

| Discard | Winning draws | Estimated copies left |
| --- | --- | ---: |
| `5w` | `1w`, `4w`, `9w` | 7 |
| `2w` | `4w` | 4 |

Discarding `5w` leaves seven potential winning tiles — one `1w`, four `4w` tiles, and two `9w` tiles. The estimate subtracts only the tiles in your hand before the discard. It doesn't yet account for previous discards or other players' exposed sets.

The program ranks discards by estimated copies left, then by the number of distinct winning draws, then by ascending tile index. If every option shows `未听牌` (not ready), the order can't yet tell you which discard brings you closer to a ready hand.

## Eight-step roadmap

| Step | Goal | Status |
| --- | --- | --- |
| 1 · Winning hands | Use depth-first search and backtracking for standard hands. Check seven pairs and the missing-suit rule separately. | Basic checks implemented |
| 2 · Winning draws | Try all 27 tile types, skipping any for which the hand already holds four copies. | Implemented. The example matches the manual calculation. |
| 3 · Discard choice | Take a win when available. Otherwise, compare legal discards. | In progress. Input checks, ranking, and output work. The program still suggests discards for a winning hand. |
| 4 · Local simulation | Run a complete game with four random players and reproduce it using a fixed seed. | Planned |
| 5 · Rule-based player | Record only what the player can see and the discard it chooses. Split training and test data by whole games. | Planned |
| 6 · Imitation learning | Train a small classifier in Python and restrict its choices to tiles in hand. | Planned |
| 7 · Head-to-head evaluation | Rotate seats across the same starting deals and compare average scores or win rates. | Planned |
| 8 · Self-play | Learn from game outcomes and compare against the baseline on held-out games. | Planned |

## Input and checks in the local development version

Enter a 14-tile hand with no exposed sets. Put the suit letter after each group of digits, with no spaces between groups. Choose `0` for characters, `1` for bamboo, or `2` for dots as the suit to clear.

| Test | Hand | Suit to clear | Observed result |
| --- | --- | ---: | --- |
| Multiple discard choices | `123456789w22345t` | 2 | Discarding either `1w` or `9w` leaves 9 winning tiles. Discarding `2t` leaves 5. |
| Same hand, clear bamboo | `123456789w22345t` | 1 | Only `2t`, `3t`, `4t`, and `5t` are legal discards. |
| Invalid character | `123x456w789t12345p` | 2 | Invalid hand format |
| Five copies of one tile | `111112345w23456t` | 2 | Invalid tile count |
| Suit index out of range | `123456789w22345t` | 5 | Invalid suit |

## Build the repository version

Run these commands from the project root. The current `main()` in this repository initializes an empty hand and exits without prompting for input.

```sh
c++ -std=c++17 win/main.cpp -o mahjong
./mahjong
```
