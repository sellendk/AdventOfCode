#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/12
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

void dfs(
    int i,
    int j,
    char c,
    int id,
    long long& area,
    long long& perimeter,
    const std::vector<std::string>& inputs,
    std::vector<std::vector<int>>& vis,
    int n
) {
    ++area;
    vis[i][j] = id;
    
    if(i > 0) {
        if(inputs[i - 1][j] == c) {
            if(vis[i - 1][j] == 0) {
                dfs(i - 1, j, c, id, area, perimeter, inputs, vis, n);
            } else {
                if(vis[i - 1][j] != id) {
                    ++perimeter;
                }
            }
        } else {
            ++perimeter;
        }
    } else {
        ++perimeter;
    }

    if(j > 0) {
        if(inputs[i][j - 1] == c) {
            if(vis[i][j - 1] == 0) {
                dfs(i, j - 1, c, id, area, perimeter, inputs, vis, n);
            } else {
                if(vis[i][j - 1] != id) {
                    ++perimeter;
                }
            }
        } else {
            ++perimeter;
        }
    } else {
        ++perimeter;
    }

    if(i + 1 < n) {
        if(inputs[i + 1][j] == c) {
            if(vis[i + 1][j] == 0) {
                dfs(i + 1, j, c, id, area, perimeter, inputs, vis, n);
            } else {
                if(vis[i + 1][j] != id) {
                    ++perimeter;
                }
            }
        } else {
            ++perimeter;
        }
    } else {
        ++perimeter;
    }

    if(j + 1 < n) {
        if(inputs[i][j + 1] == c) {
            if(vis[i][j + 1] == 0) {
                dfs(i, j + 1, c, id, area, perimeter, inputs, vis, n);
            } else {
                if(vis[i][j] != id) {
                    ++perimeter;
                }
            }
        } else {
            ++perimeter;
        }
    } else {
        ++perimeter;
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::string> inputs;
    while(std::getline(std::cin, s)) {
        inputs.push_back(s);
    }

    int n = s.length();
    std::vector<std::vector<int>> vis(n, std::vector<int>(n));

    int id = 0;
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) {
            if(vis[i][j] == 0) {
                long long area = 0, perimeter = 0;
                dfs(i, j, inputs[i][j], ++id, area, perimeter, inputs, vis, n);
                //debug(i, j, inputs[i][j], area, perimeter);
                ans += area * perimeter;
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