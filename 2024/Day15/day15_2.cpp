#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

#include <conio.h>

// https://adventofcode.com/2024/day/15
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

const int N = 49;
const int M = 99;

bool dfs(int i, int j, int dy, std::vector<std::string>& grid) {
    auto s = grid[i].substr(j, 2);

    if(s[0] == '#' || s[1] == '#') return false;

    if(s == "..") return true;

    bool ret = true;
    
    if(s[0] == '[') {
        if(ret &= dfs(i + dy, j, dy, grid)) {
            grid[i + dy][j] = '['; grid[i + dy][j + 1] = ']';
            grid[i][j] = grid[i][j + 1] = '.';
        }
    } else {
        if(s[0] == ']') {
            if(ret &= dfs(i + dy, j - 1, dy, grid)) {
                grid[i + dy][j - 1] = '['; grid[i + dy][j] = ']';
                grid[i][j - 1] = grid[i][j] = '.';
            }
        }
        
        if(ret && s[1] == '[') {
            if(ret &= dfs(i + dy, j + 1, dy, grid)) {
                grid[i + dy][j + 1] = '['; grid[i + dy][j + 2] = ']';
                grid[i][j + 1] = grid[i][j + 2] = '.';
            }
        }
    }


    return ret;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;

    int x = -1, y = -1;
    
    std::string s;
    std::vector<std::string> inputs;
    while(std::getline(std::cin, s)) {
        std::string tmp;

        for(auto c : s) {
            if(c == '#') tmp += "##";
            else if(c == 'O') tmp += "[]";
            else if(c == '.') tmp += "..";
            else if(c == '@') tmp += "@.";
            else tmp += c;
        }

        inputs.push_back(tmp);

        if(x == -1) {
            int j = 0;
            for(auto c : inputs.back()) {
                if(c == '@') {
                    x = j;
                    y = inputs.size() - 1;
                    break;
                }
                ++j;
            }
        }
    }

    //debug(x, y);

    int n = inputs.size();
    // for(int i = 0; i <= N; ++i) {
    //     debug(inputs[i]);
    // }

    for(int i = N + 2; i < n; ++i) {
        int m = inputs[i].size();
        //debug(inputs[i]);
        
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

                if(dx) {

                    int cnt = 0;
                    while(inputs[iy][jx] == '[' || inputs[iy][jx] == ']') {
                        cnt += 2;
                        jx += 2 * dx;
                    }

                    if(inputs[iy][jx] == '.') {
                        for(int k = 0; k <= cnt; ++k) {
                            std::swap(inputs[iy][jx], inputs[iy][jx - dx]);
                            jx -= dx;
                        }

                        x += dx;
                    }

                } else {
                    
                    auto tmp = inputs;
                    if(dfs(iy, jx + (inputs[iy][jx] == '[' ? 0 : -1), dy, inputs)) {
                        inputs[iy][jx] = '@';
                        inputs[y][x] = '.';
                        y += dy;
                    } else {
                        inputs = tmp;
                    }

                }
            }

            // debug(inputs[i][j]);
            // for(int i = 0; i <= N; ++i) {
            //     debug(inputs[i]);
            // }

            // getch();
        }
    }

    for(int i = 0; i <= N; ++i) {
        //debug(inputs[i]);
        for(int j = 0; j <= M; ++j) {
            if(inputs[i][j] == '[') {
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