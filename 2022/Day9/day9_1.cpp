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
    std::vector<std::vector<char>> grid(n, std::vector<char>(m, '.'));

    grid[-mn_x][-mn_y] = '#';
    int hx = -mn_x, hy = -mn_y;
    int tx = hx, ty = hy;
    
    debug(hx, hy, tx, ty);
    for(int i = 0; i < n; ++i) debug(grid[i]);
    
    char head = 'a';

    for(const auto& [x, y, d] : steps) {
        hx += x * d, hy += y * d;
        //grid[hy][hx] = head++;
        //debug(x, y, d, hx, hy);
        int dx = std::abs(hx - tx);
        int dy = std::abs(hy - ty);

        if(tx != hx && ty != hy) {
            if(dx > 1) {
                tx += d;
                ty += hy < ty ? -1 : 1;
                grid[ty][tx] = '#';

                for(int i = 2; i < dx; ++i) {
                    tx += d;
                    grid[ty][tx] = '#';
                }
            } else if(dy > 1) {
                tx += hx < tx ? -1 : 1;
                ty += d;
                grid[ty][tx] = '#';

                for(int i = 2; i < dy; ++i) {
                    ty += d;
                    grid[ty][tx] = '#';
                }
            }
        } else if(tx != hx) {
            for(int i = 1; i < dx; ++i) {
                tx += d;
                grid[ty][tx] = '#';
            }
        } else if(ty != hy) {
            for(int i = 1; i < dy; ++i) {
                ty += d;
                grid[ty][tx] = '#';
            }
        }

        //for(int i = n - 1; i >= 0; --i) debug(grid[i]);
    }

    for(int i = 0; i < n; ++i) {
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