#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/2
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;
    std::vector<std::string> grid;

    while(std::getline(std::cin, s)) {
        long long ttl = 0;
        long long x, y, z;

        auto pos = s.find('x');
        auto pos2 = s.find('x', pos + 1);
        x = std::stoll(s.substr(0, pos));
        y = std::stoll(s.substr(pos + 1, pos2 - pos));
        z = std::stoll(s.substr(pos2 + 1, std::string::npos));

        ttl = std::min({
            2LL * x + 2LL * y,
            2LL * x + 2LL * z,
            2LL * y + 2LL * z
        });

        ans += ttl + x * y * z;
    }

    int n = grid.size();
    int m = grid[0].size();


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}