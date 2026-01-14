#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/20
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

long long numPresents(long long n) {
    long long sr = std::sqrt(n);
    long long ret = 0;

    for(long long i = 1; i <= sr; ++i) {
        if(n % i == 0) {
            if(n / i <= 50) ret += i * 11LL;
            if(i == sr) continue;
            if(i <= 50) ret += n / i * 11LL;
        }
    }

    return ret;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 10LL;

    long long presents = 29000000LL;
    
    std::string s;

    while(std::getline(std::cin, s)) {
        break;
    }

    while(numPresents(ans) < presents) ++ans;


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}