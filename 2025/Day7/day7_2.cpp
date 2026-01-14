#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2025/day/7
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::string> grid;
    
    while(std::getline(std::cin, s)) {
        grid.push_back(s);
    }
    
    int n = grid.size();
    int m = grid[0].size();
    std::vector<std::vector<long long>> dp(n, std::vector<long long>(m));
    
    for(int j = 0; j < m; ++j) {
        if(grid[0][j] == 'S') {
            dp[1][j] = 1;
            grid[1][j] = '|';
            break;
        }
    }

    for(int i = 2; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(grid[i][j] == '^') {
                if(grid[i - 1][j] == '|') {
                    grid[i][j - 1] = '|';
                    grid[i][j + 1] = '|';
                    
                    dp[i][j - 1] += dp[i - 1][j];
                    dp[i][j + 1] += dp[i - 1][j];
                }
            } else {
                if(grid[i - 1][j] == '|') {
                    grid[i][j] = '|';
                    dp[i][j] += dp[i - 1][j];
                }
            }
        }
    }

    //for(int i = 0; i < n; ++i) debug(grid[i]);
    //for(int i = 0; i < n; ++i) debug(dp[i]);
    ans = std::accumulate(dp[n - 1].begin(), dp[n - 1].end(), 0LL);
    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}