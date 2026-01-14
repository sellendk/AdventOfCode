#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/15
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    const long long mul = 17;
    const long long mod = 256;

    std::vector<std::string> csv;
    std::vector<std::vector<std::pair<std::string, long long>>> boxes(256);
    std::string input;
    std::cin >> input;
    int id = -1;

    while(!input.empty()) {
        auto pos = input.find(',', 0);
        if(pos != std::string::npos) {
            csv.push_back(input.substr(0, pos));
        } else {
            csv.push_back(input);
            break;
        }
        input.erase(0, pos + 1);
    }

    for(auto label : csv) {
        long long hash = 0;

        for(auto si : label) {
            hash += (int)si;
            hash *= mul;
            hash %= mod;
        }

        ans += hash;
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}