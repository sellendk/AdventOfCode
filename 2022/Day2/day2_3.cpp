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

        if(m == 'X') {
            // lose
            if(o == 'A') ans += 3;
            else if(o == 'B') ans += 1;
            else ans += 2;
        } else if(m == 'Y') {
            // tie
            ans += 3;

            if(o == 'A') ans += 1;
            else if(o == 'B') ans += 2;
            else ans += 3;
        } else if(m == 'Z') {
            // win
            ans += 6;

            if(o == 'A') ans += 2;
            else if(o == 'B') ans += 3;
            else ans += 1;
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