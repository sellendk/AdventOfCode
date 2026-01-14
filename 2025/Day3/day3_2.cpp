#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2025/day/3
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

long long getJoltage(int bank[]) {
    long long pow = 1;
    long long joltage_output = 0;

    for(int i = 11; i >= 0; --i) {
        joltage_output += pow * static_cast<long long>(bank[i]);
        pow *= 10LL;
    }

    return joltage_output;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    
    while(std::getline(std::cin, s)) {
        int bank[12] = { 0 };
        for(int i = 11; i >= 0; --i) {
            bank[i] = s.back() - '0';
            s.pop_back();
        }

        while(!s.empty()) {
            int joltage = s.back() - '0';

            if(joltage >= bank[0]) {
                int pos = 11;

                for(int i = 0; i < 11; ++i) {
                    if(bank[i] < bank[i + 1]) {
                        pos = i;
                        break;
                    }
                }

                for(int i = pos; i >= 1; --i) {
                    bank[i] = bank[i - 1];
                }

                bank[0] = joltage;
                //if(s[0] == '2') debug(joltage, getJoltage(bank));
            }
            
            s.pop_back();
        }

        

        long long joltage_output = getJoltage(bank);
        debug(joltage_output);

        ans += joltage_output;

    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}