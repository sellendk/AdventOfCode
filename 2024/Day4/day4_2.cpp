#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/4
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::string> inputs;
    while(std::getline(std::cin, s)) {
        inputs.push_back(s);
    }

    int n = inputs.size();
    int m = inputs[0].size();

    for(int i = 1; i < n - 1; ++i) {
        for(int j = 1; j < m - 1; ++j) {
            if(inputs[i][j] == 'A') {
                if(inputs[i - 1][j - 1] == 'M' && inputs[i - 1][j + 1] == 'M' &&
                   inputs[i + 1][j - 1] == 'S' && inputs[i + 1][j + 1] == 'S') ++ans;

                if(inputs[i - 1][j - 1] == 'S' && inputs[i - 1][j + 1] == 'S' &&
                   inputs[i + 1][j - 1] == 'M' && inputs[i + 1][j + 1] == 'M') ++ans;

                if(inputs[i - 1][j - 1] == 'M' && inputs[i - 1][j + 1] == 'S' &&
                   inputs[i + 1][j - 1] == 'M' && inputs[i + 1][j + 1] == 'S') ++ans;

                if(inputs[i - 1][j - 1] == 'S' && inputs[i - 1][j + 1] == 'M' &&
                   inputs[i + 1][j - 1] == 'S' && inputs[i + 1][j + 1] == 'M') ++ans;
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