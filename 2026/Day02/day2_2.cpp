#include <bits/stdc++.h>
#include <thread>
// #ifdef LOCAL
// #include <cpinc/debug.h>
// #else
// #define debug(...)
// #define debugv(...)
// #endif

// https://adventofcode.com/2026/day/2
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

    long long ans = 0;
    
    std::string s;
    
    while(std::getline(std::cin, s));

    std::array<int, 200> val = {};
    val['r'] = 0;
    val['o'] = 5;
    val['y'] = 4;
    val['g'] = 3;
    val['b'] = 2;
    val['v'] = 1;

    std::sort(s.begin(), s.end(), [&](const auto l, const auto r) {
        return val[l] < val[r];
    });

    std::cout << s << '\n';

    std::array<int, 200> pos = {};
    pos['r'] = 0;
    pos['o'] = 1;
    pos['y'] = 2;
    pos['g'] = 3;
    pos['b'] = 4;
    pos['v'] = 5;

    int span = 6;

    char l = 'r';
    char r;

    for(int i = 0; i < s.length(); ++i) {
        r = s[i];

        int dist = (pos[r] - pos[l] + span) % span;
        if(dist == 0) dist = span;
        ans += (long long)dist;

        l = r;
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