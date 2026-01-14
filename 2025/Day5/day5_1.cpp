#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2025/day/5
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::vector<long long>> ranges;
    std::vector<long long> ids;
    bool id = false;
    
    while(std::getline(std::cin, s)) {
        if(s.empty()) {
            id = true;
            continue;
        }
        
        if(id) {
            long long ingredient_id = std::stoll(s);
            for(const auto& range : ranges) {
                if(range[0] <= ingredient_id && ingredient_id <= range[1]) {
                    ++ans;
                    break;
                }
            }
        } else {
            auto pos = s.find('-');

            ranges.push_back({
                std::stoll(s.substr(0, pos)), 
                std::stoll(s.substr(pos + 1, std::string::npos))
            });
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