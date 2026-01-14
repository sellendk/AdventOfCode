#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/9
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

bool vSum(const std::vector<long long>& v) {
    for(auto vi : v) {
        if(vi != 0) return false;
    }

    return true;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long tt = 200;
    long long ans = 0;

    while(tt--) {
        int sz = 21;
        std::vector<long long> v(sz);
        int i = 0;
        while(sz--) {
            std::cin >> v[i++];
        }

        std::vector<std::vector<long long>> hist;
        hist.push_back({});
        hist[0] = v;

        i = 0;
        while(!vSum(hist[i])) {
            hist.push_back({});

            for(int j = 1; j < hist[i].size(); ++j) {
                hist[i + 1].push_back(hist[i][j] - hist[i][j - 1]);
            }

            ++i;
            debug(i);
        }

        long long val = hist.back()[0];
        if(hist.size() > 1) {
            for(int j = hist.size() - 2; j >= 0; --j) {
                val = hist[j][0] - val;
            }
        }

        ans += val;
    }

    
    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}