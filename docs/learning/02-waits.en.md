# Step 2 · Winning draws

[← Winning hands](01-win.en.md) · [Learning index](../learning.en.md) · [简体中文](02-waits.md) · [Discard choice →](03-discard.en.md)

> The source links and terminal examples on this page use the [Step 3 interactive version](../../README.en.md#cli). [Step 4](04-simulation.en.md) adds four players and a fixed meld count.

**Question**　Remove `4w` from the winning hand in Step 1. That leaves `1112399w123789p`, with bamboo still chosen as the suit to clear. Which draws complete this hand?

**Result**　Three tile types win, `1w`, `4w` and `9w`. Together they account for an estimated seven copies.

> This page keeps the original [`getWinningTiles`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L391-L401) exercise. At zero shanten, [`getEffectiveTiles`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L130-L140) now lists the winning draws. The command line requires 14 tiles. To reproduce the result in the terminal, use [the Step 3 input](03-discard.en.md#rank) and read the row for discarding `5w`.

<a name="draw"></a>

## 2.1　How do I try every draw? Why undo a change to a copy?

The `canWin` function from Step 1 already checks a 14-tile hand. Try each of the 27 tile types. The array `visibleTiles` tracks known copies outside the hand. Skip a type once the hand and table account for all four copies.

```cpp
if (tiles[i] + visibleTiles[i] < 4) {
    tiles[i]++;
    if (canWin(tiles, missingSuit)) result.push_back(i);
    tiles[i]--;
}
```

`getWinningTiles` takes `TileCount tiles` by value for trial draws and reads exposed tiles through `const TileCount& visibleTiles`. The copy is made once when the function starts. Each iteration uses that same copy. Without the last line, testing `1w` would give a 14-tile hand and the next iteration would test `2w` with 15 tiles.

The number of winning draws varies, so I return a `vector<int>`. Each `push_back(i)` stores a tile index. The example returns `{0, 3, 8}`, which [`tileToString`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L76-L78) converts into tile names.

<a name="count"></a>

## 2.2　How do three winning draws give seven remaining copies?

Keep the two dot sequences `123p + 789p` fixed and look at the characters. Every row starts with the same 13 tiles.

| Draw | Grouping the characters | Already held | Estimated copies left |
| --- | --- | ---: | ---: |
| `1w` | `111w + 123w + 99w` | 3 | 1 |
| `4w` | `111w + 234w + 99w` | 0 | 4 |
| `9w` | `123w + 999w + 11w` | 2 | 2 |

`winningTiles.size()` counts three distinct types. [`countRemainingTiles`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L40-L46) adds their estimated remaining copies to get `1 + 4 + 2 = 7`. The table assumes no earlier exposed tiles. In a direct function test, setting `visibleTiles[3]` to 1 accounts for one previously discarded `4w`, bringing the total to six. With all four exposed, only `1w` and `9w` remain, for a total of three copies.

The meaning of a range-based loop depends on its container. Each element of `TileCount` is a count. Each element of `winningTiles` is an index, so it makes sense to use it to look up a count.

```cpp
int sum = 0;
for (int index : winningTiles) {
    sum += 4 - tiles[index] - visibleTiles[index];
}
```

<a name="limit"></a>

## 2.3　Can a hand look ready yet have no legal winning draw?

I checked the enumeration on two hands that differ only in their bamboo tiles. Both have cleared dots.

| 13 tiles | Partial set | Winning draws |
| --- | --- | --- |
| `123456789w1377t` | `13t` | Only `2t` |
| `123456789w3477t` | `34t` | `2t` and `5t` |

Both hands have at least one legal draw that completes the last set. A different hand can look one tile short even when the missing tile is already exhausted.

<a name="cases"></a>

### Fixed · Waiting for a fifth copy of 1w

Enter `1111w123456789t9p` and choose `2`. Discarding the only `9p` leaves `1111w123456789t`.

The original DFS grouped three copies of `1w` into a triplet and left a single `1w` waiting for its pair. All four copies were already in hand. The old version checked for a live wait by trying every draw. The [standard-hand DP](03-standard-dp.en.md#transition) now rejects the triplet and pair as soon as their combined demand exceeds four. Discarding `9p` leaves **one shanten**. Drawing `5w` and discarding `1w` next leaves a real wait for `5w`.

<a name="tenpai"></a>

## 2.4　With 14 tiles, can I reach a ready hand in one discard?

Take `11119w123456789t` with dots as the missing suit. Discarding `9w` leaves the exhausted wait above. Discarding `1w` leaves a live wait for `9w`. One legal discard with at least one available winning draw is enough.

In the original version I extracted this loop into [`canDiscardToTenpai`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L253-L268). After filtering discards by the missing-suit rule, it runs the following steps.

```cpp
tiles[i]--;
visibleTiles[i]++;
bool ready = !getWinningTiles(tiles, missingSuit, visibleTiles).empty();
tiles[i]++;
visibleTiles[i]--;
if (ready) return true;
```

Passing both arrays by value protects the caller. Restoring them protects the next iteration. The inner function `getWinningTiles` only reads the exposed tiles, so it can take the updated copy by const reference.

Today [`getDiscardOptions`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L48-L63) calculates shanten for each legal discard. Any zero score means that discard leaves a ready hand. The old `canDiscardToTenpai` remains in a comment.

Try `calculateShanten` with `1119w123456789t` and clear dots. With two visible copies of `9w` the last copy wins, so shanten is 0. With three visible copies all four are accounted for and shanten rises to 1.

**Next**　Return to `1112399w123789p` and draw `5w`. Discarding it leaves three winning draws. How does that compare to the alternatives?

[← Step 1 · Winning hands](01-win.en.md) · [Learning index](../learning.en.md) · [Step 3 · Discard choice →](03-discard.en.md)
