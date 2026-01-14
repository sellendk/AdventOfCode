#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/25
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------
    
    long long ans = 0LL;

    long long mx = 0LL;

    std::string s;
    std::vector<std::vector<int>> locks;
    std::vector<std::vector<int>> keys;
    std::vector<std::string> scheme;
    while(std::getline(std::cin, s)) {
        if(s.empty()) {
            mx = scheme.size();

            std::vector<int> heights(scheme[0].size());
            bool key = scheme[0][0] != '#';
            char c = key ? '#' : '.';

            for(int i = 0; i < scheme.size(); ++i) {
                for(int j = 0; j < scheme[i].size(); ++j) {
                    if(scheme[i][j] == c) ++heights[j];
                }
            }

            if(!key) locks.push_back(heights);
            else keys.push_back(heights);
            scheme.clear();
        } else {
            scheme.push_back(s);
        }
    }

    //debugv(locks, keys);

    for(int i = 0; i < locks.size(); ++i) {
        for(int j = 0; j < keys.size(); ++j) {
            bool fit = true;

            for(int k = 0; k < 5; ++k) {
                if(locks[i][k] < keys[j][k]) {
                    fit = false;
                    break;
                }
            }

            if(fit) ++ans;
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