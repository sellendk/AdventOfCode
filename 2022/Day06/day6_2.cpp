#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/6
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

bool allUnique(const std::vector<int>& let) {
    for(int i = 0; i < 26; ++i) {
        if(let[i] > 1) return false;
    }

    return true;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;

    std::vector<int> let(26);
    
    while(std::getline(std::cin, s)) {
        int n = s.length();
        for(int i = 0; i < 13; ++i) {
            ++let[s[i] - 'a'];
        }

        for(int i = 13; i < n; ++i) {
            ++let[s[i] - 'a'];

            if(allUnique(let)) {
                ans = i + 1;
                break;
            }

            --let[s[i - 13] - 'a'];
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