#include <bits/stdc++.h>
#include <thread>
// #ifdef LOCAL
// #include <cpinc/debug.h>
// #else
// #define debug(...)
// #define debugv(...)
// #endif

// https://adventofcode.com/2026/day/1
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

constexpr inline long long binom(long long n, long long k) noexcept
{
    return
      (        k> n  )? 0 :          // out of range
      (k==0 || k==n  )? 1 :          // edge
      (k==1 || k==n-1)? n :          // first
      (     k+k < n  )?              // recursive:
      (binom(n-1,k-1) * n)/k :       //  path to k=1   is faster
      (binom(n-1,k) * n)/(n-k);      //  path to k=n-1 is faster
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 1;

    std::cout << "test\n";
    
    std::string s;
    std::array<int, 1000> grid = {};
    
    while(std::getline(std::cin, s)) {
        int i = std::stoi(s);
        ++grid[i];
    }

    std::vector<std::pair<int, int>> pairs;

    for(int i = 0; i < 1000; ++i) {
        pairs.push_back({grid[i], i});
    }

    std::sort(pairs.begin(), pairs.end(), std::greater<std::pair<int, int>>());

    for(int i = 0; i < 3; ++i) {
        ans *= (long long)pairs[i].second;
        std::cout << pairs[i].first << ' ' << pairs[i].second << '\n';
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}