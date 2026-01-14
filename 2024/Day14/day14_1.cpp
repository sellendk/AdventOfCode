#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/14
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

const int N = 103;
const int M = 101;

const int N2 = N / 2;
const int M2 = M / 2;

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::vector<long long>> inputs;
    while(std::getline(std::cin, s)) {
        inputs.push_back({});
        s.push_back(' ');

        int n = s.length();
        std::string tmp = "";

        for(int i = 0; i < n; ++i) {
            if( ('0' <= s[i] && s[i] <= '9') || s[i] == '-') {
                tmp += s[i];
            } else {
                if(!tmp.empty()) inputs.back().push_back(std::stoll(tmp));
                tmp = "";
            }
        }
    }

    int n = inputs.size();

    std::vector<std::vector<long long>> grid(N, std::vector<long long>(M));

    for(int i = 0; i < n; ++i) {
        int x = inputs[i][0] + 100LL * inputs[i][2];
        int y = inputs[i][1] + 100LL * inputs[i][3];

        x = ((x % M) + M) % M;
        y = ((y % N) + N) % N;

        ++grid[y][x];
    }

    long long q1 = 0, q2 = 0, q3 = 0, q4 = 0;

    for(int i = 0; i < N2; ++i) {
        for(int j = 0; j < M2; ++j) {
            q1 += grid[i][j];
            q2 += grid[i + N2 + 1][j];
            q3 += grid[i][j + M2 + 1];
            q4 += grid[i + N2 + 1][j + M2 + 1];
        }
    }

    debug(q1, q2, q3, q4);

    ans = q1 * q2 * q3 * q4;

    
    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}