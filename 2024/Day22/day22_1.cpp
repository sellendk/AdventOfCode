#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/22
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------
    
    long long ans = 0LL;
    
    const long long prune = 16777216LL;

    std::string s;
    std::vector<long long> numbers;
    while(std::getline(std::cin, s)) {
        numbers.push_back(std::stoll(s));
    }

    int n = numbers.size();

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < 2000; ++j) {
            long long f = numbers[i] * 64LL;
            f ^= numbers[i];
            f %= prune;

            long long s = f / 32LL;
            s ^= f;
            s %= prune;

            long long t = s * 2048LL;
            t ^= s;
            t %= prune;

            numbers[i] = t;
        }

        debug(numbers[i]);
        ans += numbers[i];
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}