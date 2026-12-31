# Learning C++ through Sichuan Mahjong

[Project home](../README.en.md) · [简体中文](learning.md) · [Source](../win/main.cpp)

**Progress · Step 4 of 8**　[4.1–4.7](learning/04-simulation.en.md) cover the deal, suit choice and evaluating hands with declared sets. [Resume at 4.8.1 with `drawTile`](learning/04-simulation.en.md#draw).

The first three steps start from the same 13 tiles, `1112399w123789p`, with bamboo chosen as the suit to clear. The letters `w`, `t` and `p` stand for characters, bamboo and dots.

<a name="hand"></a>
<a name="reference"></a>
<a name="parse"></a>

## [Step 1 · Winning hands](learning/01-win.en.md)

**If I draw `4w`, can I win?** Start with a yes-or-no question about 14 tiles.

- [1.1　Why store a hand as 27 counts?](learning/01-win.en.md#hand)
- [1.2　Why parse backwards, and how do I signal a failed parse?](learning/01-win.en.md#parse)
- [1.3　When should a recursive function use a copy or a reference?](learning/01-win.en.md#reference)
- [1.4　In what order do I check the missing suit, seven pairs and a standard win?](learning/01-win.en.md#win)

## [Step 2 · Winning draws](learning/02-waits.en.md)

**Take the `4w` back out. Which draws win from these 13 tiles?** Reuse the win check in a loop.

- [2.1　How do I try every draw? Why undo a change to a copy?](learning/02-waits.en.md#draw)
- [2.2　How do three winning draws give seven remaining copies?](learning/02-waits.en.md#count)
- [2.3　Can a hand look ready yet have no legal winning draw?](learning/02-waits.en.md#limit)
- [2.4　With 14 tiles, can I reach a ready hand in one discard?](learning/02-waits.en.md#tenpai)

<a name="search"></a>
<a name="discard"></a>
<a name="sort"></a>
<a name="build"></a>

## [Step 3 · Discard choice](learning/03-discard.en.md)

**If I draw `5w` instead, what should I discard?** Compare the distance to a ready hand and the draws that improve it.

- [3.1　Why do seven improving tiles after discarding 5w beat 28 after discarding 9w?](learning/03-discard.en.md#rank)
- [3.2　How does a yes-or-no DFS become a search for minimum shanten?](learning/03-discard.en.md#search)
- [3.3　If I hold four copies of 1w and discard one, why can’t I draw another?](learning/03-discard.en.md#discard)
- [3.4　How do I sort and print the options?](learning/03-discard.en.md#sort)
- [3.5　Why does the editor flag code that compiles?](learning/03-discard.en.md#build)
- [3.6　With four tiles still to clear, why is the lower bound sometimes 4 and sometimes 3?](learning/03-discard.en.md#missing-suit)
- [3.7　Why switch from counting pairs to dynamic programming?](learning/03-discard.en.md#seven-pairs)
- [3.8　Why does one shanten sometimes come with zero improving draws?](learning/03-discard.en.md#cases)

### [Standard-hand DP and lambdas](learning/03-standard-dp.en.md)

- [3.9　What does the DP have to remember about unfinished sequences?](learning/03-standard-dp.en.md#standard-dp)
- [3.10　How many copies do I need, and which choices can I prune?](learning/03-standard-dp.en.md#transition)
- [3.11　Why use a lambda here? What do `[&]` and `return` do?](learning/03-standard-dp.en.md#lambda)
- [3.12　Why start at −1, and how can shanten tell me when I win?](learning/03-standard-dp.en.md#score)

## [Step 4 · Four-player simulation](learning/04-simulation.en.md)

**What changes when four players share a wall?** Build and deal the wall, make each player’s choice, then account for a pung or kong in the DP.

- [4.1　Why use a vector for the wall and an array for the hand?](learning/04-simulation.en.md#wall)
- [4.2　How can a fixed seed still produce different deals?](learning/04-simulation.en.md#shuffle)
- [4.3　How does one tile move from the wall into a player’s hand?](learning/04-simulation.en.md#deal)
- [4.4　Why does size() still return 27 after dealing?](learning/04-simulation.en.md#counts)
- [4.5　Should I clear the shortest suit or minimize shanten?](learning/04-simulation.en.md#choice)
- [4.6　What belongs to a player, and why does an added kong keep the meld count unchanged?](learning/04-simulation.en.md#players)
- [4.7　Does standard-hand DP need another dimension for declared sets?](learning/04-simulation.en.md#melds)

**Next exercise**

- [4.8.1　What should a draw return when the wall is empty?](learning/04-simulation.en.md#draw)

<a name="cases"></a>

## Cases to revisit

[Open · Input validation](learning/01-win.en.md#cases) · [Fixed · Waiting for a fifth copy](learning/02-waits.en.md#cases) · [Fixed · Two groups of four matching tiles](learning/03-discard.en.md#cases)

[Fixed · Missing four-parameter definition at link time](learning/04-simulation.en.md#linking) · [Run the Step 3 analyzer](../README.en.md#cli)
