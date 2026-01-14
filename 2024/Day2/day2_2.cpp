#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/2
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;

    std::string s;
    std::vector<std::vector<int>> inputs;

    while(std::getline(std::cin, s)) {
        std::vector<int> input;
        
        while(!s.empty()) {
            auto pos = s.find(' ');
            
            if(pos != std::string::npos) {
                input.push_back(std::stoi(s.substr(0, pos)));
            } else {
                input.push_back(std::stoi(s));
                break;
            }

            s.erase(0, pos + 1);
        }
        
        inputs.push_back(input);
    }

    int n = inputs.size();
    for(int i = 0; i < n; ++i) {
        int m = inputs[i].size();

        for(int j = 0; j < m; ++j) {

            int l = 0, r = 1;

            if(j == 0) ++l, ++r;
            if(j == 1) ++r;

            int mode = inputs[i][l] - inputs[i][r];
            if(mode == 0 || std::abs(mode) > 3) continue;

            bool safe = true;
            int lim = m - (int)(j == m - 1);
            
            for(int k = 1 + (int)(j == 0); k < lim; ++k) {
                l = k - 1, r = k;
                if(r == j) { ++r; ++k; }

                int inc = inputs[i][l] - inputs[i][r];
                if(mode * inc <= 0 || std::abs(inc) > 3) {
                    safe = false;
                    break;
                }
            }

            if(safe) {
                ++ans;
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