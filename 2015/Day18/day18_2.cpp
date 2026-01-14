#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/18
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

void printGrid(const std::vector<std::string>& grid) {
    int n = grid.size();
    for(int i = 0; i < n; ++i) debug(grid[i]);
    debug("-----");
}

char determineState(
    int y,
    int x,
    int n,
    int m,
    const std::vector<std::string>& tmp
) {
    if(
        (y == 0     && x == 0)      ||
        (y == 0     && x == m - 10) ||
        (y == n - 1 && x == 0)      ||
        (y == n - 1 && x == m - 10)
    ) return '#';

    int on = 0;

    for(int i = std::max(0, y - 1); i <= std::min(n - 1, y + 1); ++i) {
        for(int j = std::max(0, x - 1); j <= std::min(m - 1, x + 1); ++j) {
            if(tmp[i][j] == '#') ++on;
        }
    }


    if(tmp[y][x] == '#') return 3 <= on && on <= 4 ? '#' : '.';
    return on == 3 ? '#' : '.';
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
    int m = grid[0].size();

    grid[0][0] = grid[0][m - 1] = grid[n - 1][0] = grid[n - 1][m - 1] = '#';

    for(int k = 0; k < 100; ++k) {
        auto tmp = grid;

        for(int i = 0; i < n; ++i) {
            for(int j = 0; j < m; ++j) {
                grid[i][j] = determineState(i, j, n, m, tmp);
            }
        }

        //printGrid(grid);
    }

    for(int i = 0; i < n; ++i) {
        ans += std::count(grid[i].begin(), grid[i].end(), '#');
        //debug(grid[i]);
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