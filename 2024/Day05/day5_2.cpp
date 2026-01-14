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

long long getHash(int i, int j) {
    return ((long long)i << 32) | (long long)j;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::unordered_set<long long> rules;
    while(std::getline(std::cin, s)) {
        auto pos = s.find('|');
        if(s.empty()) continue;
        
        if(pos != std::string::npos) {
            auto l = std::stoi(s.substr(0, pos));
            auto r = std::stoi(s.substr(pos + 1, std::string::npos));
            rules.insert(getHash(l, r));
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

            auto prv = update;
            std::sort(update.begin(), update.end(), [&](const auto& lhs, const auto& rhs) {
                return rules.find(getHash(rhs, lhs)) == rules.end();
            });

            int n = update.size();
            if(prv != update) {
                ans += update[n / 2];
            }
            
            // bool violation = false;
            
            // for(int i = 0; i < n; ++i) {
            //     for(int j = i + 1; j < n; ++j) {
            //         long long h = getHash(update[j], update[i]);
            //         if(rules.find(h) != rules.end()) {
            //             std::swap(update[i], update[j]);
            //             --i;
            //             violation = true;
            //             break;
            //         }
            //     }
            // }

            // if(violation) {
            //     ans += update[n / 2];
            // }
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