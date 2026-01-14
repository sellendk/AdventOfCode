#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/14
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    long long cycles = 1000000000LL;

    std::string s;
    int id = -1;
    while(std::getline(std::cin, s)) {
        id++;
        std::vector<std::string> patterns = { s };

        while(std::getline(std::cin, s)) {
            if(s == "") break;
            patterns.push_back(s);
        }

        for(auto p : patterns) {
            std::cout << p << '\n';
        }

        int n = patterns.size();
        int m = patterns[0].size();

        for(int j = 0; j < m; ++j) {
            long long mx = n;
            for(int i = 0; i < n; ++i) {
                if(patterns[i][j] == 'O') {
                    if(j == 1) debug(mx);
                    ans += mx--;
                }

                if(patterns[i][j] == '#') {
                    mx = n - i - 1;
                }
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