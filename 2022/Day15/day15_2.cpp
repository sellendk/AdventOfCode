#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/15
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int manhattanDistance(
    const std::pair<int, int>& s,
    const std::pair<int, int>& b
) {
    return std::abs(s.first - b.first) + std::abs(s.second - b.second);
}

bool isBeacon(
    int i,
    int j,
    const std::vector<std::pair<int, int>>& beacons
) {
    for(auto [x, y] : beacons) {
        if(x == j && y == i) return true;
    }


    return false;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;
    std::vector<std::pair<int, int>> sensors;
    std::vector<std::pair<int, int>> beacons;
    std::vector<int> dists;
    
    while(std::getline(std::cin, s)) {
        auto pos1 = s.find('=');
        auto pos2 = s.find('=', pos1 + 1);
        auto pos3 = s.find(':');

        sensors.push_back({
            std::stoi(s.substr(pos1 + 1, pos2 - pos1 - 4)),
            std::stoi(s.substr(pos2 + 1, pos3 - pos2 - 1)),
        });

        pos1 = s.find('=', pos3);
        pos2 = s.find('=', pos1 + 1);

        beacons.push_back({
            std::stoi(s.substr(pos1 + 1, pos2 - pos1 - 4)),
            std::stoi(s.substr(pos2 + 1, std::string::npos))
        });

        dists.push_back(manhattanDistance(sensors.back(), beacons.back()));
    }

    int n = sensors.size();

    // debugv(sensors.size(), beacons.size(), sensors, beacons);

    long long mx = 4000000LL;

    for(long long j = 0; j <= mx; ++j) {
        std::vector<std::pair<long long, long long>> intervals;

        for(int k = 0; k < n; ++k) {
            long long diff = dists[k] - std::abs(sensors[k].first - j);
            if(diff < 0) continue;

            intervals.push_back({
                std::max(0LL, sensors[k].second - diff), 
                std::min(mx, sensors[k].second + diff)
            });
        }

        int sz = intervals.size();

        std::sort(intervals.begin(), intervals.end());
        long long l = intervals[0].second;

        for(int k = 1; k < sz; ++k) {
            if(l + 1LL < intervals[k].first) {
                debug(j, l + 1LL);
                ans = j * mx + l + 1LL;
                break;
            }

            l = std::max(l, intervals[k].second);
        }

        if(ans) break;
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