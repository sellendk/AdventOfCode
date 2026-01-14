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

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(inputs[i][j] == 'X') {
                if(i + 3 < n) {
                    if(inputs[i + 1][j] == 'M' && inputs[i + 2][j] == 'A' && inputs[i + 3][j] == 'S') ++ans;
                }

                if(i - 3 >= 0) {
                    if(inputs[i - 1][j] == 'M' && inputs[i - 2][j] == 'A' && inputs[i - 3][j] == 'S') ++ans;
                }

                if(j + 3 < m) {
                    if(inputs[i][j + 1] == 'M' && inputs[i][j + 2] == 'A' && inputs[i][j + 3] == 'S') ++ans;
                }

                if(j - 3 >= 0) {
                    if(inputs[i][j - 1] == 'M' && inputs[i][j - 2] == 'A' && inputs[i][j - 3] == 'S') ++ans;
                }  

                if(i + 3 < n && j + 3 < m) {
                    if(inputs[i + 1][j + 1] == 'M' && inputs[i + 2][j + 2] == 'A' && inputs[i + 3][j + 3] == 'S') ++ans;
                }

                if(i + 3 < n && j - 3 >= 0) {
                    if(inputs[i + 1][j - 1] == 'M' && inputs[i + 2][j - 2] == 'A' && inputs[i + 3][j - 3] == 'S') ++ans;
                }

                if(i - 3 >= 0 && j + 3 < m) {
                    if(inputs[i - 1][j + 1] == 'M' && inputs[i - 2][j + 2] == 'A' && inputs[i - 3][j + 3] == 'S') ++ans;
                }

                if(i - 3 >= 0 && j - 3 >= 0) {
                    if(inputs[i - 1][j - 1] == 'M' && inputs[i - 2][j - 2] == 'A' && inputs[i - 3][j - 3] == 'S') ++ans;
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