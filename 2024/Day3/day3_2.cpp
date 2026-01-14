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

    bool enabled = true;
    while(std::getline(std::cin, s)) {
        int n = s.length();
        debug(n);
        std::string w = s.substr(0, 3);
        for(int j = 3; j < n; ++j) {
            w.push_back(s[j]);
            //debug(w);

            if(w == "do()") {
                enabled = true;
                //debug(w);
            } else if(w == "don'") {
                if( (j + 1 < n && s[j + 1] == 't') &&
                    (j + 2 < n && s[j + 2] == '(') &&
                    (j + 3 < n && s[j + 3] == ')') ) {
                    //debug(s.substr(j - 3, 7));
                    enabled = false;
                }
            } if((w == "mul(") && enabled) {
                int run = 0, lim = std::min(j + 9, n);
                long long tmp = 1LL;
                bool comma = false;

                for(int i = j + 1; i < lim; ++i) {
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
                            //debug(s.substr(j - 3, i - j + 3 + 1));
                            if(comma) ans += tmp;
                        }

                        break;
                    } else {
                        break;
                    }
                }
            }

            w.erase(0, 1);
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