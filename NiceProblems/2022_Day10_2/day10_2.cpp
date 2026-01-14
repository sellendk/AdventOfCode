#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/10
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

void draw(
    long long x,
    long long cycle,
    std::vector<std::string>& crt
) {
    int i = cycle / 40;
    int j = cycle % 40;

    if(x - 1 <= j && j <= x + 1) {
        crt[i][j] = '#';
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    long long x = 1;
    long long cycle = 0;

    std::vector<std::string> crt(6, std::string(40, '.'));

    std::string s;

    while(std::getline(std::cin, s)) {
        if(s.find("addx") != std::string::npos) {
            long long v = std::stoll(s.substr(5, std::string::npos));

            for(int i = 0; i < 2; ++i) {
                draw(x, cycle++, crt);
            }

            x += v;
        } else {
            draw(x, cycle++, crt);
        }
    }

    for(int i = 0; i < 6; ++i) {
        debug(crt[i]);
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}