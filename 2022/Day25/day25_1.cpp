#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/25
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt


long long SNAFUToDecimal(std::string& s) {
    long long num = 0;
    long long p5 = 1;

    while(!s.empty()) {
        long long b = s.back() - '0';

        if(s.back() == '=') b = -2;
        else if(s.back() == '-') b = -1;

        num += p5 * b;
        p5 *= 5;

        s.pop_back();
    }


    return num;
}


std::string decimalToSNAFU(long long d) {
    std::string snafu = "";

    long long p5 = 1;
    while(p5 < d) p5 *= 5LL;

    while(p5) {
        long long bit = d / p5;
        d -= p5 * bit;

        snafu += bit + '0';

        p5 /= 5LL;
    }

    // here it's base 5
    // to convert to snafu, if bit is in [0, 2], all is good
    // if it is 3, then increase bit to the left by 1 and replace bit with =
    // if it is 4, then increase bit to the left by 1 and replace bit with -
    // because, e.g. bit n is 3 then the bits value is 
    // 3 * 5^n = 5^(n + 1) - 2 * 5^n
    //         = 5^n * 5 - 2 * 5^n
    //         = 5^n * (5 - 2)
    //         = 5^n * 3
    int n = snafu.length();

    for(int i = n - 1; i >= 1; --i) {
        if(snafu[i] == '3') {
            ++snafu[i - 1];
            snafu[i] = '=';
        } else if(snafu[i] == '4') {
            ++snafu[i - 1];
            snafu[i] = '-';
        } else if(snafu[i] == '5') {
            ++snafu[i - 1];
            snafu[i] = '0';
        }
    }

    if(snafu[0] == '3') {
        snafu[0] = '=';
        return "1" + snafu;
    } else if(snafu[0] == '4') {
        snafu[0] = '-';
        return "1" + snafu;
    } else if(snafu[0] == '5') {
        snafu[0] = '0';
        return "1" + snafu;
    }


    return snafu;
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    std::string s;

    while(std::getline(std::cin, s)) {
        ans += SNAFUToDecimal(s);
    }

    // convert to snafu
    s = decimalToSNAFU(ans);
    debug(s);


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}