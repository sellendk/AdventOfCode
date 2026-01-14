#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/3
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;
    std::vector<std::string> grid;

    long long sx = 0, sy = 0;
    long long rx = 0, ry = 0;
    bool turn = true;

    std::unordered_map<int, std::unordered_set<int>> houses;
    houses[0].insert(0);

    while(std::getline(std::cin, s)) {
        for(auto c : s) {
            if(c == '>') turn ? ++sx : ++rx;
            else if(c == '<') turn ? --sx : --rx;
            else if(c == '^') turn ? --sy : --ry;
            else turn ? ++sy : ++ry;

            houses[sx].insert(sy);
            houses[rx].insert(ry);

            turn ^= true;
        }
    }

    int n = grid.size();
    int m = grid[0].size();

    for(const auto& [x, y] : houses) {
        ans += y.size();
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}