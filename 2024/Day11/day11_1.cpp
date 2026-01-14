#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/11
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<long long> input;
    while(std::getline(std::cin, s)) {
        while(!s.empty()) {
            auto pos = s.find(' ');
            
            if(pos != std::string::npos) {
                input.push_back(std::stoll(s.substr(0, pos)));
            } else {
                input.push_back(std::stoll(s));
                break;
            }

            s.erase(0, pos + 1);
        }
    }

    long long blinks = 25;

    for(long long i = 1; i <= blinks; ++i) {
        int sz = input.size();

        for(int j = 0; j < sz; ++j) {
            if(input[j] == 0) {
                input[j] = 1;
            } else {
                int len = 0;
                long long tmp = input[j];
                while(tmp) {
                    ++len;
                    tmp /= 10LL;
                }

                if(len & 1) {
                    input[j] *= 2024LL;
                } else {
                    long long mod = std::pow(10LL, len / 2);
                    input.push_back(input[j] % mod);
                    input[j] /= mod;
                }
            }
        }

        debug(i, input.size());
        //if(i <= 5) debug(input);
    }

    ans = input.size();


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}