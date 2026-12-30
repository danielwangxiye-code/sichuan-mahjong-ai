#include <algorithm>
#include <array>
#include <iostream>
#include <string>
#include <vector>
#include <optional>
#include <format>

using namespace std;
constexpr int TILE_TYPES = 27;
const array<string, 3> suits = {"万", "条", "筒"};
using TileCount = array<int, TILE_TYPES>;

struct GameState {
    TileCount visibleTiles{};
    // 以后还可以添加牌墙、当前玩家等信息
};

struct DiscardOption { //听牌信息结构体
    int discard;
    int shanten;
    vector<int> effectiveTiles;
    int remainingCount;
};
int calculateShanten(TileCount tiles, int missingSuit, const TileCount& visibleTiles);
int DPsevenPairsShanten(const TileCount& tiles, int missingSuit, const TileCount& visibleTiles);
vector<int> getEffectiveTiles(TileCount tiles, const int missingSuit, const int shanten, const TileCount& visibleTiles);
bool canDiscardToTenpai(TileCount tiles, int missingSuit, TileCount visibleTiles);

bool dfs(TileCount& tiles) { //刻字顺子搜索
    int index = 0;
    while (index < TILE_TYPES && tiles[index] == 0){
        index++;
    }
    if (index == TILE_TYPES) return true;
    if (tiles[index] >= 3){
        tiles[index] -= 3;
        const bool result = dfs(tiles);
        tiles[index] += 3;
        if(result) return true;
    }
    int num = index % 9;
    if (num < 7 && tiles[index + 1] != 0 && tiles[index + 2] != 0) {
        tiles[index]--;
        tiles[index + 1]--;
        tiles[index + 2]--;
        const bool result = dfs(tiles);
        tiles[index]++;
        tiles[index + 1]++;
        tiles[index + 2]++;
        if(result) return true;
    }
    return false;
}

bool isStandardWin(TileCount tiles) { //判断牌型是否符合标准
    for (int i = 0; i < TILE_TYPES; i++){
        if(tiles[i] >= 2){
            tiles[i] -= 2;
            bool result = dfs(tiles);
            tiles[i] += 2;
            if (result) return true;
        }
    }
    return false;
}

bool isSevenPairs(const TileCount& tiles) { //是否为7对
    int index = 0, num = 0;
    while (index < TILE_TYPES) {
        if (tiles[index] % 2 != 0) return false;
        num += tiles[index];
        index++;
    }
    return num == 14;
}

bool isMissingSuitClear(const TileCount& tiles, int missingSuit) { //缺牌是否打完
    const int First = missingSuit * 9;
    int index = First;
    while (index < First + 9 && tiles[index] == 0)
        index++;
    index -= First;
    return index >= 9;
}

bool canWin(const TileCount& tiles, int missingSuit) { //能否胡或自摸
    return isMissingSuitClear(tiles, missingSuit) && (isSevenPairs(tiles) || isStandardWin(tiles));
}

vector<int> getWinningTiles(TileCount tiles, int missingSuit, const TileCount& visibleTiles) { //可胡牌种类
    vector<int> result;
    for (int i = 0; i < TILE_TYPES; i++) {
        if (tiles[i] + visibleTiles[i] < 4) {
            tiles[i]++;
            if (canWin(tiles, missingSuit)) result.push_back(i);
            tiles[i]--;
        }
    }
    return result;
}

int countRemainingTiles(const TileCount& tiles, const vector<int>& remainingTiles, const TileCount& visibleTiles) { //剩余有效入张
    int sum = 0;
    for (int index : remainingTiles) {
        sum += 4 - tiles[index] - visibleTiles[index];
    }
    return sum;
}

vector<DiscardOption> getDiscardOptions(TileCount tiles, int missingSuit, TileCount visibleTiles) { //打出一张牌对应的听牌信息
    vector<DiscardOption> options;
    const bool cleared = isMissingSuitClear(tiles, missingSuit);
    for (int i = 0; i < TILE_TYPES; i++) {
        if (tiles[i] == 0) continue;
        if (!cleared && i / 9 != missingSuit) continue;
        tiles[i]--;
        visibleTiles[i]++;
        auto shanten = calculateShanten(tiles, missingSuit, visibleTiles);
        auto effectiveTiles = getEffectiveTiles(tiles, missingSuit, shanten, visibleTiles);
        tiles[i]++;
        visibleTiles[i]--;
        options.push_back({i, shanten, effectiveTiles, countRemainingTiles(tiles, effectiveTiles, visibleTiles)});
    }
    return options;
}

bool compare(const DiscardOption& a, const DiscardOption& b) { //两张出牌大小比较依据
    if (a.shanten != b.shanten) return a.shanten < b.shanten;
    if (a.remainingCount != b.remainingCount) return a.remainingCount > b.remainingCount;
    if (a.effectiveTiles.size() != b.effectiveTiles.size()) return a.effectiveTiles.size() > b.effectiveTiles.size();
    return a.discard < b.discard;
}

void sortOptions(vector<DiscardOption>& options) { //排序手牌
    sort(options.begin(), options.end(), compare);
}

string tileToString(int index){ //tile转具体汉子牌张
    return to_string(index % 9 + 1) + suits[index / 9];
}

void printOptions(const vector<DiscardOption>& options) { //打印有效出牌信息
    cout << format("{:<8}{:^8}{:^10}  {}\n", "弃牌", "向听数", "剩余张数", "有效进张");
    for (const auto& option : options) {
        cout << format("{:<8}{:^8}{:>10}  ",
               tileToString(option.discard),
               option.shanten,
               option.remainingCount);
        for (int tile : option.effectiveTiles) {
            cout << tileToString(tile) << " ";
        }
        cout << "\n";
    }
}

optional<TileCount> parseHand(const string& input) { //解析手牌in tiles
    TileCount hand{};
    int type = -1;
    for (int i = input.size() - 1; i >= 0; i--) {
        if (input[i] == 'w' || input[i] == 't' || input[i] == 'p') {
            type = 2;
            if (input[i] == 'w')
                type = 0;
            if (input[i] == 't')
                type = 1;
            continue;
        }
        if (type == -1)
            return nullopt;
        if (input[i] < '1' || input[i] > '9')
            return nullopt;
        hand[type * 9 + input[i] - '1']++;
    }
    return hand;
}

bool isValidHand(const TileCount& tiles) { //手牌是否有效
    int sum = 0;
    for (auto tile : tiles) {
        sum += tile;
        if (tile < 0 || tile > 4) return false;
    }
    return sum == 14;
}

int sevenPairsShanten(const TileCount& tiles) { // 7对向听数判断
    int count = 0;
    for (auto tile : tiles) {
        count += tile / 2;
    }
    return 6 - count;
}

int shantenDFS(TileCount& tiles, int meld, int taatsu, int pair) {
    if (meld + taatsu > 4 || pair > 1) return 100;
    int index = 0, minimum = 100;
    for (index = 0; index < TILE_TYPES; index++) { //找到第一张牌
        if (tiles[index] != 0) {
            break;
        }
    }
    if (index == TILE_TYPES) { //递归终止条件
        return 8 - 2 * meld - taatsu - pair;
    }

    if (tiles[index] >= 3) { //找刻子三张一样的
        tiles[index] -= 3;
        minimum = min(shantenDFS(tiles, meld + 1, taatsu, pair), minimum);
        tiles[index] += 3;
    }
    int num = index % 9 + 1;
    //拆顺子
    if (num <= 7 && tiles[index + 1] != 0 && tiles[index + 2] != 0) {
        for (int i = index; i <= index + 2; i++) tiles[i]--;
        minimum = min(shantenDFS(tiles, meld + 1, taatsu, pair), minimum);
        for (int i = index; i <= index + 2; i++) tiles[i]++;
    }
    //拆搭子
    if (tiles[index] >= 2) {
        tiles[index] -= 2;
        minimum = min(shantenDFS(tiles, meld, taatsu + 1, pair), minimum);
        tiles[index] += 2;
    }
    if (num != 9 && tiles[index + 1] != 0) {
        tiles[index + 1]--;
        tiles[index]--;
        minimum = min(shantenDFS(tiles, meld, taatsu + 1, pair), minimum);
        tiles[index + 1]++;
        tiles[index]++;
    }
    if (num <= 7 && tiles[index + 2] != 0) {
        tiles[index]--;
        tiles[index + 2]--;
        minimum = min(shantenDFS(tiles, meld, taatsu + 1, pair), minimum);
        tiles[index]++;
        tiles[index + 2]++;
    }
    //拆对子
    if (tiles[index] >= 2) {
        tiles[index] -= 2;
        minimum = min(shantenDFS(tiles, meld, taatsu, pair + 1), minimum);
        tiles[index] += 2;
    }
    tiles[index]--;
    minimum = min(shantenDFS(tiles, meld, taatsu, pair), minimum);
    tiles[index]++;
    return minimum;
}

int calculateShanten(TileCount tiles, int missingSuit, const TileCount& visibleTiles) {
    int missingCount = 0, totalCount = 0;
    for (int i = 0; i < TILE_TYPES; i++) {
        totalCount += tiles[i];
        if (i / 9 == missingSuit) {
            missingCount += tiles[i];
            tiles[i] = 0;
        }
    }

    int shanten = min(DPsevenPairsShanten(tiles, missingSuit, visibleTiles), shantenDFS(tiles, 0, 0, 0));
    int lowerBound = (totalCount == 14) ? missingCount - 1 : missingCount;
    int result = max(shanten, lowerBound);

    if (totalCount - missingCount == 13 && result == 0 && getWinningTiles(tiles, missingSuit, visibleTiles).empty()) {
        return 1;
    }

    if (totalCount - missingCount == 14 && result == 0) {
        if (canDiscardToTenpai(tiles, missingSuit, visibleTiles)) return 0;
        return 1;
    }
    return result;
}

vector<int> getEffectiveTiles(TileCount tiles, const int missingSuit, const int shanten, const TileCount& visibleTiles) {
    vector<int> result;
    for (int i = 0; i < TILE_TYPES; i++) {
        if (i / 9 == missingSuit) continue;
        if (tiles[i] + visibleTiles[i] >= 4) continue;
        tiles[i]++;
        if (calculateShanten(tiles, missingSuit, visibleTiles) < shanten) result.push_back(i);
        tiles[i]--;
    }
    return result;
}

bool canDiscardToTenpai(TileCount tiles, int missingSuit, TileCount visibleTiles) {
    const bool cleared = isMissingSuitClear(tiles, missingSuit);
    for (int i = 0; i < TILE_TYPES; i++) {
        if (tiles[i] == 0) continue;
        if (!cleared && i / 9 != missingSuit) continue;
        tiles[i]--;
        visibleTiles[i]++;
        bool ready = !getWinningTiles(tiles, missingSuit, visibleTiles).empty();
        tiles[i]++;
        visibleTiles[i]--;
        if (ready) return true;
    }
    return false;
}

int DPsevenPairsShanten(const TileCount& tiles, int missingSuit, const TileCount& visibleTiles) {
    constexpr int INF = 100;
    int dp[TILE_TYPES + 1][8];
    for (auto& row : dp) {
        for (int& value : row) {
            value = INF;
        }
    }
    dp[0][0] = 0;
    for (int i = 1; i <= TILE_TYPES; i++) {
        int x = tiles[i - 1];
        for (int j = 0; j <= 7; j++) {
            for (int k = 0; k <= 2 && k <= j; k++) {
                if ((i - 1) / 9 == missingSuit && k > 0) continue;
                int need = max(0, 2 * k - x);
                if (need > 4 - x - visibleTiles[i - 1]) continue;
                dp[i][j] = min(dp[i][j], dp[i - 1][j - k] + need);
            }
        }
    }
    int draws = dp[TILE_TYPES][7];
    return draws == INF ? INF : draws - 1;
}

int main() {
    string input;
    int missingSuit;

    cout << "请输入手牌: ";
    cin >> input;
    cout << "请输入定缺花色 (0万 1条 2筒): ";
    cin >> missingSuit;

    if (missingSuit < 0 || missingSuit > 2) {
        cout << "定缺花色错误\n";
        return 1;
    }

    auto result = parseHand(input);
    if (!result) {
        cout << "手牌格式错误\n";
        return 2;
    }
    TileCount tiles = *result;
    TileCount visibleTiles{};

    if (!isValidHand(tiles)) {
        cout << "手牌数量错误\n";
        return 3;
    }

    if (canWin(tiles, missingSuit)) {
        cout << "可以胡牌\n";
        return 0;
    }

    auto options = getDiscardOptions(tiles, missingSuit, visibleTiles);

    sortOptions(options);
    printOptions(options);

    return 0;
}
