#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/10
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    long long x = 1;
    long long cycle = 0;

    std::string s;

    std::vector<long long> cp = { 220, 180, 140, 100, 60, 20 };

    while(std::getline(std::cin, s)) {
        if(s.find("addx") != std::string::npos) {
            long long v = std::stoll(s.substr(5, std::string::npos));
            cycle += 2;

            if(cycle >= cp.back()) {
                debug(cp.back(), x, v);
                ans += cp.back() * x;
                cp.pop_back();
            }

            x += v;
        } else {
            if(++cycle == cp.back()) {
                debug(cp.back(), x);
                ans += cp.back() * x;
                cp.pop_back();
            }
        }

        if(cp.empty()) break;
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}