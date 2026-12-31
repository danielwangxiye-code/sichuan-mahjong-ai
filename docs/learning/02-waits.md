# 第 2 步 · 听牌

[← 判胡](01-win.md) · [学习目录](../learning.md) · [English](02-waits.en.md) · [弃牌决策 →](03-discard.md)

> 本页的源码行号和终端牌例对应[第 3 步交互版本](../../README.md#cli)。[第 4 步](04-simulation.md)开始引入四名玩家和已完成的面子数。

**问题**　从第 1 步的胡牌里拿走四万，剩下 `1112399w123789p` 共 13 张，仍然定缺条。还有哪些牌能胡？

**结果**　听一万、四万、九万，共 3 种，估算还剩 7 张。

> 这一页保留第一版 [`getWinningTiles`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L391-L401) 的枚举练习。现在手牌为 0 向听时，[`getEffectiveTiles`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L130-L140) 列出的就是可以胡的牌。命令行需要输入 14 张，可以用[第 3 步的输入](03-discard.md#rank)查看打五万的那一行。

<a name="draw"></a>

## 2.1　怎样枚举下一张牌？传了副本为什么还要回溯？

第 1 步的 `canWin` 已经能检查 14 张牌。这一步只需把每种可能摸到的牌试一遍。`visibleTiles` 记录手牌以外已知的牌。手里和桌面合计已经有四张时直接跳过。

```cpp
if (tiles[i] + visibleTiles[i] < 4) {
    tiles[i]++;
    if (canWin(tiles, missingSuit)) result.push_back(i);
    tiles[i]--;
}
```

`getWinningTiles` 按值接收 `TileCount tiles` 来试摸牌，按 `const TileCount& visibleTiles` 读取公开牌。副本在进入函数时创建一次，循环里的 27 次尝试共用它。如果忘了减回去，第一轮试一万时有 14 张，第二轮试二万时就变成了 15 张。

返回值是 `vector<int>`，因为一手牌能听几种事先不知道。`push_back(i)` 存入的是摸入牌的编号。这手牌返回 `{0, 3, 8}`，用 [`tileToString`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L76-L78) 就能还原成中文牌名。

<a name="count"></a>

## 2.2　为什么听 3 种牌，估算还剩 7 张？

把两组筒子 `123筒 + 789筒` 固定下来，只看万子的变化。下表的每一行都是从同一副 13 张牌开始。

| 摸入 | 万子怎么拆 | 手里原有 | 估算剩余 |
| --- | --- | ---: | ---: |
| 1 万 | `111万 + 123万 + 99万` | 3 | 1 |
| 4 万 | `111万 + 234万 + 99万` | 0 | 4 |
| 9 万 | `123万 + 999万 + 11万` | 2 | 2 |

`winningTiles.size()` 得到 3 种牌。[`countRemainingTiles`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L40-L46) 则把每种牌还可能剩下的张数相加，得到 `1 + 4 + 2 = 7`。上表假设此前没有公开牌。在函数测试中，把 `visibleTiles[3]` 设为 1，表示已经打过一张四万，总数就变成 6。若四张四万都已公开，只剩一万和九万，共 3 张。

这时又能看出范围 `for` 的区别。遍历 `TileCount` 得到每种牌的张数，遍历 `winningTiles` 得到牌的编号，所以这里可以用 `tiles[index]`。

```cpp
int sum = 0;
for (int index : winningTiles) {
    sum += 4 - tiles[index] - visibleTiles[index];
}
```

<a name="limit"></a>

## 2.3　看起来只差一张，为什么摸什么都胡不了？

我用两副只差一张条子的手牌来检查枚举。定缺都是筒。

| 13 张手牌 | 关键搭子 | 枚举结果 |
| --- | --- | --- |
| `123456789w1377t` | `13条` | 只听 2 条 |
| `123456789w3477t` | `34条` | 听 2 条、5 条 |

这两手都能摸到一张实际存在的牌，补完最后一组。还有一种情况是，牌形看起来只差一张，但那张牌已经用完了。

<a name="cases"></a>

### 已修复 · 等待第五张一万

在命令行输入 `1111w123456789t9p`，定缺选 `2`。打掉唯一的九筒后，手里是 `1111w123456789t`。

原来的 DFS 把三张一万拆成刻子，再把剩下的一万当作单吊。问题是四张一万都在手里。旧版靠逐张枚举来复核听牌。现在[普通胡 DP](03-standard-dp.md#transition) 在选刻子和将牌时就会发现五张超过了上限，直接舍弃这个方案。打九筒后显示 **1 向听**。下一次摸到五万再打一万，就能单吊五万。

<a name="tenpai"></a>

## 2.4　有 14 张牌时，怎样确认打完一张就能听牌？

手里是 `11119w123456789t`，定缺筒。打九万会留下上面那副无牌可胡的手牌，打一万却可以单吊九万。只要有一种合法弃牌能留下至少一种还有余量的胡牌，就能进入听牌。

第一版把这层枚举提取成 [`canDiscardToTenpai`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L253-L268)。先按定缺规则筛选弃牌，再执行下面这段代码。

```cpp
tiles[i]--;
visibleTiles[i]++;
bool ready = !getWinningTiles(tiles, missingSuit, visibleTiles).empty();
tiles[i]++;
visibleTiles[i]--;
if (ready) return true;
```

这里两个数组都按值传入。传值保护调用者，回溯保护下一轮枚举。`getWinningTiles` 只读公开牌，所以可以把刚修改过的副本以常量引用传给它。

现在 [`getDiscardOptions`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L48-L63) 会计算每个合法弃牌方案的向听数。只要其中一个是 0，就能打听。旧版 `canDiscardToTenpai` 已保留在注释里。

用 `1119w123456789t` 定缺筒，直接给 `calculateShanten` 传入不同的公开牌数组。已公开两张九万时还能胡最后一张，向听数为 0。公开三张时，九万全都已知，向听数变成 1。

**下一步**　回到开头的 `1112399w123789p`。假如摸到的是五万，打回五万能听 3 种。还有更好的选择吗？

[← 第 1 步 · 判胡](01-win.md) · [学习目录](../learning.md) · [第 3 步 · 弃牌决策 →](03-discard.md)
