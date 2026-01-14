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

    for(int i = 1; i < n - 1; ++i) {
        for(int j = 1; j < m - 1; ++j) {
            if(!vis[i][j]) continue;

            long long l = 0, r = 0, u = 0, d = 0;

            // look left
            for(int k = j - 1; k >= 0; --k) {
                if(grid[i][k] < grid[i][j]) ++l;
                else { ++l; break; }
            }

            // look right
            for(int k = j + 1; k < m; ++k) {
                if(grid[i][k] < grid[i][j]) ++r;
                else { ++r; break; }
            }

            // look up
            for(int k = i - 1; k >= 0; --k) {
                if(grid[k][j] < grid[i][j]) ++u;
                else { ++u; break; }
            }

            // look down
            for(int k = i + 1; k < n; ++k) {
                if(grid[k][j] < grid[i][j]) ++d;
                else { ++d; break; }
            }

            l = std::max(1LL, l);
            r = std::max(1LL, r);
            u = std::max(1LL, u);
            d = std::max(1LL, d);
            long long scenic_score = l * r * u * d;
            debug(i, j, l, r, u, d, scenic_score);

            ans = std::max(ans, scenic_score);
        }
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}