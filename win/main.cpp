#include <algorithm>
#include <array>
#include <iostream>
#include <string>
#include <vector>

using namespace std;
constexpr int TILE_TYPES = 27;
const array<string, 3> suits = {"万", "条", "筒"};
using TileCount = array<int, TILE_TYPES>;

struct DiscardOption {
    int discard;
    vector<int> winningTiles;
    int remainingCount;
};


bool dfs(TileCount& tiles) {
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

bool isStandardWin(TileCount tiles) {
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

bool isSevenPairs(const TileCount& tiles) {
    int index = 0, num = 0;
    while (index < TILE_TYPES) {
        if (tiles[index] % 2 != 0) return false;
        num += tiles[index];
        index++;
    }
    return num == 14;
}

bool isMissingSuitClear(const TileCount& tiles, int missingSuit) {
    const int First = missingSuit * 9;
    int index = First;
    while (index < First + 9 && tiles[index] == 0)
        index++;
    index -= First;
    return index >= 9;
}

bool canWin(const TileCount& tiles, int missingSuit) {
    return isMissingSuitClear(tiles, missingSuit) && (isSevenPairs(tiles) || isStandardWin(tiles));
}

vector<int> getWinningTiles(TileCount tiles, int missingSuit) {
    vector<int> result;
    for (int i = 0; i < TILE_TYPES; i++) {
        if (tiles[i] != 4) {
            tiles[i]++;
            if (canWin(tiles, missingSuit)) result.push_back(i);
            tiles[i]--;
        }
    }
    return result;
}

int countWinningTiles(const TileCount& tiles, const vector<int>& winningTiles) {
    int sum = 0;
    for (int index : winningTiles) {
        sum += 4 - tiles[index];
    }
    return sum;
}

vector<DiscardOption> getDiscardOptions(TileCount tiles, int missingSuit) {
    vector<DiscardOption> options;
    const bool cleared = isMissingSuitClear(tiles, missingSuit);
    for (int i = 0; i < TILE_TYPES; i++) {
        if (!cleared && i / 9 != missingSuit || tiles[i] == 0) continue;
        tiles[i]--;
        auto winningTiles = getWinningTiles(tiles, missingSuit);
        tiles[i]++;
        options.push_back({i, winningTiles, countWinningTiles(tiles, winningTiles)});
    }
    return options;
}

bool compare(const DiscardOption& a, const DiscardOption& b) {
    if (a.remainingCount != b.remainingCount) return a.remainingCount > b.remainingCount;
    if (a.winningTiles.size() != b.winningTiles.size()) return a.winningTiles.size() > b.winningTiles.size();
    return a.discard < b.discard;
}

void sortOptions(vector<DiscardOption>& options) {
    sort(options.begin(), options.end(), compare);
}

string tileToString(int index){
    return to_string(index % 9 + 1) + suits[index / 9];
}

int main() {
    TileCount tiles{};

    return 0;
}