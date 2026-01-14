#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/19
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    std::string s;
    std::vector<std::vector<std::string>> patterns(26);
    std::vector<std::string> designs;
    while(std::getline(std::cin, s)) {
        auto pos = s.find(',');

        if(pos != std::string::npos) {
            s += ", ";
            while(!s.empty())  {
                auto tmp = s.substr(0, pos);
                patterns[tmp[0] - 'a'].push_back(tmp);
                s.erase(0, pos + 2);
                pos = s.find(',');
            }
        } else {
            if(!s.empty()) designs.push_back(s);
        }
    }

    for(int i = 0; i < 26; ++i) {
        std::sort(patterns[i].begin(), patterns[i].end(), [&](const auto& l, const auto& r) {
            return l.length() > r.length();
        });
    }

    for(const auto& d : designs) {
        int n = d.length();
        std::vector<long long> dp(n + 1);
        dp[0] = 1;

        for(int i = 0; i < n; ++i) {
            auto cnt = dp[i];

            for(const auto& p : patterns[d[i] - 'a']) {
                if(d.substr(i, p.length()) == p) {
                    dp[i + p.length()] += cnt;
                }
            }
        }

        ans += dp[n];
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}