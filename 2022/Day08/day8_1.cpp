#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/8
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

    const int n = grid.size();
    const int m = grid[0].size();

    std::vector<std::vector<int>> vis(n, std::vector<int>(m));

    for(int i = 0; i < n; ++i) vis[i][0] = vis[i][m - 1] = 1;
    for(int j = 0; j < m; ++j) vis[0][j] = vis[n - 1][j] = 1;

    for(int i = 1; i < n - 1; ++i) {
        // left to right
        int j = 0, mn = grid[i][0];
        while(++j < m) {
            if(mn < grid[i][j]) vis[i][j] = 1;
            mn = std::max(mn, (int)grid[i][j]);
        }

        // right to left
        j = m - 1, mn = grid[i][m - 1];
        while(--j >= 0) {
            if(mn < grid[i][j]) vis[i][j] = 1;
            mn = std::max(mn, (int)grid[i][j]);
        }
    }

    for(int j = 1; j < m - 1; ++j) {
        // top to bottom
        int i = 0, mn = grid[0][j];
        while(++i < n) {
            if(mn < grid[i][j]) vis[i][j] = 1;
            mn = std::max(mn, (int)grid[i][j]);
        }

        // bottom to top
        i = n - 1, mn = grid[n - 1][j];
        while(--i >= 0) {
            if(mn < grid[i][j]) vis[i][j] = 1;
            mn = std::max(mn, (int)grid[i][j]);
        }
    }

    for(int i = 0; i < n; ++i) {
        debug(vis[i]);
        ans += std::accumulate(vis[i].begin(), vis[i].end(), 0LL);
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}