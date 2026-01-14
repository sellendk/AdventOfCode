#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2025/day/3
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    
    while(std::getline(std::cin, s)) {
        int bank[2] = {0, 0};
        bank[1] = s.back() - '0';
        s.pop_back();
        bank[0] = s.back() - '0';
        s.pop_back();

        while(!s.empty()) {
            int joltage = s.back() - '0';

            if(s.back() - '0' >= bank[0]) {
                bank[1] = std::max(bank[1], bank[0]);
                bank[0] = joltage;
            }

            s.pop_back();
        }

        debug(bank[0], bank[1]);
        ans += bank[0] * 10 + bank[1];

    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}