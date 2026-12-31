# 第 3 步 · 弃牌决策

[← 听牌](02-waits.md) · [学习目录](../learning.md) · [English](03-discard.en.md) · [普通胡 DP 与 Lambda →](03-standard-dp.md)

> 本页的源码行号和终端牌例对应[第 3 步交互版本](../../README.md#cli)。[第 4 步](04-simulation.md)开始引入四名玩家和已完成的面子数。

**问题**　手里是第 2 步的 `1112399w123789p`，定缺条。现在摸到五万，该打哪张？

<a name="rank"></a>

## 3.1　打 5 万有 7 张进张，打 9 万有 28 张，为什么先推荐打 5 万？

运行 `make run`，输入下面两行。

```text
11123599w123789p
1
```

| 弃牌 | 向听数 | 有效进张 | 估算剩余 | 下一张有效牌能带来什么？ |
| --- | ---: | --- | ---: | --- |
| 5 万 | 0 | 1、4、9 万 | 7 张 | 直接胡牌 |
| 2 万 | 0 | 4 万 | 4 张 | 直接胡牌 |
| 9 万 | 1 | 1 到 9 万 | 28 张 | 进入听牌 |

[第 2 步](02-waits.md#count)算过打五万后的 7 张牌。打九万后的 28 张牌作用不同。例如摸到四万，再打掉剩下的九万，手里留下 `1112345w123789p`，这时才听牌。

**向听数（Shanten）** 记录距离听牌还有几步，−1 表示已胡，0 表示听牌。**有效进张（Ukeire）** 是能让这个数降低的牌。比较距离之后，再比较同一距离下有多少机会走近一步。

<a name="search"></a>

## 3.2　如何把判胡 DFS 改成求最小向听数？

[旧版判胡 DFS](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L337-L373) ｜ [旧版向听数 DFS](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L279-L333) ｜ [现版普通胡 DP](03-standard-dp.md#standard-dp)

判胡只要找到一条能拆完的路径。向听数搜索要比较各种拆法，所以每层记录最小值，最后 `return minimum;`。我曾经只更新了局部变量，忘记把结果返回给上一层，编译器的 `-Wreturn-type` 抓住了这个错误。

普通向听数的搜索有七种分支。刻子、顺子各记一个面子。对子、相邻的两张牌、隔一张的两张牌可以记作搭子。另外还可以选一对作将，或者把当前牌当孤张跳过。每个分支都要拿牌、递归、恢复。

| 这次拆分的状态 | 如何处理 |
| --- | --- |
| `meld + taatsu > 4` 或 `pair > 1` | 超出牌型所需，返回 100，让取最小值时排除这条路径 |
| `meld + taatsu == 4` | 继续搜索，剩下的牌里可能还有将牌 |
| 牌已拆完 | 用 `8 - 2 * meld - taatsu - pair` 评价这次拆分 |

`meld` 记录面子数，`taatsu` 记录搭子数，`pair` 只记录是否选了将牌。后来遇到[两组四张同牌的反例](#cases)，才发现只数面子和搭子会漏掉牌的余量。现在 [`calculateShanten`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L125-L128) 取普通胡 DP 和[七对 DP](#seven-pairs) 的较小值。两套算法都在转移时检查定缺和余量。

**漏一个分支就会改变结论。** 试着拆 `123456789w1377t`。三组万子顺子和一对七条以外还剩一条、三条。漏掉嵌张搭子时算出一向听，补上后得到零向听，正好听二条。

<a name="discard"></a>

## 3.3　手里有四张一万，打掉一张后为什么不能再摸到一万？

[生成弃牌方案](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L48-L63) ｜ [枚举有效进张](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L130-L140)

输入 `11112223w134789t`，定缺筒。我原先只检查弃牌后的 13 张手牌。打一万后手里剩三张，于是程序又把一万列为了有效进张。现在我用 `visibleTiles` 记录手牌以外已经看见的牌。

```cpp
tiles[i]--;
visibleTiles[i]++;
auto shanten = calculateShanten(tiles, missingSuit, visibleTiles);
auto effectiveTiles = getEffectiveTiles(tiles, missingSuit, shanten, visibleTiles);
tiles[i]++;
visibleTiles[i]--;
```

| 时点 | 手牌中的一万 | 已公开的一万 | 最多还能摸到 |
| --- | ---: | ---: | ---: |
| 模拟前 | 4 | 0 | 0 |
| 模拟打出一万 | 3 | 1 | 0 |
| 回溯后 | 4 | 0 | 0 |

打牌只改变牌的位置，已知总数保持不变。所以向听数要在剩 13 张时计算，余量可以在恢复后用 `4 - tiles[i] - visibleTiles[i]` 计算。这个例子里，进张从 8 种修正为 **7 种**，总数仍是 **22 张**。原先多算的那一种牌余量正好为零。

命令行把 `visibleTiles` 初始化为全零，暂时只记录正在模拟的那张弃牌。要测试已有的牌河，可以直接给[听牌函数](02-waits.md#count)传入公开牌数组。

<a name="sort"></a>

## 3.4　怎么写比较函数，再把结果排成表格？

[比较函数和输出](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L65-L92)

`struct DiscardOption` 把弃牌编号、向听数、有效进张列表、剩余张数放在一起。`vector<DiscardOption>` 保存所有合法方案。遍历时用 `const auto&`，避免每轮都复制结构体里的 `vector`。

```cpp
sort(options.begin(), options.end(), compare);
```

`begin()` 指向开头，`end()` 指向末尾的下一个位置。传入 `compare` 这个函数，排序算法会反复问“a 是否应排在 b 前面？”先比向听数，小的靠前。相同时比较剩余张数、有效进张种类，多的靠前。最后按牌编号升序。完全相同时返回 `false`，这也是不能把 `<` 换成 `<=` 的原因。

单独练习第一条规则时，也可以把它写成 Lambda。项目中保留了完整的具名比较函数。

```cpp
auto fewerSteps = [](const auto& a, const auto& b) {
    return a.shanten < b.shanten;
};
```

`[]` 表示没有捕获外部局部变量。对比 Haskell 的 `sortBy`，C++ 的比较函数返回 `bool`，`std::sort` 直接改变原容器的顺序。

打印时用 C++20 的 `std::format` 生成字符串，再交给 `cout`。`{:<8}` 左对齐，`{:^8}` 居中，`{:>10}` 右对齐。宽度是最小宽度。我把长度不固定的有效进张放在最后一列，这样它再长也不会挤乱前面的数字。

```cpp
cout << format("{:<8}{:^8}{:>10}  {}\n", "5万", 0, 7, "1万 4万 9万");
```

<a name="build"></a>

## 3.5　为什么能编译，VS Code 却还在报错？

[根目录 Makefile](../../Makefile) 把任务交给 [win/Makefile](../../win/Makefile)。`make` 编译，`make run` 编译并运行。程序在 `cin` 等待输入时会停下来，所以后来给手牌和定缺都加了提示。

- **声明顺序**　`calculateShanten` 在七对 DP 定义之前调用它，因此要先写[前向声明](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L26-L29)。新增 `visibleTiles` 参数时，需要一起核对声明（declaration）、定义（definition）和调用（call）。
- **编译器与编辑器**　有一次 Clang 编译通过，VS Code 却不认识 `optional` 和 `nullopt`。Makefile 已用 `-std=c++20`，把本地 C/C++ 扩展的 `C_Cpp.default.cppStandard` 也设成 `c++20` 后，三处红线消失了。
- **检查警告**　我用 `make -B` 强制重编。`-Wall -Wextra` 帮我发现了未使用的变量、漏写的返回值，以及混用 `&&` 和 `||` 时容易看错的筛选条件。

<a name="missing-suit"></a>

## 3.6　定缺还剩四张，为什么有时下限是 4，有时是 3？

我用 `123456789w22345t` 定缺条测试。打二条后还剩 `2345条`。以前 DFS 把 `234条` 当作顺子、五条当作单吊，算出了零向听。可是这四张条都必须打掉。

[旧版的计算](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/9ed3419db0117d172c37b37c0084cb22be1f39d0/win/main.cpp#L251-L274)在清零定缺花色前先统计总张数和定缺张数，再算牌型向听数。

```cpp
int lowerBound = (totalCount == 14) ? missingCount - 1 : missingCount;
int result = max(shanten, lowerBound);
```

- **13 张**　还剩四张条，至少需要四次摸打。
- **14 张**　刚摸到一筒，手里仍有四张条，但能立刻打掉一张，之后至少还要三次摸打。
- **已经胡牌**　14 张、定缺清空，下限为 −1，保留了胡牌的分数。

三元运算符 `? :` 根据总张数选择下限。清定缺和改善牌型可以在同一次摸打中完成，所以用 `max` 合并这两个限制。选普通胡或七对时，任一牌型都能赢，所以用 `min`。

现在[两套 DP](03-standard-dp.md#transition) 都禁止目标牌型含有定缺牌，下限自然成立。13 张里有 4 张条，最多只能留下 9 张，要凑齐 14 张至少还要摸 5 张，即 4 向听。14 张里有 4 张条，最多能留下 10 张，下限就是 `14 - 10 - 1 = 3`。

<a name="seven-pairs"></a>

## 3.7　七对为什么要从数对子改成动态规划？

[原来的计数公式](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L271-L277) ｜ [现在使用的七对 DP](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L142-L164)

手里是 `11224455w77889t`，定缺筒。已经有六对，单张九条看起来只差一张。若另外三张九条都已经公开，就要换个目标。比如再摸两张一万，把四张一万算成两对。用公开牌数组实测，七对向听数从 **0 变成 1**。

**状态**　`dp[i][j]` 表示只用前 `i` 种牌凑出 `j` 对，最少还要摸入几张。初始时 `dp[0][0] = 0`，其他格子填 `INF`。数组下标从 0 开始，所以第 `i` 种牌的数量是 `tiles[i - 1]`。

**转移**　我用 `111223w` 做手算练习。只看这三种牌，目标是四对。三万有一张，可以贡献 `k` 对。

| 三万贡献 | 前两种牌还要凑 | 需要摸入的总张数 |
| --- | --- | --- |
| 0 对 | 4 对 | `dp[2][4] + 0 = 3` |
| 1 对 | 3 对 | `dp[2][3] + 1 = 2` |
| 2 对 | 2 对 | `dp[2][2] + 3 = 3` |

最少摸两张。我一开始把上一行的列下标写成了 `k`。想清楚当前已经贡献几对后，就知道剩下的目标是 **`j - k`**。下面用 `x = tiles[i - 1]` 表示手里已有的张数。

```cpp
for (int k = 0; k <= 2 && k <= j; k++) {
    if ((i - 1) / 9 == missingSuit && k > 0) continue;
    int need = max(0, 2 * k - x);
    if (need > 4 - x - visibleTiles[i - 1]) continue;
    dp[i][j] = min(dp[i][j], dp[i - 1][j - k] + need);
}
```

**返回值**　目标是七对。若 `dp[TILE_TYPES][7]` 可达，最后一张摸入时就胡牌，所以向听数等于所需摸牌数减一。不可达时保留 `INF`，避免把 100 减成 99。

**本地验证**　用 5,000 组随机手牌和公开牌，按每种牌补成第一对、第二对分别需要的张数独立核算。4,707 组可达结果一致，293 组无法凑齐七对，均返回 `INF`。这项测试只覆盖七对。

<a name="cases"></a>

## 3.8　为什么显示一向听，却找不到一张有效进张？

**已修复**　运行 `make run`，输入 `1111678w1111678p`，定缺选 `1`。一万和一筒各有四张，任何需要第五张的拆法都走不通。对照两版程序的输出，区别出在打六万这一行。

| 打出 | 旧版 DFS 估算 | 现版 DP 结果 | 下一次有效摸打后 |
| --- | --- | --- | --- |
| 一万 | 1 向听，58 张进张 | 1 向听，58 张进张 | 能听牌 |
| 六万 | 1 向听，0 张进张 | **2 向听，58 张进张** | 降到 1 向听 |

**为什么从 0 张变成了 58 张？** 打六万后剩 `111178w1111678p`。枚举摸入万子或筒子再弃一张，共 123 种合法组合，都不能直接听牌。摸入条子又必须打回。旧版以 1 向听为起点，要求下一张就能听，所以找不到进张。

实际上，先摸六万、打一万，再摸五万、打一筒，能留下 `1115678w111678p`，听五万和八万。一次摸打做不到，两次可以，所以起点是 **2 向听**。此时只要能降到 1 向听就算有效。两门花色共 72 张，手里和刚打出的牌合计已知 14 张。这个例子里剩余的 `72 - 14 = 58` 张都能让牌型前进一步。两个方案的进张张数相同，打一万仍然离听牌更近。

**下一问**　七对只需要决定每种牌贡献几对。普通胡的一组顺子会用到三种牌。走到五万时，怎么知道三万和四万开头的顺子已经占了几张五万？[跟着一手牌走完状态转移](03-standard-dp.md#standard-dp)。

[← 第 2 步 · 听牌](02-waits.md) · [学习目录](../learning.md) · [普通胡 DP 与 Lambda →](03-standard-dp.md)
