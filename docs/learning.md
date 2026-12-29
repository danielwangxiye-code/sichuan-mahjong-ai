# 川麻 C++ 学习笔记

[项目首页](../README.md) · [English](learning.en.md) · [对照源码](../win/main.cpp)

三步都从同一副底牌出发。手里有 `1112399w123789p`，定缺条。`w` 代表万，`t` 代表条，`p` 代表筒。

<a name="hand"></a>
<a name="reference"></a>
<a name="parse"></a>

## [第 1 步 · 判胡](learning/01-win.md)

**摸到 4 万，这 14 张牌能胡吗？** 先学会用程序回答一个是非题。

- [1.1　为什么用 27 个计数保存手牌？](learning/01-win.md#hand)
- [1.2　为什么倒着读字符串？解析失败怎么返回？](learning/01-win.md#parse)
- [1.3　递归时，什么时候传值，什么时候传引用？](learning/01-win.md#reference)
- [1.4　定缺、七对和普通胡按什么顺序检查？](learning/01-win.md#win)

## [第 2 步 · 听牌](learning/02-waits.md)

**拿掉 4 万，这 13 张牌还能胡哪几张？** 把第一步的判胡函数放进循环里。

- [2.1　怎样枚举下一张牌？传了副本为什么还要回溯？](learning/02-waits.md#draw)
- [2.2　为什么听 3 种牌，估算还剩 7 张？](learning/02-waits.md#count)
- [2.3　看起来只差一张，为什么摸什么都胡不了？](learning/02-waits.md#limit)

<a name="search"></a>
<a name="discard"></a>
<a name="sort"></a>
<a name="build"></a>

## [第 3 步 · 弃牌决策](learning/03-discard.md)

**如果摸到 5 万，该打哪张？** 比较不同弃牌后的向听数和有效进张。

- [3.1　打 5 万有 7 张进张，打 9 万有 28 张，为什么先推荐打 5 万？](learning/03-discard.md#rank)
- [3.2　如何把判胡 DFS 改成求最小向听数？](learning/03-discard.md#search)
- [3.3　算向听数用 13 张，算余量为什么用 14 张？](learning/03-discard.md#discard)
- [3.4　怎么写比较函数，再把结果排成表格？](learning/03-discard.md#sort)
- [3.5　为什么能编译，VS Code 却还在报错？](learning/03-discard.md#build)

<a name="cases"></a>

## 按步骤复查还没解决的问题

[第 1 步 · 输入格式](learning/01-win.md#cases) · [第 2 步 · 第五张同牌](learning/02-waits.md#cases) · [第 3 步 · 定缺和进张余量](learning/03-discard.md#cases)
