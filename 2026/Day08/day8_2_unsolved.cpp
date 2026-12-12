#include <bits/stdc++.h>
#include <thread>
// #ifdef LOCAL
// #include <cpinc/debug.h>
// #else
// #define debug(...)
// #define debugv(...)
// #endif

// https://adventofcode.com/2026/day/8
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

std::vector<std::string> stripAndSplit(const std::string& str, char delimiter) {
    std::vector<std::string> result;
    std::stringstream ss(str);
    std::string token;

    while (std::getline(ss, token, delimiter)) {
        while(!token.empty() && token.back() == ' ') token.pop_back();
        while(!token.empty() && token[0] == ' ') token = token.substr(1, token.length());
        result.push_back(token);
    }

    return result;
}

long long tri(long long n) {
    return 8LL + n * (n + 1LL);
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    long long i = 0, start, n;
    std::string s, seed;

    while(std::getline(std::cin, s)) {
        auto p = s.find(':');

        if(i == 0) seed = s.substr(p + 2, s.length());
        if(i == 1) start = std::stoi(s.substr(p + 2, s.length()));
        if(i == 2) n = std::stoi(s.substr(p + 2, s.length()));

        ++i;
    }

    std::string tst = "01234567";
    std::vector<bool> tb(tst.length(), false);
    start = 100, n = 8;
    i = 1;
    while(tst.length() < start + n) {
        auto str = tst.substr(i - 1, i);
        
        std::reverse(str.begin(), str.end());
        tst += str;
        
        for(int k = 0; k < i; ++k) {
            tb.push_back(!tb[i - 1 + i - 1 - k]);
        }

        ++i;
        std::cout << tst << '\n';
    }

    std::cout << tst << '\n';
    for(auto b : tb) std::cout << b;
    std::cout << '\n';
    
    //start += 100000000000000LL;

    // std::cout << start - t << ' ' << n << '\n';

    // for(i = start - 1; i < start + n; ++i) {
    //     long long iteration = 9999999LL;
    //     long long pos = 10001484LL;

    //     long long [iteration, position] = findIterationAndPosition(i);
    //     long long t = tri(iteration) + pos;

    //     // 10
    // }

    //std::cout << seed.substr(start - 1, n) << '\n';


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}