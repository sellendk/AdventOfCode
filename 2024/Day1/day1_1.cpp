#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/1
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    std::string s;
    std::vector<std::vector<int>> inputs(2);

    while(std::getline(std::cin, s)) {
        auto pos = s.find(' ');

        inputs[0].push_back(std::stoi(s.substr(0, pos)));
        inputs[1].push_back(std::stoi(s.substr(pos + 1, std::string::npos)));
    }

    std::sort(inputs[0].begin(), inputs[0].end());
    std::sort(inputs[1].begin(), inputs[1].end());

    int n = inputs[0].size();
    for(int i = 0; i < n; ++i) {
        ans += (long long)(std::abs(inputs[0][i] - inputs[1][i]));
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}