#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2025/day/9
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

// roughly 156000ms ~ 2.5min

long long getArea(
    long long x1, 
    long long y1,
    long long x2,
    long long y2
) {
    return (std::abs(x1 - x2) + 1LL) * (std::abs(y1 - y2) + 1LL);
}

void dfs(
    int i,
    int j,
    std::vector<std::vector<bool>>& grid
) {
    grid[i][j] = true;

    if(grid[i - 1][j] == false) dfs(i - 1, j, grid);
    if(grid[i + 1][j] == false) dfs(i + 1, j, grid);
    if(grid[i][j - 1] == false) dfs(i, j - 1, grid);
    if(grid[i][j + 1] == false) dfs(i, j + 1, grid);
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::pair<long long, long long>> tiles;

    long long mn_x = 0, mn_y = 0;
    long long mx_x = 0, mx_y = 0;

    while(std::getline(std::cin, s)) {
        auto pos = s.find(',');
        tiles.push_back({
            std::stoll(s.substr(0, pos)), 
            std::stoll(s.substr(pos + 1, std::string::npos))
        });

        mx_x = std::max(mx_x, tiles.back().first);
        mx_y = std::max(mx_y, tiles.back().second);
    }

    int n = tiles.size();

    // {mn_x, mx_x, y}
    std::vector<std::vector<long long>> horizontal;

    // {mn_y, mx_y, x}
    std::vector<std::vector<long long>> vertical;

    for(int i = 0; i < n; ++i) {
        auto [x1, y1] = tiles[i];
        auto [x2, y2] = tiles[(i + 1) % n];

        if(x1 == x2) vertical.push_back({std::min(y1, y2), std::max(y1, y2), x1});
        if(y1 == y2) {
            horizontal.push_back({
                std::min(x1, x2), 
                std::max(x1, x2), 
                y1,
                i, 
                (i + 1) % n
            });
        }
    }

    std::sort(horizontal.begin(), horizontal.end(), 
        [](const auto& t1, const auto& t2) {
            return t1[2] < t2[2];
        }
    );

    int sz = 100000;
    std::vector<std::vector<bool>> grid(sz, std::vector<bool>(sz));

    for(const auto& h : horizontal) {
        for(int j = h[0]; j <= h[1]; ++j) grid[h[2]][j] = true;
    }

    for(const auto& v : vertical) {
        for(int i = v[0]; i <= v[1]; ++i) grid[i][v[2]] = true;
    }
    
    debug(1);
    int cnt = 0;
    for(const auto& h : horizontal) {
        int l = h[3], r = h[4];
        int inc = tiles[l].first < tiles[r].first ? 1 : -1;
        debug(++cnt, l, r, tiles[l], tiles[r], inc);

        for(int x = h[0]; x <= h[1]; ++x) {
            int y = h[2] + inc;
            while(grid[y][x] == false) {
                grid[y][x] = true;
                y += inc;
            }
        }
    }
    // for(int i = 0; i < 20; ++i) {
    //     debug(grid[i]);
    // }
    debug(2);

    std::vector<std::pair<int, int>> bad_points;

    while(bad_points.size() < 1000) {
        int ri = std::rand() % sz;
        int rj = std::rand() % sz;
        debug(rj, ri);
        if(grid[ri][rj] == false) bad_points.push_back({rj, ri});
    }
    
    for(int i = 0; i < n; ++i) {
        debug(i, ans);
        auto [x1, y1] = tiles[i];

        for(int j = i + 1; j < n; ++j) {
            auto [x2, y2] = tiles[j];
            long long area = getArea(x1, y1, x2, y2);

            if(area <= ans) continue;

            bool cont = false;
            mn_x = std::min(x1, x2);
            mx_x = std::max(x1, x2);
            mn_y = std::min(y1, y2);
            mx_y = std::max(y1, y2);

            for(const auto& [bx, by] : bad_points) {
                if(mn_x <= bx && bx <= mx_x && mn_y <= by && by <= mx_y) {
                    cont = true;
                    break;
                }
            }

            if(cont) continue;

            for(int y = mn_y; y <= mx_y; ++y) {
                for(int x = mn_x; x <= mx_x; ++x) {
                    if(grid[y][x] == false) {
                        bad_points.push_back({x, y});
                        goto skip;
                    }
                }
            }

            {
                //debug(area);
                ans = std::max(ans, area);
            }

            skip:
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