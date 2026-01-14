#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/25
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int tri(int t) {
    return t * (t + 1) / 2;
}

int rowOffset(int r) {
    return tri(r - 1) + 1;
}

int columnOffset(int r, int c) {
    return tri(r + c - 1) - tri(r);
}

int codeNumber(int r, int c) {
    return rowOffset(r) + columnOffset(r, c);
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 20151125LL;
    const long long mul = 252533LL;
    const long long mod = 33554393LL;

    // given from input
    int row    = 3010;
    int column = 3019;
    
    for(int r = 1; r <= 6; ++r) {
        for(int c = 1; c <= 7 - r; ++c) {
            int cnt = r * (r - 1) / 2 + 1 + (c - 1) * (r + 1);
            cnt = codeNumber(r, c);
            debug(r, c, cnt);
        }
    }

    int cnt = codeNumber(row, column);
    
    for(int i = 1; i < cnt; ++i) {
        ans = (ans * mul) % mod;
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