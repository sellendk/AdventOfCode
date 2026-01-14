#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/3
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    
    while(std::getline(std::cin, s)) {
        int n = s.length();
        int n2 = n / 2;

        std::bitset<53> bs(0);

        for(int i = 0; i < n2; ++i) {
            char prio = s[i] - 'a' + (char)1;
            if(s[i] < 'a') prio += (char)58;

            bs[prio] = true;
        }
        
        for(int i = n2; i < n; ++i) {
            char prio = s[i] - 'a' + (char)1;
            if(s[i] < 'a') prio += (char)58;

            if(bs[prio]) {
                debug(s[i], (int)prio);
                ans += (long long)prio;
                break;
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