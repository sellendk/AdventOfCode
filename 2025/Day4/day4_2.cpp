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
    const int y, 
    const int x, 
    const int n,
    const int m,
    const std::vector<std::string>& grid
) {
    int ret = -static_cast<int>(grid[y][x] == '@');
    if(ret == 0) return false;

    int ib = std::max(0, y - 1), ie = std::min(n, y + 2);
    int jb = std::max(0, x - 1), je = std::min(m, x + 2);

    for(int i = ib; i < ie; ++i) {
        for(int j = jb; j < je; ++j) {
            ret += static_cast<int>(grid[i][j] == '@');
            if(ret >= 4) return false;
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

    bool iterate = true;

    while(iterate) {
        iterate = false;

        for(int i = 0; i < n; ++i) {
            for(int j = 0; j < m; ++j) {
                if(canMovePaperRoll(i, j, n, m, inputs)) {
                    inputs[i][j] = '.';
                    iterate = true;
                    ++ans;
                }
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