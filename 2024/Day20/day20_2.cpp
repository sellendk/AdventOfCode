#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/20
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int si = 0, sj = 0;
int ei = 0, ej = 0;

void dfs(
    int i, 
    int j, 
    long long cnt, 
    std::vector<std::vector<long long>>& memo,
    std::vector<std::string>& grid,
    int n
) {
    if(grid[i][j] == '#') return;

    memo[i][j] = std::min(memo[i][j], cnt);

    if(i == ei && j == ej) return;


    grid[i][j] = '#';

    if(i - 1 >= 0) dfs(i - 1, j, cnt + 1, memo, grid, n);
    if(j + 1  < n) dfs(i, j + 1, cnt + 1, memo, grid, n);
    if(i + 1  < n) dfs(i + 1, j, cnt + 1, memo, grid, n);
    if(j - 1 >= 0) dfs(i, j - 1, cnt + 1, memo, grid, n);

    grid[i][j] = '.';
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    std::string s;
    std::vector<std::string> grid;
    while(std::getline(std::cin, s)) {
        grid.push_back(s);
    }

    int n = grid.size();

    long long mx = LLONG_MAX;

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) {
            if(grid[i][j] == 'S') {
                grid[i][j] = '.';
                si = i, sj = j;
            }

            if(grid[i][j] == 'E') {
                grid[i][j] = '.';
                ei = i, ej = j;
            }
        }
    }

    std::vector<std::vector<long long>> memo(n, std::vector<long long>(n, LLONG_MAX));
    dfs(si, sj, 0, memo, grid, n);

    int cheat = 20;

    for(int i = 1; i < n; ++i) {

        for(int j = 1; j < n; ++j) {
            
            if(grid[i][j] == '.') {

                for(int x = std::max(-j, -cheat); x <= cheat; ++x) {
                    if(j + x >= n) break;

                    for(int y = std::max(-i, -cheat); y <= cheat; ++y) {
                        if(i + y >= n) break;

                        if(grid[i + y][j + x] == '#') continue;

                        int d = std::abs(x) + std::abs(y);

                        if(d <= cheat) {
                            int ps = memo[i][j] + d + memo[ei][ej] - memo[i + y][j + x];
                            if(memo[ei][ej] - ps >= 100LL) {  
                                ++ans;
                            }
                        }

                    }

                }

            }

        }

    }

    debug(memo[ei][ej]);


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}