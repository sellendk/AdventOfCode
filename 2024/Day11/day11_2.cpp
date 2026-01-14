#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/11
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::unordered_map<long long, long long> input;
    while(std::getline(std::cin, s)) {
        while(!s.empty()) {
            auto pos = s.find(' ');
            
            if(pos != std::string::npos) {
                ++input[std::stoll(s.substr(0, pos))];
            } else {
                ++input[std::stoll(s)];
                break;
            }

            s.erase(0, pos + 1);
        }
    }
    
    long long blinks = 75;

    for(long long i = 1; i <= blinks; ++i) {
        int sz = input.size();

        std::unordered_map<long long, long long> merge;

        for(const auto& [stone, cnt] : input) {
            if(stone == 0) {
                merge[1] += cnt;
            } else {
                int len = 0;
                long long tmp = stone;
                while(tmp) {
                    ++len;
                    tmp /= 10LL;
                }

                if(len & 1) {
                    merge[stone * 2024LL] += cnt;
                } else {
                    long long mod = std::pow(10LL, len / 2);
                    merge[stone / mod] += cnt;
                    merge[stone % mod] += cnt;
                }
            }
        }

        input = merge;

        debug(i, input.size());
    }

    for(const auto& [stone, cnt] : input) {
        ans += cnt;
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}