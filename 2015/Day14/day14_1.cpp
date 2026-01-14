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

    std::vector<std::vector<int>> ps(9);
    for(int i = 0; i < 9; ++i) {
        auto [speed, burst, rest] = info[i];
        int ttl = burst + rest;

        ps[i].resize(ttl + 1);

        for(int j = 1; j <= burst; ++j) {
            ps[i][j] = ps[i][j - 1] + speed;
        }

        for(int j = burst + 1; j <= ttl; ++j) {
            ps[i][j] = ps[i][j - 1];
        }
    }

    int time = 2503;
    for(int i = 0; i < 9; ++i) {
        auto [speed, burst, rest] = info[i];
        int ttl = burst + rest;
        int full = time / ttl;
        int mod = time % ttl;

        ans = std::max(ans, 1LL * full * ps[i][burst] + ps[i][mod]);
    }
    

    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}