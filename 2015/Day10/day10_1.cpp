#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/10
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;
    
    while(std::getline(std::cin, s)) {
        break;
    }

    for(int i = 0; i < 40; ++i) {
        std::string tmp;

        int n = s.length();

        int cnt = 1;
        for(int j = 1; j < n; ++j) {
            if(s[j - 1] == s[j]) {
                ++cnt;
            } else {
                tmp += std::to_string(cnt);
                tmp += s[j - 1];
                cnt = 1;
            }
        }

        tmp += std::to_string(cnt);
        tmp += s[n - 1];

        s = tmp;
        debug(s.size());
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}