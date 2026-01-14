#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2025/day/2
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    
    while(std::getline(std::cin, s)) {
        s += ',';
        
        while(!s.empty()) {
            auto dash = s.find('-');
            auto coma = s.find(',');
            
            long long start = std::stoll(s.substr(0, dash));
            long long end = std::stoll(s.substr(dash + 1, coma));

            for(; start <= end; ++start) {
                std::string id = std::to_string(start);
                size_t len = id.length();

                if(len % 2 == 0) {
                    if(id.substr(0, len / 2) == id.substr(len / 2, std::string::npos)) {
                        ans += start;
                    }
                }
            }

            s.erase(0, coma + 1);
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