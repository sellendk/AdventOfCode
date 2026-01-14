#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/3
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;

    std::string s;

    while(std::getline(std::cin, s)) {
        int n = s.length(), start = 0;
        while(true) {
            auto pos = s.find("mul(", start);
            
            if(pos != std::string::npos) {
                start = (int)pos + 4;
                int run = 0, lim = std::min((int)pos + 4 + 8, n);
                long long tmp = 1LL;
                bool comma = false;

                for(int i = pos + 4; i < lim; ++i) {
                    char crr = s[i];

                    if('0' <= crr && crr <= '9') {
                        ++run;
                    } else if(crr == ',') {
                        if(run < 1 || run > 3) {
                            break;
                        } else {
                            comma = true;
                            tmp *= std::stoll(s.substr(i - run, run));
                            run = 0;
                        }
                    } else if(crr == ')') {
                        if(1 <= run && run <= 3) {
                            tmp *= std::stoll(s.substr(i - run, run));
                            debug(s.substr(pos, i - pos + 1));
                            if(comma) ans += tmp;
                        }

                        break;
                    } else {
                        break;
                    }
                }
            } else {
                break;
            }
        }
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}