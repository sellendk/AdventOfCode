#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/5
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;
    std::vector<std::string> grid;

    while(std::getline(std::cin, s)) {
        int n = s.length();

        std::unordered_map<std::string, int> um;
        um[s.substr(0, 2)] = 0;
        um[s.substr(1, 2)] = 1;

        bool rule1 = false;
        bool rule2 = false;

        for(int i = 2; i < n; ++i) {
            if(s[i - 2] == s[i]) rule2 = true;

            auto sub = s.substr(i, 2);
            if(um.find(sub) != um.end()) {
                if(um[sub] + 2 <= i) rule1 = true;
            } else {
                um[sub] = i;
            }
        }
        
        ans += (int)(rule1 & rule2);
    }

    int n = grid.size();
    int m = grid[0].size();




    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}