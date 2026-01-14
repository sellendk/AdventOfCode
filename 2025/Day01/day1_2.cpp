#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2025/day/1
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------
    
    long long ans = 0LL;
    const long long mod = 100;

    int pos = 50;

    std::string s;

    while(std::getline(std::cin, s)) {
        int shift = std::stoi(s.substr(1, std::string::npos));
        
        if(s[0] == 'L') {
            while(shift--) {
                pos = (pos - 1 + mod) % mod;
                if(pos == 0) ++ans;
            }
        } else {
            while(shift--) {
                pos = (pos + 1) % mod;
                if(pos == 0) ++ans;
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