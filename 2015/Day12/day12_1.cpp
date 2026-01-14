#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/12
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;
    
    while(std::getline(std::cin, s)) {
        long long num = 0, p = 1;
        bool minus = false;

        for(auto c : s) {
            if('0' <= c && c <= '9') {
                num *= 10;
                num += c - '0';
            } else {
                ans += minus ? -num : num;
                num = 0;
                
                if(c == '-') minus = true;
                else minus = false;
            }
        }

        ans += num;
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}