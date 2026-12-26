# Sichuan Mahjong AI · 川麻 AI

[简体中文](README.md) · **English**

This is a personal learning project that starts with a C++ function for checking winning hands. My goal is to build a reproducible four-player Sichuan Mahjong simulator, train a model to imitate a rule-based player, and then let it learn through self-play. I'll use games the model has never seen to measure whether it actually plays better.

**Current progress · Step 3 of 8, comparing discards.** The [C++ code](win/main.cpp) recognizes standard winning hands and seven pairs, checks the missing-suit rule, lists winning draws, and ranks discards. Model training hasn't started yet.

## What difference does one discard make?

In the examples below, `m` stands for characters (万), `s` for bamboo (条), and `p` for dots (筒). Each digit represents one tile. In Sichuan Mahjong, you choose a suit to clear from your hand before you can win. Here, that suit is bamboo.

Suppose you hold `1112399m + 123789p`. Drawing `4m` gives you four sets and a pair, so you can win with `111m + 234m + 99m + 123p + 789p`. If you draw `5m` instead, which tile should you discard?

| Discard | Winning draws | Estimated copies left |
| --- | --- | ---: |
| `5m` | `1m`, `4m`, `9m` | 7 |
| `2m` | `4m` | 4 |

The algorithm ranks discarding `5m` first. It compares the estimated number of winning tiles left, using the number of distinct winning draws to break ties. The seven copies in the first row consist of one `1m`, four `4m` tiles, and two `9m` tiles. The estimate subtracts only the tiles in your hand before the discard. It doesn't yet account for previous discards or other players' exposed sets.

## Eight-step roadmap

| Step | Goal | Status |
| --- | --- | --- |
| 1 · Winning hands | Try each possible pair, then use depth-first search and backtracking to group the remaining tiles into triplets and sequences. | Both basic cases passed |
| 2 · Winning draws | Try all 27 tile types, skipping any for which the hand already holds four copies. | Implemented. The example matches the manual calculation. |
| 3 · Discard choice | Take a win when available. Otherwise, list the winning draws for each discard and explain the ranking. | Ranking works. Action selection and output are pending. |
| 4 · Local simulation | Run a complete game with four random players and reproduce it using a fixed seed. | Planned |
| 5 · Rule-based player | Record only what the player can see and the discard it chooses. Split training and test data by whole games. | Planned |
| 6 · Imitation learning | Train a small classifier in Python and restrict its choices to tiles in hand. | Planned |
| 7 · Head-to-head evaluation | Rotate seats across the same starting deals and compare average scores or win rates. | Planned |
| 8 · Self-play | Learn from game outcomes and compare against the baseline on held-out games. | Planned |

## Build and run

From the project root, use a compiler that supports C++17.

```sh
c++ -std=c++17 win/main.cpp -o mahjong
./mahjong
```

The current `main()` initializes an empty hand and exits without printing anything. The example above was verified by calling the functions directly. Tile indices run from 0–8 for characters, 9–17 for bamboo, and 18–26 for dots. Pass `1` for the missing suit in this example.

The next step is to check that the hand contains exactly 14 tiles. The current standard-hand check can accept a lone pair as a win. After that, I'll connect the win check and discard selection to the main program.
