#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/5
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::pair<int, int>> rules;
    while(std::getline(std::cin, s)) {
        auto pos = s.find('|');
        if(s.empty()) continue;
        
        if(pos != std::string::npos) {
            auto l = s.substr(0, pos);
            auto r = s.substr(pos + 1, std::string::npos);
            auto p = std::make_pair(std::stoi(l), std::stoi(r));
            rules.push_back(p);
        } else {
            std::vector<int> update;
            while(!s.empty()) {
                pos = s.find(',');

                if(pos != std::string::npos) {
                    update.push_back(std::stoi(s.substr(0, pos)));
                } else {
                    update.push_back(std::stoi(s));
                    break;
                }

                s.erase(0, pos + 1);
            }
            
            int n = update.size();
            bool violation = false;
            for(const auto& [l, r] : rules) {
                for(int i = 0; i < n; ++i) {
                    for(int j = i + 1; j < n; ++j) {
                        if(update[i] == r && update[j] == l) {
                            violation = true;
                            goto violated;
                        }
                    }
                }
            }

            violated:
            if(!violation) ans += update[n / 2];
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