#include <bits/stdc++.h>
#include <thread>
// #ifdef LOCAL
// #include <cpinc/debug.h>
// #else
// #define debug(...)
// #define debugv(...)
// #endif

// https://adventofcode.com/2026/day/9
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

std::unordered_map<char, int> charToNum;
std::unordered_map<int, char> numToChar;
std::array<int, 13> cost = {};

constexpr inline long long binom(long long n, long long k) noexcept
{
    return
      (        k> n  )? 0 :          // out of range
      (k==0 || k==n  )? 1 :          // edge
      (k==1 || k==n-1)? n :          // first
      (     k+k < n  )?              // recursive:
      (binom(n-1,k-1) * n)/k :       //  path to k=1   is faster
      (binom(n-1,k) * n)/(n-k);      //  path to k=n-1 is faster
}

std::vector<std::string> stripAndSplit(const std::string& str, char delimiter) {
    std::vector<std::string> result;
    std::stringstream ss(str);
    std::string token;

    while (std::getline(ss, token, delimiter)) {
        while(!token.empty() && token.back() == ' ') token.pop_back();
        while(!token.empty() && token[0] == ' ') token = token.substr(1, token.length());
        result.push_back(token);
    }

    return result;
}

bool isForcedTile(int t) {
    return std::popcount((size_t)t) == 2;
}

bool isInvalidTile(int t) {
    return std::popcount((size_t)t) > 2;
}

bool isOpenInDirectionD(char g, int d, bool forced = false) {
    if(forced && g == '.') return false;
    int tile = charToNum[g];
    return tile & d;
}

std::pair<int, int> getTile(
    int i,
    int j,
    const std::vector<std::string>& grid,
    int n,
    int m
) {
    int forced = 0;
    forced |= i > 0     && isOpenInDirectionD(grid[i - 1][j], 4, true) ? 1 : 0;
    forced |= j + 1 < m && isOpenInDirectionD(grid[i][j + 1], 8, true) ? 2 : 0;
    forced |= i + 1 < n && isOpenInDirectionD(grid[i + 1][j], 1, true) ? 4 : 0;
    forced |= j > 0     && isOpenInDirectionD(grid[i][j - 1], 2, true) ? 8 : 0;

    int unforced = 0;
    unforced |= i > 0     && isOpenInDirectionD(grid[i - 1][j], 4) ? 1 : 0;
    unforced |= j + 1 < m && isOpenInDirectionD(grid[i][j + 1], 8) ? 2 : 0;
    unforced |= i + 1 < n && isOpenInDirectionD(grid[i + 1][j], 1) ? 4 : 0;
    unforced |= j > 0     && isOpenInDirectionD(grid[i][j - 1], 2) ? 8 : 0;


    return { forced, unforced };
}


void print(const std::vector<std::string>& grid) {
    int n = grid.size();

    for(int i = 0; i < n; ++i) {
        std::cout << grid[i] << '\n';
    }

    std::cout << "END ----------- END\n";
}

void isSingleLoop(
    int i, 
    int j, 
    std::vector<std::vector<bool>>& vis,
    const std::vector<std::string>& grid,
    int n,
    int m
) {
    if(i >= n || j >= m || i < 0 || j < 0) std::cout << "YOINK\n";
    int tile = charToNum[grid[i][j]];

    // go top?
    if((tile & 1) && i > 0 && !vis[i - 1][j]) {
        vis[i - 1][j] = true;
        isSingleLoop(i - 1, j, vis, grid, n, m);
    }

    // go right?
    if((tile & 2) && j + 1 < m && !vis[i][j + 1]) {
        vis[i][j + 1] = true;
        isSingleLoop(i, j + 1, vis, grid, n, m);
    }

    // go bottom?
    if((tile & 4) && i + 1 < n && !vis[i + 1][j]) {
        vis[i + 1][j] = true;
        isSingleLoop(i + 1, j, vis, grid, n, m);
    }

    // go left?
    if((tile & 8) && j > 0 && !vis[i][j - 1]) {
        vis[i][j - 1] = true;
        isSingleLoop(i, j - 1, vis, grid, n, m);
    }
}

bool dfs(
    int i,
    int j,
    std::vector<std::string>& grid,
    int cnt,
    int n,
    int m
) {
    if(cnt == 0) {
        std::vector<std::vector<bool>> vis(n, std::vector<bool>(m));
        vis[0][0] = true;
        isSingleLoop(0, 0, vis, grid, n, m);

        int c = 0;
        for(int k = 0; k < n; ++k) {
            c += std::count(grid[k].begin(), grid[k].end(), '#');
            c += std::count(vis[k].begin(), vis[k].end(), true);
        }

        if(c == n * m) {
            print(grid);
            return true;
        }

        return false;
    }

    if(i >= n || j >= m || i < 0 || j < 0) std::cout << "YOINK\n";
    if(i == n) return false;

    int ni = j + 1 == m ? i + 1 : i;
    int nj = (j + 1) % m;

    if(grid[i][j] != '.') return dfs(ni, nj, grid, cnt, n, m);
    
    auto [forced, unforced] = getTile(i, j, grid, n, m);
    if(isInvalidTile(forced)) return false;

    if(isForcedTile(forced)) {
        grid[i][j] = numToChar[forced];
        if(dfs(ni, nj, grid, cnt - 1, n, m)) return true;
        grid[i][j] = '.';
        return false;
    }
    
    for(auto t : { 3, 5, 9, 6, 10, 12 }) {
        if((forced & t) == forced && (unforced & t) == t) {
            grid[i][j] = numToChar[t];
            if(dfs(ni, nj, grid, cnt - 1, n, m)) return true;
            grid[i][j] = '.';
        }
    }


    return false;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    // t - 1
    // r - 2
    // b - 4
    // l - 8

    charToNum['#'] = 0;
    charToNum['L'] = 3;
    charToNum['|'] = 5;
    charToNum['J'] = 9;
    charToNum['F'] = 6;
    charToNum['-'] = 10;
    charToNum['7'] = 12;
    charToNum['.'] = 15;

    numToChar[0] = '#';
    numToChar[3] = 'L';
    numToChar[5] = '|';
    numToChar[9] = 'J';
    numToChar[6] = 'F';
    numToChar[10] = '-';
    numToChar[12] = '7';
    numToChar[15] = '.';

    // |, - F, 7, L, J
    cost[charToNum['L']] = 11; // L: t - r
    cost[charToNum['|']] =  2; // |: t - b
    cost[charToNum['J']] = 13; // J: t - l
    cost[charToNum['F']] =  5; // F: r - b
    cost[charToNum['-']] =  3; // -: r - l
    cost[charToNum['7']] =  7; // 7: b - l

    long long ans = 0;
    std::string s;
    std::vector<std::string> grid;
    int cnt = 0;

    while(std::getline(std::cin, s)) {
        grid.push_back(s);
        cnt += std::count(s.begin(), s.end(), '.');
    }

    int n = grid.size();
    int m = grid[0].size();

    if(dfs(0, 0, grid, cnt, n, m)) std::cout << "FOUND IT\n";

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(grid[i][j] != '#' && grid[i][j] != '.') {
                int base = cost[charToNum[grid[i][j]]];
                ans += base * (1 + i + j * 1000);
            }
        }
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}