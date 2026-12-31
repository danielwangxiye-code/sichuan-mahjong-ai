# Step 4 · Four-player simulation

[← Standard-hand DP](03-standard-dp.en.md) · [Learning index](../learning.en.md) · [简体中文](04-simulation.md) · [Source](../../win/main.cpp)

**Sections 4.1–4.7 are complete.** All four players can receive a hand and choose a suit to clear. Given a fixed meld count, the analyzer can evaluate the remaining tiles. [Resume at 4.8.1, drawing a tile](#draw), to start connecting the functions into a game.

<a name="wall"></a>

## 4.1　Why use a vector for the wall and an array for the hand?

Both `{0, 1, 0}` and `{0, 0, 1}` contain two copies of `1w` and one of `2w`. We draw from the back, so the first wall yields `1w` and the second yields `2w`. Their count arrays both begin with `{2, 1}`, which loses that order.

In [`buildWall`](../../win/main.cpp#L236-L247), the outer loop visits tile indices 0 through 26. The inner loop calls `wall.push_back(i)` four times for each index, giving 108 physical tiles. A fixed array can also be shuffled. I chose `vector<int>` for the wall because `pop_back()` reduces its size by one on each draw. `TileCount` keeps 27 counters for direct lookup by tile type.

<a name="shuffle"></a>

## 4.2　How can a fixed seed still produce different deals?

[`shuffleWall`](../../win/main.cpp#L249-L251) takes two non-const references. `std::shuffle` rearranges the wall and calls `rng()`, advancing the random engine’s internal state. That explains why `const mt19937&` would fail here.

```cpp
mt19937 rng(42);
for (int round = 0; round < 1000; ++round) {
    auto wall = buildWall();
    shuffleWall(wall, rng);
}
```

I create the engine outside the loop and rebuild the wall on each iteration. The next game continues the random sequence. With the same build, seed and call order, the entire batch of deals is reproducible.

Creating `mt19937 rng(42)` inside the loop would reset the engine on every iteration. Passing the engine by value has a similar pitfall. Shuffling advances the copy, leaving the caller’s engine at its previous state.

<a name="deal"></a>

## 4.3　How does one tile move from the wall into a player’s hand?

[`dealHands`](../../win/main.cpp#L253-L262) makes 13 passes, giving each player one tile per pass in seat order.

```cpp
int tile = wall.back();
wall.pop_back();
players[j].hand[tile]++;
```

Copy the tile index before removing the last element. `players[j]` selects a player and `hand[tile]` counts that player’s copies of the tile. Both arguments are references because the caller needs the smaller wall and the updated hands. Start each game with `Players players{};` and a full wall.

<a name="counts"></a>

## 4.4　Why does size() still return 27 after dealing?

| What to check | Expression | After dealing |
| --- | --- | ---: |
| Tiles left in the wall | `wall.size()` | 56 |
| Number of counters in a hand | `player.hand.size()` | 27 |
| Tiles a player holds | `accumulate(player.hand.begin(), player.hand.end(), 0)` | 13 |

`std::accumulate` from `<numeric>` starts at the value given by its third argument. Checking only `4 × 13 + 56 = 108` misses a lost `1w` paired with an extra `2w`. I also counted every type across all hands and the wall to verify that each still appeared four times.

<a name="choice"></a>

## 4.5　Should I clear the shortest suit or minimize shanten?

[`chooseMissingSuit`](../../win/main.cpp#L264-L283) tries characters, bamboo and dots in that order. No sets have been declared yet, so `fixedMeldCount` is 0. Keeping the best choice so far is enough to return one suit index.

| Hand `68w22345688t159p` | Characters | Bamboo | Dots |
| --- | ---: | ---: | ---: |
| Tiles in the suit | 2 | 8 | 3 |
| Shanten if cleared | 4 | 8 | 3 |

The program clears dots. Keeping `6w` and `8w` lets `7w` complete a sequence. Clearing the shortest suit would break up that opportunity. With equal shanten, prefer fewer tiles to clear. If both comparisons tie, keeping the earlier choice favors the lower suit index.

**How often do the two rules agree?** I shuffled 100,000 times locally using a single engine seeded with 42. Each trial used seat 0’s 13 tiles and an empty visible-tile array. In 25,971 hands two suits tied for shortest. In 6,750 of those hands shanten gave a unique best choice. The current rule picked a shortest suit in 99,726 hands. For the remaining 274, clearing a longer suit gave lower shanten. These figures measure agreement between choices.

**Does lower shanten always mean a better chance to win?** For `33445599w149t23p`, I separately enumerated the next four draws. The model samples uniformly without replacement from the 95 unknown tiles, enforces the missing-suit rule, and allows only self-drawn wins. It ignores calls and the possibility that another player ends the round first.

| Suit to clear | Shanten | Improving copies | Win within 3 draws | Win within 4 draws |
| --- | ---: | ---: | ---: | ---: |
| Bamboo | 3 | 62 | 0% | 0.2621% |
| Dots | 2 | 9 | 0.0195% | 0.1665% |

Clearing dots keeps four pairs. One more copy each of `1t`, `4t` and `9t` completes seven pairs. Clearing bamboo keeps `345w + 345w + 99w + 23p`. It takes at least one more draw, yet wins more often within four draws. In this model, shanten plus one gives the minimum draws needed to win. The probability also depends on the number of draws available.

<details>
<summary>How I calculated these probabilities</summary>

I grouped the first three draws by tile type and weighted each combination by the remaining physical copies. The first two discards must clear the missing suit. On the third draw, count an immediate win if possible. Otherwise pick the legal discard with the most winning copies left, then divide that count by 92 for the conditional probability on the fourth draw. The choice never uses knowledge of the fourth draw. Of `C(95, 3) × 92 = 12,734,180` equally weighted outcomes, clearing bamboo wins in 33,380 and clearing dots wins in 21,205. This independent calculation covers only the stated four-draw model.

</details>

<a name="players"></a>

## 4.6　What belongs to a player, and why does an added kong keep the meld count unchanged?

[`Player` and `Meld`](../../win/main.cpp#L28-L46) group the hand, the suit to clear and fixed sets. `enum class MeldType` distinguishes a pung (`Peng`), an exposed kong from a discard (`MingGang`), a concealed kong (`AnGang`) and a kong added to an existing pung (`BuGang`). Each `Meld` also stores the tile index.

```cpp
struct Player {
    TileCount hand{};
    int missingSuit = -1;
    vector<Meld> fixedMelds;
};

using Players = array<Player, 4>;
```

- `hand{}` initializes every tile count to zero. Indexing a newly created empty `vector<int>` by tile type would be out of bounds.
- `-1` is a sentinel for a suit that has yet to be chosen. Make the choice before using it as an index. [`chooseAllMissingSuits`](../../win/main.cpp#L285-L290) takes `Players&` and uses `auto&` to write each player’s choice back.
- Define `Player` before the `Players` alias. In the opposite order, the compiler could not find the type name.

`fixedMelds` stores the sets already formed. Upgrading a pung of `5w` to a kong changes the existing entry from `Peng` to `BuGang`. Its contribution to `fixedMelds.size()` stays at one. Executing these actions and checking whether another player can rob the kong belong to the upcoming turn logic.

<a name="melds"></a>

## 4.7　Does standard-hand DP need another dimension for declared sets?

Clear bamboo and declare a pung of `9w`. The remaining `123456w55789p` splits into `123w + 456w + 789p + 55p`. Including the pung gives four sets and a pair. Starting at zero sets gave a score of 2. Starting with the declared set gives −1, a win.

```cpp
dp[0][fixedMeldCount][0][0][0] = -1;
// The transitions in between stay the same.
return dp[TILE_TYPES][4][1][0][0];
```

The `meld` index in the [standard-hand DP](../../win/main.cpp#L189-L234) already counts sets. Each pung or kong counts once. `fixedMeldCount` is constant throughout the calculation. Under this project’s rules, [`calculateShanten`](../../win/main.cpp#L147-L151) considers only standard hands once a set is declared. Four matching tiles still in hand can count as two pairs.

<a name="linking"></a>

### Why did compilation succeed but linking fail with Undefined symbols?

I changed the [definition of `getEffectiveTiles`](../../win/main.cpp#L153-L163) to take five parameters but missed the [forward declaration](../../win/main.cpp#L48-L51) and the [call](../../win/main.cpp#L70-L85). C++ allows overloading, so the four- and five-parameter signatures name different functions. The compiler could see the four-parameter declaration. The linker could not find a matching implementation.

When changing a signature I now check **the declaration, definition and every call**. Another easy mistake was `fixedMeldCount /= 0`. In C++, `/=` divides and assigns, so that expression divides by zero. The inequality operator is `!=`.

**Local checks**　A separate test program covered zero through four declared sets. In each case I checked the win, the wait after removing `5p`, improving draws and discard analysis. I also checked seven pairs with no declared sets. These cases passed. The current [`main`](../../win/main.cpp#L292-L341) does not run the tests.

<a name="draw"></a>

## 4.8.1　What should a draw return when the wall is empty?

The next function to implement has this signature.

```cpp
optional<int> drawTile(vector<int>& wall, Player& player);
```

Index 0 is a valid tile, `1w`. How can the caller distinguish that draw from an empty wall? Revisit [`optional` in 1.2](01-win.en.md#parse).

- On success, return the tile index. The dealer’s first draw reduces the wall from 56 to 55 and increases the hand from 13 to 14. Visible counts stay unchanged.
- Handle an empty wall before calling `back()`. Return `nullopt` and leave both the hand and the wall unchanged.

Then come self-drawn wins, concealed and added kongs, discards, other players’ responses and turn order.

[← Step 3](03-standard-dp.en.md) · [Learning index](../learning.en.md) · [Project home](../../README.en.md)
