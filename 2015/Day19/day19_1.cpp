#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/19
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;

    std::unordered_map<std::string, std::vector<std::string>> replacements;

    while(std::getline(std::cin, s)) {
        if(s.empty()) continue;

        auto pos = s.find("=");

        if(pos != std::string::npos) {
            replacements[s.substr(0, pos - 1)].push_back(
                s.substr(pos + 3, std::string::npos)
            );
        } else {
            break;
        }
    }

    std::unordered_set<std::string> us;

    int n = s.length();

    for(int i = 0; i < n; ++i) {
        for(const auto& [m, r] : replacements) {
            if(s.find(m, i) == i) {
                for(const auto& ri : r) {
                    us.insert(
                        s.substr(0, i) + 
                        ri + 
                        s.substr(i + m.length(), std::string::npos)
                    );
                }
            }
        }
    }

    ans = us.size();


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}