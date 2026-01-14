#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/13
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<long long> inputs;
    while(std::getline(std::cin, s)) {
        if(s.empty()) continue;
        int n = s.length();
        long long tmp = 0;
        for(int i = 0; i < n; ++i) {
            bool num = '0' <= s[i] && s[i] <= '9';
            if(num) {
                tmp *= 10;
                tmp += (long long)(s[i] - '0');
            } 

            if(!num || i == n - 1) {
                if(tmp) inputs.push_back(tmp);
                tmp = 0;
            }
        }
    }

    int n = inputs.size();

    std::vector<long long> costs;

    for(int i = 0; i < n; i += 6) {
        long long ax = inputs[i + 0], ay = inputs[i + 1];
        long long bx = inputs[i + 2], by = inputs[i + 3];
        long long  x = inputs[i + 4],  y = inputs[i + 5];

        long long mn = INT_MAX;

        for(long long b = 0; b <= 100; ++b) {
            for(long long a = 0; a <= 100; ++a) {
                if(b * bx + a * ax == x && b * by + a * ay == y) {
                    mn = std::min(mn, b + 3LL * a);
                }
            }
        }

        costs.push_back(mn);
    }

    std::sort(costs.begin(), costs.end());

    for(auto cst : costs) {
        if(cst < INT_MAX) ans += cst;
    }
    
    
    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}