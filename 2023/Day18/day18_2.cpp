#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/18
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    long long x = 0, y = 0;

    std::vector<std::pair<long long, long long>> prm = {{0, 0}};
    std::string s;
    while(std::getline(std::cin, s)) {
        std::vector<std::string> plan;
        while(!s.empty()) {
            auto pos = s.find(' ');
            if(pos != std::string::npos) plan.push_back(s.substr(0, pos));
            else {
                plan.push_back(s);
                break;
            }
            s.erase(0, pos + 1);
        }

        plan.back().erase(0, 1);
        plan.back().erase(0, 1);
        plan.back().pop_back();

        std::string hex = "0x" + plan[2].substr(0, 5);
        long long steps = std::strtol(hex.c_str(), NULL, 16);
        int dir = plan[2].back() - '0';

        if(dir == 3) y -= steps;
        if(dir == 0) x += steps;
        if(dir == 1) y += steps;
        if(dir == 2) x -= steps;

        prm.push_back({x, y});
    }

    int sz = prm.size();
    long long crr = 0;
    long long perimeter = 0;
    for(int i = 1; i < sz; ++i) {
        long long tmp = prm[i - 1].first * prm[i].second - prm[i].first * prm[i - 1].second;
        crr += tmp;
        crr += std::abs(prm[i - 1].first - prm[i].first) + std::abs(prm[i - 1].second - prm[i].second);
    }

    ans = std::abs(crr) / 2 + 1;


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}