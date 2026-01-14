#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/9
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;

    int tmp_x = 0, tmp_y = 0;
    int mn_x = 0, mn_y = 0;
    int mx_x = 0, mx_y = 0;

    std::vector<std::tuple<int, int, int>> steps;

    while(std::getline(std::cin, s)) {
        int step = std::stoi(s.substr(2, std::string::npos));

        if(s[0] == 'R') {
            tmp_x += step;
            steps.push_back({step, 0, 1});
        } else if(s[0] == 'L') {
            tmp_x -= step;
            steps.push_back({step, 0, -1});
        } else if(s[0] == 'U') {
            tmp_y += step;
            steps.push_back({0, step, 1});
        } else {
            tmp_y -= step;
            steps.push_back({0, step, -1});
        }

        mn_x = std::min(mn_x, tmp_x);
        mx_x = std::max(mx_x, tmp_x);
        mn_y = std::min(mn_y, tmp_y);
        mx_y = std::max(mx_y, tmp_y);
    }

    int n = mx_y - mn_y + 1;
    int m = mx_x - mn_x + 1;
    
    std::vector<std::pair<int, int>> knots(10, {-mn_x, -mn_y});

    std::vector<std::vector<char>> grid(n, std::vector<char>(m, '.'));
    grid[-mn_y][-mn_x] = '#';
    
    for(const auto& [x, y, d] : steps) {
        int cnt = std::max(x, y);
        
        for(int s = 0; s < cnt; ++s) {
            knots[0].first += x ? d : 0;
            knots[0].second += y ? d : 0;

            for(int i = 1; i <= 9; ++i) {
                auto [hx, hy] = knots[i - 1];
                auto& [tx, ty] = knots[i];

                int dx = hx - tx;
                int dy = hy - ty;

                while(std::abs(dx) * std::abs(dy) > 1) {
                    tx += hx < tx ? -1 : 1;
                    ty += hy < ty ? -1 : 1;
                    if(i == 9) grid[ty][tx] = '#';

                    dx = hx - tx;
                    dy = hy - ty;
                }

                if(i == 9) {
                    if(dx < 0) {
                        for(int j = 0; j > dx + 1; --j) {
                            grid[ty][--tx] = '#';
                        }
                    }
                    if(dx > 0) {
                        for(int j = 0; j < dx - 1; ++j) {
                            grid[ty][++tx] = '#';
                        }
                    }

                    if(dy < 0) {
                        for(int j = 0; j > dy + 1; --j) {
                            grid[--ty][tx] = '#';
                        }
                    }
                    if(dy > 0) {
                        for(int j = 0; j < dy - 1; ++j) {
                            grid[++ty][tx] = '#';
                        }
                    }
                } else {
                    tx += dx == 0 ? 0 : dx < 0 ? dx + 1 : dx - 1;
                    ty += dy == 0 ? 0 : dy < 0 ? dy + 1 : dy - 1;
                }
            }
        }
    }

    for(int i = n - 1; i >= 0; --i) {
        debug(grid[i]);
        ans += std::count(grid[i].begin(), grid[i].end(), '#');
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}