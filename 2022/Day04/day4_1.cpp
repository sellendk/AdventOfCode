#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/4
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    
    while(std::getline(std::cin, s)) {
        auto pos1 = s.find('-');
        auto pos2 = s.find(',');
        auto pos3 = s.find('-', pos2);

        int l1 = std::stoi(s.substr(0, pos1));
        int r1 = std::stoi(s.substr(pos1 + 1, pos2 - pos1 - 1));
        int l2 = std::stoi(s.substr(pos2 + 1, pos3 - pos2 - 1));
        int r2 = std::stoi(s.substr(pos3 + 1, std::string::npos));

        debug(l1, r1, l2, r2);

        if(l1 <= l2 && r2 <= r1) ++ans;
        else if(l2 <= l1 && r1 <= r2) ++ans;
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}