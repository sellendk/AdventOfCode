#include <bits/stdc++.h>
#include <thread>
// #ifdef LOCAL
// #include <cpinc/debug.h>
// #else
// #define debug(...)
// #define debugv(...)
// #endif

// https://adventofcode.com/2026/day/3
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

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

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::string> grid;
    std::vector<std::vector<bool>> vis;
    
    while(std::getline(std::cin, s)) {
        grid.push_back(s);
    }

    int n = grid.size();
    int m = grid[0].size();

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(grid[i][j] == '#') {

                for(int l = 1; l < n + m; ++l) {

                    for(int y = 0; y < l; ++y) {
                        int x = l - y;

                        int tr_x = j + x, tr_y = i + y;
                        int br_x = tr_x - y, br_y = tr_y + x;
                        int bl_x = br_x - x, bl_y = br_y - y;
                        int tl_x = bl_x + y, tl_y = bl_y - x;
                        if(tl_x != j || tl_y != i) std::cout << i << ' ' << j << ' ' << tl_x << ' ' << tl_y << ' ' << "MAYDAY!\n";

                        // std::cout << i << ' ' << j << '\n';
                        // std::cout << l << '\n';
                        // std::cout << tr_y << ' ' << tr_x << '\n';
                        // std::cout << br_y << ' ' << br_x << '\n';
                        // std::cout << bl_y << ' ' << bl_x << '\n';
                        // std::cout << "-------------------------\n";

                        if( tr_x < 0 || tr_x >= m || tr_y < 0 || tr_y >= n || grid[tr_y][tr_x] != '#' ) continue;
                        if( br_x < 0 || br_x >= m || br_y < 0 || br_y >= n || grid[br_y][br_x] != '#' ) continue;
                        if( bl_x < 0 || bl_x >= m || bl_y < 0 || bl_y >= n || grid[bl_y][bl_x] != '#' ) continue;

                        ++ans;

                        //std::cout << i << ' ' << j << ' ' << l << ' ' << y << '\n';

                    }

                }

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