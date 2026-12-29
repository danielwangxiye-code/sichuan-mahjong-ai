# Step 2 · Winning draws

[← Winning hands](01-win.en.md) · [Learning index](../learning.en.md) · [简体中文](02-waits.md) · [Discard choice →](03-discard.en.md)

**Question**　Remove `4w` from the winning hand in Step 1. That leaves `1112399w123789p`, with bamboo still chosen as the suit to clear. Which draws complete this hand?

**Result**　Three tile types win, `1w`, `4w` and `9w`. Together they account for an estimated seven copies.

> This step tests [`getWinningTiles`](../../win/main.cpp#L84-L94) directly with 13 tiles. The command line requires 14. To reproduce the result in the terminal, use [the Step 3 input](03-discard.en.md#rank) and read the row for discarding `5w`.

<a name="draw"></a>

## 2.1　How do I try every draw? Why undo a change to a copy?

The `canWin` function from Step 1 already checks a 14-tile hand. Try each of the 27 tile types, skipping any for which the hand holds all four copies. For every other tile the loop does three things.

```cpp
tiles[i]++;
if (canWin(tiles, missingSuit)) result.push_back(i);
tiles[i]--;
```

`getWinningTiles(TileCount tiles, int missingSuit)` takes the hand by value. The copy is made once when the function starts. Each iteration uses that same copy. Without the last line, testing `1w` would give a 14-tile hand and the next iteration would test `2w` with 15 tiles.

The number of winning draws varies, so I return a `vector<int>`. Each `push_back(i)` stores a tile index. The example returns `{0, 3, 8}`, which [`tileToString`](../../win/main.cpp#L130-L132) converts into tile names.

<a name="count"></a>

## 2.2　How do three winning draws give seven remaining copies?

Keep the two dot sequences `123p + 789p` fixed and look at the characters. Every row starts with the same 13 tiles.

| Draw | Grouping the characters | Already held | Estimated copies left |
| --- | --- | ---: | ---: |
| `1w` | `111w + 123w + 99w` | 3 | 1 |
| `4w` | `111w + 234w + 99w` | 0 | 4 |
| `9w` | `123w + 999w + 11w` | 2 | 2 |

`winningTiles.size()` counts three distinct types. [`countRemainingTiles`](../../win/main.cpp#L96-L102) adds their estimated remaining copies to get `1 + 4 + 2 = 7`. This estimate has no information about earlier discards or other players' exposed tiles.

The meaning of a range-based loop depends on its container. Each element of `TileCount` is a count. Each element of `winningTiles` is an index, so it makes sense to use it to look up a count.

```cpp
int sum = 0;
for (int index : winningTiles) {
    sum += 4 - tiles[index];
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

### Open case · A fifth copy of 1w

Enter `1111w123456789t9p` and choose `2`. Discarding the only `9p` leaves `1111w123456789t`.

- **Enumeration** skips `1w` because the hand already holds four copies. No other draw wins. `getWinningTiles` returns an empty vector.
- **Shanten search** in [Step 3](03-discard.en.md#search) finds four sets and an isolated `1w`. It returns zero, overlooking that the final pair would require a fifth copy.

This gives me a cross-check. If the hand has cleared its missing suit and a 13-tile hand scores zero, try every legal draw to see whether any makes `canWin` true.

**Next**　Return to `1112399w123789p` and draw `5w`. Discarding it leaves three winning draws. How does that compare to the alternatives?

[← Step 1 · Winning hands](01-win.en.md) · [Learning index](../learning.en.md) · [Step 3 · Discard choice →](03-discard.en.md)
