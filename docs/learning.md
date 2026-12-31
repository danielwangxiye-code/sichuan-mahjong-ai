# 川麻 C++ 学习笔记

[项目首页](../README.md) · [English](learning.en.md) · [对照源码](../win/main.cpp)

**当前进度 · 第 4 / 8 步**　[4.1–4.7](learning/04-simulation.md) 已完成四人发牌、自动定缺和碰杠后的手牌分析。[下次从 4.8.1 的 `drawTile` 继续](learning/04-simulation.md#draw)。

前三步都从同一副底牌出发。手里有 `1112399w123789p`，定缺条。`w` 代表万，`t` 代表条，`p` 代表筒。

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
- [2.4　有 14 张牌时，怎样确认打完一张就能听牌？](learning/02-waits.md#tenpai)

<a name="search"></a>
<a name="discard"></a>
<a name="sort"></a>
<a name="build"></a>

## [第 3 步 · 弃牌决策](learning/03-discard.md)

**如果摸到 5 万，该打哪张？** 比较不同弃牌后的向听数和有效进张。

- [3.1　打 5 万有 7 张进张，打 9 万有 28 张，为什么先推荐打 5 万？](learning/03-discard.md#rank)
- [3.2　如何把判胡 DFS 改成求最小向听数？](learning/03-discard.md#search)
- [3.3　手里有四张一万，打掉一张后为什么不能再摸到一万？](learning/03-discard.md#discard)
- [3.4　怎么写比较函数，再把结果排成表格？](learning/03-discard.md#sort)
- [3.5　为什么能编译，VS Code 却还在报错？](learning/03-discard.md#build)
- [3.6　定缺还剩四张，为什么有时下限是 4，有时是 3？](learning/03-discard.md#missing-suit)
- [3.7　七对为什么要从数对子改成动态规划？](learning/03-discard.md#seven-pairs)
- [3.8　为什么显示一向听，却找不到一张有效进张？](learning/03-discard.md#cases)

### [普通胡 DP 与 Lambda](learning/03-standard-dp.md)

- [3.9　顺子会占用后面的牌，DP 要记住什么？](learning/03-standard-dp.md#standard-dp)
- [3.10　这一层需要几张牌？哪些选择要剪掉？](learning/03-standard-dp.md#transition)
- [3.11　为什么用 Lambda 写转移？`[&]` 和 `return` 管到哪里？](learning/03-standard-dp.md#lambda)
- [3.12　为什么初值可以是 −1？为什么现在能直接用向听数判胡？](learning/03-standard-dp.md#score)

## [第 4 步 · 四人单机模拟](learning/04-simulation.md)

**四个人共用一副牌墙，怎样管理各自的手牌？** 从洗牌和发牌开始，让玩家各自定缺，再让向听数计算识别已经碰杠的面子。

- [4.1　为什么牌墙用 vector，手牌用 array？](learning/04-simulation.md#wall)
- [4.2　固定随机种子，为什么每局还能洗出不同的牌？](learning/04-simulation.md#shuffle)
- [4.3　从牌墙取一张牌，怎样发给指定玩家？](learning/04-simulation.md#deal)
- [4.4　发完牌，为什么手牌的 size() 还是 27？](learning/04-simulation.md#counts)
- [4.5　定缺选张数最少的一门，还是选向听数最低的一门？](learning/04-simulation.md#choice)
- [4.6　一个玩家要保存什么？补杠为什么不能再加一个面子？](learning/04-simulation.md#players)
- [4.7　碰杠以后，普通胡 DP 需要再加一维吗？](learning/04-simulation.md#melds)

**下次练习**

- [4.8.1　牌墙空了，摸牌函数应该返回什么？](learning/04-simulation.md#draw)

<a name="cases"></a>

## 按步骤复查样例

[待修 · 输入格式](learning/01-win.md#cases) · [已修复 · 等待第五张同牌](learning/02-waits.md#cases) · [已修复 · 两组四张同牌](learning/03-discard.md#cases)

[已修复 · 四参数版本的链接错误](learning/04-simulation.md#linking) · [运行第 3 步的交互牌例](../README.md#cli)
