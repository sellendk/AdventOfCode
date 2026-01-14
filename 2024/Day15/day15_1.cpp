#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/15
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

const int N = 49;
const int M = 49;

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;

    int x = -1, y = -1;
    
    std::string s;
    std::vector<std::string> inputs;
    while(std::getline(std::cin, s)) {
        inputs.push_back(s);

        if(x == -1) {
            int j = 0;
            for(auto c : s) {
                if(c == '@') {
                    x = j;
                    y = inputs.size() - 1;
                    break;
                }
                ++j;
            }
        }
    }

    int n = inputs.size();

    for(int i = 11; i < n; ++i) {
        int m = inputs[i].size();
        for(int j = 0; j < m; ++j) {
            int dy = 0, dx = 0;
            if(inputs[i][j] == '^') dy -= 1;
            if(inputs[i][j] == '>') dx += 1;
            if(inputs[i][j] == 'v') dy += 1;
            if(inputs[i][j] == '<') dx -= 1;

            int iy = y + dy, jx = x + dx;

            if(iy == 0 || jx == 0 || iy == N || jx == M || inputs[iy][jx] == '#') continue;
            
            if(inputs[iy][jx] == '.') {
                inputs[y][x] = '.';
                inputs[iy][jx] = '@';
                y = iy, x = jx;
            } else {
                int cnt = 0;
                while(inputs[iy][jx] == 'O') {
                    ++cnt;
                    iy += dy;
                    jx += dx;
                }

                if(inputs[iy][jx] == '.') {
                    inputs[y][x] = '.';
                    inputs[y + dy][x + dx] = '@';
                    inputs[iy][jx] = 'O';
                    y += dy, x += dx;
                }
            }
        }
    }

    for(int i = 0; i <= N; ++i) {
        for(int j = 0; j <= M; ++j) {
            if(inputs[i][j] == 'O') {
                ans += j + 100 * i;
            }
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