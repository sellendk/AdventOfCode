#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/2
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;

    // rock:    A X
    // paper:   B Y
    // scissor: C Z
    
    while(std::getline(std::cin, s)) {
        char o = s[0], m = s[2];

        ans += m - 'W';

        if(o + (char)23 == m) ans += 3;
        else if(m == 'X' && o == 'C') ans += 6;
        else if(m == 'Y' && o == 'A') ans += 6;
        else if(m == 'Z' && o == 'B') ans += 6;
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}