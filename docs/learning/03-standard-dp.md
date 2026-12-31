# 第 3 步续 · 普通胡 DP 与 Lambda

[← 两组四张同牌的反例](03-discard.md#cases) · [学习目录](../learning.md) · [English](03-standard-dp.en.md) · [对照源码](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L166-L211)

> 本页的源码行号和终端牌例对应[第 3 步交互版本](../../README.md#cli)。[第 4 步](04-simulation.md)开始引入四名玩家和已完成的面子数。

**这次换个方向想。** 以前用 DFS 拆手里的牌，可能把四张一万拆成刻子和单张，最后等一张摸不到的第五张一万。现在先问“要凑成一副能胡的牌，每种牌得用几张？”手里够用就不花代价，缺的要补，补不到就放弃这个目标。

<a name="standard-dp"></a>

## 3.9　顺子会占用后面的牌，DP 要记住什么？

用 `make run` 输入下面两行，程序会输出“可以胡牌”。试着先数一数四张五万分别给了谁。

```text
33444555566799w
1
```

一种拆法是 `345万 + 345万 + 456万 + 567万 + 99万`。走到五万时，三万开头的两组顺子各需要一张五万收尾，四万开头的一组要一张五万接在中间。还可以用最后一张五万开一组 `567万`。

**走到当前牌时，只需记住前两个点数各开了几组顺子。** 再早开始的顺子已经结束。把这两个数叫作 `a` 和 `b`，当前新开的组数叫作 `c`。

| 当前牌 | 进入时 `(a, b)` | 新开 `c` 组 | 顺子共用几张当前牌 | 传给下一层 `(b, c)` |
| --- | --- | ---: | ---: | --- |
| 三万 | (0, 0) | 2 | 2 | (0, 2) |
| 四万 | (0, 2) | 1 | 3 | (2, 1) |
| 五万 | (2, 1) | 1 | 4 | (1, 1) |
| 六万 | (1, 1) | 0 | 2 | (1, 0) |
| 七万 | (1, 0) | 0 | 1 | (0, 0) |

从五万走到六万，`345万` 已经结束，`456万` 要收尾，`567万` 要接中间那张。这就是为什么 `(a, b)` 更新成 `(b, c)`。九万处再选一对作将。

[状态数组](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L166-L185) `dp[i][meld][pair][a][b]` 保存处理完前 `i` 种牌后，到达这个状态的最小代价。这里的代价是已累计的缺牌张数减一，原因见 [3.12](#score)。

| 下标 | 含义 | 范围 |
| --- | --- | --- |
| `i` | 已处理的牌种数。下一种牌的编号是 `i` | 0 到 27，27 表示处理完毕 |
| `meld` | 已选的面子数，顺子在起点就计入 | 0 到 4 |
| `pair` | 是否已经选将 | 0 或 1 |
| `a`、`b` | 分别在 `i - 2`、`i - 1` 开始的顺子数 | 各 0 到 4，开头填 0 |

所以数组大小是 `[28][5][2][5][5]`。第 0 层表示还没处理任何牌。面子最多 4 组，用下标 0 到 4，刚好 5 个位置。

<a name="transition"></a>

## 3.10　这一层需要几张牌？哪些选择要剪掉？

固定 `c` 后，用 `t` 表示在这里选一个刻子，用 `q` 表示选一对作将。两者取值都是 0 或 1。三种位置的顺子每组各用一张当前牌，所以有

```cpp
int required = a + b + c + 3 * t + 2 * q;
int need = max(0, required - tiles[i]);
```

`required` 是目标牌型需要的总张数，`need` 是还得摸几张。比如上表的五万需要 4 张。手里有 3 张时还差 1 张。如果牌河里已经有 1 张，可摸的上限就是 `4 - 3 - 1 = 0`，这条路走不通。多出来的牌可以打掉，所以 `need` 最低为 0。

[剪枝和转移](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L184-L203)按下面的顺序判断。

1. `current == INF` 表示之前没有方案能到这里，跳过这个状态。
2. 八、九不能新开顺子，所以 `num >= 8` 时只允许 `c == 0`。仍能用八、九完成 `789`。这样不同花色也不会连成顺子。
3. `meld + c + t` 不能超过 4，`pair + q` 不能超过 1。之前开过的顺子已经算进 `meld`，不用再加 `a + b`。
4. 遇到定缺花色时，只允许 `required == 0`。仍要从第 `i` 层走到第 `i + 1` 层，直接跳过整层会让后面的状态都不可达。
5. `need` 不能超过 `4 - tiles[i] - visibleTiles[i]`。这一步也能挡住等待第五张同牌的拆法。

通过检查后，状态变成 `dp[i + 1][meld + c + t][pair + q][b][c]`。多种拆法到达同一格时，留下 `current + need` 最小的那种。

<a name="lambda"></a>

## 3.11　为什么用 Lambda 写转移？`[&]` 和 `return` 管到哪里？

`(t, q)` 只有三种可行选择。`(0, 0)` 只处理顺子，`(0, 1)` 另取一对作将，`(1, 0)` 另取一个刻子。`(1, 1)` 光刻子和将就得用五张同牌。把共同的判断写进一个局部可调用对象 `transfer`，就能在循环里直接试三次。

```cpp
auto transfer = [&](int t, int q) { // lambda expression
    if (meld + c + t > 4) return;
    if (pair + q > 1) return;
    int required = a + b + c + 3 * t + 2 * q;
    if (i / 9 == missingSuit && required > 0) return;
    int need = max(0, required - tiles[i]);
    if (need > 4 - tiles[i] - visibleTiles[i]) return;
    // 合法性判断和状态转移
    int& next = dp[i + 1][meld + c + t][pair + q][b][c]; // Reference
    next = min(next, current + need);
};
transfer(0, 0);
transfer(0, 1);
transfer(1, 0);
```

- `auto` 让编译器推导这个 Lambda 表达式生成的闭包（closure）类型。括号里的 `t`、`q` 由每次调用传入。
- `[&]` 让用到的外层局部变量默认按引用捕获（capture）。这里要读当前循环的 `i`、`c` 等值，还要写回原来的 `dp`。定义后就在当前循环里调用，引用的变量都还活着。
- `int& next` 给表里的那一格起了个别名。若写成 `int next`，更新的只是局部副本。
- `return;` 只结束本次 `transfer` 调用。例如已经选过将，`transfer(0, 1)` 会提前返回，下一行 `transfer(1, 0)` 仍然会执行。外层的 `continue` 才会跳到对应循环的下一轮。

**捕获小练习**　先猜输出，再看注释。`[]` 不捕获外层局部变量。[排序时的 Lambda](03-discard.md#sort)只用参数就够了。下面两个函数都要读 `x`。

```cpp
int x = 10;
auto byValue = [=]() { return x; };
auto byRef = [&]() { return x; };
x = 20;
std::cout << byValue() << ' ' << byRef() << '\n';  // 10 20
```

`[=]` 在创建闭包时复制 `x`。`[&]` 在调用时读外面的 `x`。默认情况下不能在 Lambda 体内修改按值捕获的 `int`。加上 `mutable` 后，可以修改闭包自己的副本。

```cpp
int n = 10;
auto bump = [=]() mutable { return n += 5; };
std::cout << bump() << ' ' << bump() << ' ' << n << '\n';  // 15 20 10
```

<a name="score"></a>

## 3.12　为什么初值可以是 −1？为什么现在能直接用向听数判胡？

最后一次摸牌就胡了。目标还差 1 张时已经听牌，向听数应为 0。差 0 张就是已经胡牌，向听数为 −1。因此 **向听数 = 最少还需摸入的张数 − 1**。这个减一来自向听数的定义，与数组下标从零开始无关。

| 写法 | 起点 | 终点 |
| --- | --- | --- |
| [七对 DP](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L142-L164) | `dp[0][0] = 0` | 可达时返回 `draws - 1`，不可达时返回 `INF` |
| [普通胡 DP](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L166-L211) | `dp[0][0][0][0][0] = -1` | 直接返回 `dp[27][4][1][0][0]` |

普通胡要凑齐四个面子、一个将，最后两个零表示没有待完成的顺子。每条可达路径都从 −1 起算，没走到的格子仍是 `INF`。省掉的是**返回时**对 `INF` 的判断，转移前仍有 `if (current == INF) continue;`。

[`calculateShanten`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L125-L128) 取两套 DP 的最小值。对通过校验的 14 张手牌，若结果为 −1，就有一种合法胡牌方式不缺任何牌。[`main` 直接判胡](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L240-L243)。弃牌后剩 13 张，若结果为 0，[有效进张](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L130-L140)就是能把分数降到 −1 的胡牌。旧版 DFS 和听牌复核代码保留在[文件末尾的注释](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L253-L402)中。

**本地验证**　我用独立程序枚举两门花色中四个面子加一对将的目标牌型，逐种计算缺多少张，和普通胡 DP 对照。18 组指定牌例和 5,000 组随机手牌及公开牌结果一致，其中 810 组随机样例没有可达的普通胡目标。另用 10,000 手牌对照旧版 `canWin`，判胡结果一致。

[← 回到 3.8](03-discard.md#cases) · [学习目录](../learning.md) · [第 4 步 · 建牌墙和发牌 →](04-simulation.md)
