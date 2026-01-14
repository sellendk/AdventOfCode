#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/14
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;
    
    while(std::getline(std::cin, s)) {
        break;
    }

    std::vector<std::tuple<int, int, int>> info(9);
    info[0] = {  8,  8,  53 };
    info[1] = { 13,  4,  49 };
    info[2] = { 20,  7, 132 };
    info[3] = { 12,  4,  43 };
    info[4] = {  9,  5,  38 };
    info[5] = { 10,  4,  37 };
    info[6] = {  3, 37,  76 };
    info[7] = {  9, 12,  97 };
    info[8] = { 37,  1,  36 };
    // info["Vixen"]   = {  8,  8,  53 };
    // info["Blitzen"] = { 13,  4,  49 };
    // info["Rudolph"] = { 20,  7, 132 };
    // info["Cupid"]   = { 12,  4,  43 };
    // info["Donner"]  = {  9,  5,  38 };
    // info["Dasher"]  = { 10,  4,  37 };
    // info["Comet"]   = {  3, 37,  76 };
    // info["Prancer"] = {  9, 12,  97 };
    // info["Dancer"]  = { 37,  1,  36 };

    int time = 2503;

    std::vector<std::pair<int, int>> cnt(9);
    std::vector<int> dist(10);
    std::vector<int> points(10);
    dist[9] = -1;
    
    for(int i = 0; i < 9; ++i) {
        auto [speed, burst, rest] = info[i];
        cnt[i] = { speed, burst };
    }
    
    for(int i = 0; i < time; ++i) {
        std::vector<int> leader = { 9 };

        for(int j = 0; j < 9; ++j) {
            auto& [s, c] = cnt[j];
            dist[j] += s;

            if(dist[j] > dist[leader.back()]) {
                leader.clear();
                leader.push_back(j);
            } else if(dist[j] == dist[leader.back()]) {
                leader.push_back(j);
            }

            if(--c == 0) {
                auto [speed, burst, rest] = info[j];
                if(s) cnt[j] = { 0, rest };
                else cnt[j] = { speed, burst };
            }
        }

        for(auto l : leader) ++points[l];
    }

    debugv(dist, points);
    ans = *std::max_element(points.begin(), points.end());
    

    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}