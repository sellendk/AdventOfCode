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

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::pair<long long, long long>> tiles;

    while(std::getline(std::cin, s)) {
        auto pos = s.find(',');
        tiles.push_back({
            std::stoll(s.substr(0, pos)), 
            std::stoll(s.substr(pos + 1, std::string::npos))
        });
    }

    int n = tiles.size();
    
    for(int i = 0; i < n; ++i) {
        auto [tix, tiy] = tiles[i];
        for(int j = i + 1; j < n; ++j) {
            auto [tjx, tjy] = tiles[j];
            long long area = 
                (std::abs(tix - tjx) + 1LL) * 
                (std::abs(tiy - tjy) + 1LL);
            ans = std::max(ans, area);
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