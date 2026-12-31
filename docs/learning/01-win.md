# 第 1 步 · 判胡

[学习目录](../learning.md) · [English](01-win.en.md) · [下一步 · 听牌 →](02-waits.md)

> 本页的源码行号和终端牌例对应[第 3 步交互版本](../../README.md#cli)。[第 4 步](04-simulation.md)开始引入四名玩家和已完成的面子数。

**问题**　手里有 `1112399w123789p`，定缺条。摸到 4 万，能胡吗？

**结果**　可以。把两张九万留作将牌，剩下的牌刚好拆成 `111万 + 234万 + 123筒 + 789筒`。定缺的条子也已经清空。

> 本页保留第 1 步写的 DFS 和回溯练习。旧函数已注释，第 3 步在 [`main`](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L240-L243) 中用 `calculateShanten(...) == -1` 判胡。[为什么这样判断？](03-standard-dp.md#score)

在仓库根目录运行 `make run`，先输入手牌，再输入定缺编号。万、条、筒分别对应 `w / t / p` 和 `0 / 1 / 2`。

```text
11123499w123789p
1
```

程序输出 `可以胡牌`，随后退出。下面按从输入到判胡的顺序看实现。

<a name="hand"></a>

## 1.1　为什么用 27 个计数保存手牌？

[手牌类型与出牌方案](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L9-L24) ｜ [解析手牌](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L94-L113)

以前打竞赛习惯写 `#include <bits/stdc++.h>`。这次在 Mac 上用 Clang，按实际用途引入 `<array>`、`<vector>`、`<optional>`、`<format>` 等标准头文件。下面的片段沿用项目里的 `using namespace std;`。

```cpp
constexpr int TILE_TYPES = 27;
using TileCount = array<int, TILE_TYPES>;
TileCount hand{};
```

- `constexpr` 让编译器在编译期就知道数组的长度。
- `using` 给已有类型取别名。第三行才创建手牌对象，`{}` 把每个计数初始化为零。
- `std::array` 长度固定，适合记录 27 种牌。`std::vector` 长度可变，适合存放一手牌产生的若干弃牌方案。

我一开始把每张牌的编号依次写进数组。判胡时真正需要查的是某张牌还有几张，所以改用**下标表示牌的种类，元素值表示张数**。读到第二个一万时，继续给 `hand[0]` 加一。

| 牌 | 花色编号 | 点数 | 下标 `suit * 9 + rank - 1` |
| --- | ---: | ---: | ---: |
| 1 万 | 0 | 1 | 0 |
| 5 条 | 1 | 5 | 13 |
| 9 筒 | 2 | 9 | 26 |

这也解释了为什么 `for (int i : hand)` 里再访问 `hand[i]` 会出错。每次拿到的 `i` 是 0 到 4 的张数，永远选不到下标 13 的五条。只统计对子数时用范围 `for` 就很合适。

```cpp
int pairs = 0;
for (int count : hand) {
    pairs += count / 2;
}
```

<a name="parse"></a>

## 1.2　为什么倒着读字符串？解析失败怎么返回？

[parseHand](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L94-L113) ｜ [main 中的校验](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L213-L243)

`123w456t` 从右往左读，先看到 `t`，再处理 6、5、4。遇到 `w` 就换成万。用 `type = -1` 标记还没读到花色，像 `123w456` 这种末尾缺花色的输入就能提前退出。

### `auto` 和无符号下溢

曾经写过 `for (auto i = input.size() - 1; i >= 0; i--)`。`size()` 返回无符号整数，减到零后再减一会绕回一个大正数。条件 `i >= 0` 始终成立。

当前代码用 `int` 作循环变量。更稳妥的 C++20 写法是在做减法前就拿到有符号长度。下面是可替换的写法，需要 `<iterator>`。

```cpp
for (auto i = std::ssize(input) - 1; i >= 0; --i) {
    // 处理 input[i]
}
```

### `std::optional` 和 `std::nullopt`

C++17 的 `optional<TileCount>` 可以装一份手牌，也可以为空，和 Haskell 的 `Maybe` 很像。解析失败时返回 `nullopt`，成功时直接返回 `hand`。

```cpp
auto result = parseHand(input);
if (!result) {
    cout << "手牌格式错误\n";
    return 2;
}
TileCount tiles = *result;
```

`optional` 重载了 `operator*`。先检查是否有值，`*result` 才能安全地访问内部对象。这里的 `TileCount tiles` 会复制它。随后 `isValidHand` 再检查是否共 14 张、每种最多 4 张。

`main` 返回的整数是退出状态。比如 0 表示程序成功完成，2 是本项目约定的手牌格式错误。第一版 `canWin` 返回的 `bool` 则回答手牌能否胡牌。两种返回值表达的是不同问题。

<a name="reference"></a>

## 1.3　递归时，什么时候传值，什么时候传引用？

[枚举将牌](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L363-L373) ｜ [判胡 DFS](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L337-L361) ｜ [七对检查](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L375-L383)

我现在先看函数是否要改动调用者的对象，再看是否需要一份副本。

| 参数 | 项目里的例子 | 为什么这么写 |
| --- | --- | --- |
| `TileCount tiles` | `isStandardWin` | 传入手牌变量时复制一份，函数可以在副本上拿走将牌 |
| `TileCount& tiles` | `dfs` | 各层递归共用手牌，拆完一组后要恢复 |
| `const TileCount& tiles` | `isSevenPairs` | 直接读原手牌，编译器禁止通过这个参数修改它 |
| `int missingSuit` | `canWin` | 一个花色编号很小，直接传值 |

一个容易混淆的点是 `int a[27]` 写在函数形参里会被调整为 `int* a`。而 `TileCount tiles` 保留数组的长度和按值复制的语义。

**指针可以改指向，引用绑定后给它赋值会修改原对象。** 我用这几行区分两者。

```cpp
int a = 18, b = 30;
int* p = &a;
int& r = a;
p = &b;
r = b;
b = 100;
```

最后 `a` 和 `r` 都是 30，`b` 和 `*p` 都是 100。`r = b` 做的是赋值，`r` 仍然引用 `a`。

<a name="win"></a>

## 1.4　定缺、七对和普通胡按什么顺序检查？

[第一版判胡入口](https://github.com/danielwangxiye-code/sichuan-mahjong-ai/blob/2ae12fc3d5dfe710c3a6e33e92a5cb2bbb65a306/win/main.cpp#L387-L389) 先检查定缺。若手里还有要打掉的花色，`&&` 的短路求值会直接结束判断。定缺清空后，只要七对和普通胡任一成立就能胡。

**七对**只要检查 14 张牌的各个计数是否都是偶数。按本项目规则，四张相同的牌可以算两对。比如 `11224455w778899t`，定缺筒，直接满足七对。

**普通胡**先枚举能作将牌的对子，再用深度优先搜索（DFS）拆完剩下的牌。以开头的手牌为例。

| 试作将牌 | 剩余万子 | 结果 |
| --- | --- | --- |
| `11万` | `123499万` | 拆掉 `123万`，还剩 `499万`，这条路失败 |
| `99万` | `111234万` | 拆成 `111万 + 234万`，筒子也能拆完 |

我最开始把拆牌逻辑写进了跳过空位的 `while` 循环。只要第一种牌有剩余，循环一次都不会执行。修正后，循环只负责找牌，找到再尝试拆刻子或顺子。

```cpp
while (index < TILE_TYPES && tiles[index] == 0) {
    ++index;
}
```

先检查下标，搜索到末尾时就不会读取 `tiles[27]`。每层找到的都是最小的剩余牌。如果它是五万，一到四万已经全部用完，顺子只需要尝试五六七万。

还有一条回溯规则。**递归结束后先还牌，再决定是否返回。** 我曾在拆刻子后又减了三张，原本的 3 张就变成了 −3 张。现在把递归结果先存起来。

```cpp
tiles[index] -= 3;
const bool result = dfs(tiles);
tiles[index] += 3;
if (result) return true;
```

<a name="cases"></a>

## 这一步还要检查的输入

| 输入 | 当前问题 | 检查目标 |
| --- | --- | --- |
| `11123499ww123789p 1` | 连续两个花色标记也能通过 | 每个花色标记前都要有数字 |
| `11123499w123789p 1abc` | 整数读取接受了开头的 1 | 检查完整的定缺输入，并处理读取失败 |

**下一步**　把刚刚摸到的四万拿走，再从 27 种牌中逐一尝试能摸到的牌，看看还有哪些牌能胡。

[学习目录](../learning.md) · [第 2 步 · 听牌 →](02-waits.md)
