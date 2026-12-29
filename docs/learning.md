# 从竞赛代码到川麻弃牌分析器

[项目首页](../README.md) · [English](learning.en.md) · [对照源码](../win/main.cpp)

第一次写判胡时，我只需要回答“这手牌能胡吗？”后来想让程序推荐打哪张，才发现即使两个方案都不能马上听牌，也可能有很大差别。这篇笔记记录我在改程序时遇到的几个问题。

**按问题查找**　[手牌数组](#hand) · [传参和指针](#reference) · [输入解析](#parse) · [向听数 DFS](#search) · [有效进张](#discard) · [排序和输出](#sort) · [编译](#build) · [待修样例](#cases)

<a name="hand"></a>

## 1. 为什么 `1123w` 应该存成 `{2, 1, 1, 0, ...}`？

[手牌类型与出牌方案](../win/main.cpp#L9-L21) ｜ [解析手牌](../win/main.cpp#L148-L167)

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

<a name="reference"></a>

## 2. 什么时候传值，什么时候加 `&`？

[枚举将牌](../win/main.cpp#L49-L59) ｜ [判胡 DFS](../win/main.cpp#L23-L47) ｜ [七对检查](../win/main.cpp#L61-L69)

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

<a name="parse"></a>

## 3. 读到第一个数字时还不知道花色，怎么办？

[parseHand](../win/main.cpp#L148-L167) ｜ [main 中的校验](../win/main.cpp#L258-L286)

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

`main` 返回的整数是退出状态。比如 0 表示程序成功完成，2 是本项目约定的手牌格式错误。`canWin` 返回的 `bool` 则回答手牌能否胡牌。两种返回值表达的是不同问题。

<a name="search"></a>

## 4. 判胡和算向听数，为什么都能用 DFS？

[普通判胡](../win/main.cpp#L23-L59) ｜ [七对与普通向听数](../win/main.cpp#L178-L244)

判胡只要找到一条能拆完的路径。向听数搜索要比较各种拆法，所以每层记录最小值，最后 `return minimum;`。我曾经只更新了局部变量，忘记把结果返回给上一层，编译器的 `-Wreturn-type` 抓住了这个错误。

每层都找**剩余的第一张牌**。如果它是五万，前面的一到四万都已经用光，顺子只需要尝试五六七万。找牌时还有个边界细节。

```cpp
while (index < TILE_TYPES && tiles[index] == 0) {
    ++index;
}
```

`&&` 从左到右短路求值。先检查下标，才能保证搜索到末尾时不会读取 `tiles[27]`。

普通向听数的搜索有七种分支。刻子、顺子各记一个面子。对子、相邻的两张牌、隔一张的两张牌可以记作搭子。另外还可以选一对作将，或者把当前牌当孤张跳过。每个分支都要拿牌、递归、恢复。

| 这次拆分的状态 | 如何处理 |
| --- | --- |
| `meld + taatsu > 4` 或 `pair > 1` | 超出牌型所需，返回 100，让取最小值时排除这条路径 |
| `meld + taatsu == 4` | 继续搜索，剩下的牌里可能还有将牌 |
| 牌已拆完 | 用 `8 - 2 * meld - taatsu - pair` 评价这次拆分 |

这里的 `pair` 只记录是否已选将牌。按本项目规则，四张同牌在七对中能算两对，七对向听数用 `6 - sum(count / 2)`。最后取两种牌型的较小值。这个基础算法还有[定缺和牌数上限的边界问题](#cases)。

**漏一个分支就会改变结论。** 试着拆 `123456789w1377t`。三组万子顺子和一对七条以外还剩一条、三条。漏掉嵌张搭子时算出一向听，补上后得到零向听，正好听二条。

<a name="discard"></a>

## 5. 算向听数用 13 张，算余量为什么用 14 张？

[生成弃牌方案](../win/main.cpp#L96-L117) ｜ [枚举有效进张](../win/main.cpp#L246-L256)

```cpp
tiles[i]--;
auto shanten = calculateShanten(tiles);
auto effectiveTiles = getEffectiveTiles(tiles, missingSuit, shanten);
tiles[i]++;
```

先把一种牌打出去，得到该方案的 13 张手牌。枚举可以摸入的牌，比较摸入前后的向听数。只有向听数降低才算有效。把刚算好的 `shanten` 传进去，也省下了一次重复的 DFS。

我曾经先恢复手牌再计算向听数，结果所有方案都在评估同一副 14 张牌。另一方面，计算余量恰好要用恢复后的手牌，因为刚打出的那张也不能再摸到。

拿两张二条为例。打一张后手里还剩一张，桌面上刚打出一张。只看手里会得到 `4 - 1 = 3`，把已打出的也扣掉才是 `4 - 2 = 2`。原来的 `countWinningTiles` 因而也能用于未听牌的方案，现在叫 `countRemainingTiles`。

<a name="sort"></a>

## 6. 怎样给所有弃牌方案排序并排成表格？

[比较函数和输出](../win/main.cpp#L119-L146)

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

## 7. 编译通过了，为什么编辑器还有红线？

[根目录 Makefile](../Makefile) 把任务交给 [win/Makefile](../win/Makefile)。`make` 编译，`make run` 编译并运行。程序在 `cin` 等待输入时会停下来，所以后来给手牌和定缺都加了提示。

- **声明顺序**　`getDiscardOptions` 调用后面才定义的函数。在文件前面写[前向声明](../win/main.cpp#L20-L21)，编译器就能先检查参数和返回类型。
- **编译器与编辑器**　有一次 Clang 编译通过，VS Code 却不认识 `optional` 和 `nullopt`。Makefile 已用 `-std=c++20`，把本地 C/C++ 扩展的 `C_Cpp.default.cppStandard` 也设成 `c++20` 后，三处红线消失了。
- **检查警告**　我用 `make -B` 强制重编。`-Wall -Wextra` 帮我发现了未使用的变量、漏写的返回值，以及混用 `&&` 和 `||` 时容易看错的筛选条件。

<a name="cases"></a>

## 8. 留给下一版的回归样例

这些都是当前版本能复现的问题。每组输入的两部分分别是手牌和定缺编号。

| 输入 | 现在的表现 | 下次要验证的行为 |
| --- | --- | --- |
| `123456789w22345t 1` | 打任意一张条后显示零向听 | 还剩四张条必须打掉。算向听数时不能把它们当作可保留的组合 |
| `1111w123456789t9p 2` | 打九筒后显示零向听，却没有可胡的牌 | 四张一万已全在手里，不能等第五张一万 |
| `11112223w134789t 2` | 打一万后，列表里仍有一万 | 要把刚打出的牌计入已知牌，余量为零的牌也要从种类统计中排除 |
| `11123499ww123789p 1` | 连续两个花色标记也能通过 | 每个花色标记前都应有数字 |
| `11123499w123789p 1abc` | 整数读取接受了开头的 1 | 检查完整的定缺输入，并处理读取失败 |

一个有用的交叉检查是，在定缺已清的 13 张牌上，若声称已听牌，就用 `getWinningTiles` 枚举合法的下一张，看看能否真的让 `canWin` 成立。这样既能复用原来的判胡逻辑，也能发现向听数公式忽略的牌数限制。
