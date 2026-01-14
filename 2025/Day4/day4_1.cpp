#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2025/day/4
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

bool canMovePaperRoll(
    int y, 
    int x, 
    int n,
    int m,
    const std::vector<std::string>& grid
) {
    int ret = -static_cast<int>(grid[y][x] == '@');
    if(ret == 0) return false;

    for(int i = std::max(0, y - 1); i < std::min(n, y + 2); ++i) {
        for(int j = std::max(0, x - 1); j < std::min(m, x + 2); ++j) {
            ret += static_cast<int>(grid[i][j] == '@');
        }
    }
    

    return ret < 4;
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

    int n = inputs.size();
    int m = inputs[0].size();

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(canMovePaperRoll(i, j, n, m, inputs)) {
                ++ans;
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