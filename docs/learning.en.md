# Learning C++ through Sichuan Mahjong

[Project home](../README.en.md) · [简体中文](learning.md) · [Source](../win/main.cpp)

All three steps start from the same 13 tiles, `1112399w123789p`, with bamboo chosen as the suit to clear. The letters `w`, `t` and `p` stand for characters, bamboo and dots.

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

<a name="search"></a>
<a name="discard"></a>
<a name="sort"></a>
<a name="build"></a>

## [Step 3 · Discard choice](learning/03-discard.en.md)

**If I draw `5w` instead, what should I discard?** Compare the distance to a ready hand and the draws that improve it.

- [3.1　Why do seven improving tiles after discarding 5w beat 28 after discarding 9w?](learning/03-discard.en.md#rank)
- [3.2　How does a yes-or-no DFS become a search for minimum shanten?](learning/03-discard.en.md#search)
- [3.3　Why use 13 tiles for shanten and 14 for availability?](learning/03-discard.en.md#discard)
- [3.4　How do I sort and print the options?](learning/03-discard.en.md#sort)
- [3.5　Why does the editor flag code that compiles?](learning/03-discard.en.md#build)

<a name="cases"></a>

## Open issues by step

[Step 1 · Input validation](learning/01-win.en.md#cases) · [Step 2 · A fifth copy](learning/02-waits.en.md#cases) · [Step 3 · Missing suit and exhausted draws](learning/03-discard.en.md#cases)
