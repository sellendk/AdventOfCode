#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/9
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int fac(int n) {
    int ret = 1;

    for(int i = 2; i <= n; ++i) {
        ret *= i;
    }


    return ret;
}

long long routeDistance(
    const std::vector<int>& route,
    const std::vector<std::vector<int>>& dists
) {
    long long dist = 0;

    for(int i = 1; i < 8; ++i) {
        dist += dists[route[i - 1]][route[i]];
    }


    return dist;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = LLONG_MAX;
    
    std::string s;
    std::unordered_map<std::string, int> ids;
    int id = 0;

    int n = 8;
    std::vector<std::vector<int>> dists(n, std::vector<int>(n));
    
    while(std::getline(std::cin, s)) {
        auto p1 = s.find(' ');
        auto p2 = s.find(' ', p1 + 1);
        auto p3 = s.find('=');

        auto l = s.substr(0, p1);
        auto r = s.substr(p2 + 1, p3 - p2 - 2);
        int dist = std::stoi(s.substr(p3 + 1, std::string::npos));

        if(ids.find(l) == ids.end()) ids[l] = id++;
        if(ids.find(r) == ids.end()) ids[r] = id++;

        dists[ids[l]][ids[r]] = dist;
        dists[ids[r]][ids[l]] = dist;
    }

    std::vector<int> route(n);
    std::iota(route.begin(), route.end(), 0);

    int mx = fac(n);

    for(int i = 0; i < mx; ++i) {
        std::next_permutation(route.begin(), route.end());
        ans = std::min(ans, routeDistance(route, dists));
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}