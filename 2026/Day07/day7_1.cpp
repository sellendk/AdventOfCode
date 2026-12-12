#include <bits/stdc++.h>
#include <thread>
// #ifdef LOCAL
// #include <cpinc/debug.h>
// #else
// #define debug(...)
// #define debugv(...)
// #endif

// https://adventofcode.com/2026/day/7
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

constexpr inline long long binom(long long n, long long k) noexcept
{
    return
      (        k> n  )? 0 :          // out of range
      (k==0 || k==n  )? 1 :          // edge
      (k==1 || k==n-1)? n :          // first
      (     k+k < n  )?              // recursive:
      (binom(n-1,k-1) * n)/k :       //  path to k=1   is faster
      (binom(n-1,k) * n)/(n-k);      //  path to k=n-1 is faster
}

std::vector<std::string> stripAndSplit(const std::string& str, char delimiter) {
    std::vector<std::string> result;
    std::stringstream ss(str);
    std::string token;

    while (std::getline(ss, token, delimiter))
        result.push_back(token);

    return result;
}



int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    std::string s;

    std::unordered_map<std::string, std::pair<int, int>> coord;
    std::unordered_map<std::string, std::tuple<int, int, std::string>> diff;
    std::unordered_map<std::string, std::pair<std::string, std::string>> between;

    while(std::getline(std::cin, s)) {
        auto split = stripAndSplit(s, ' ');
        int n = split.size();

        if(s.contains("between")) {
            between[split[0]] = { split[n - 3], split[n - 1] };
        } else if(s.contains("from")) {
            auto lr = stripAndSplit(split[n - 3], ',');
            diff[split[0]] = { std::stoi(lr[0]), std::stoi(lr[1]), split[n - 1] };
        } else {
            auto lr = stripAndSplit(split[n - 1], ',');
            coord[split[0]] = { std::stoi(lr[0]), std::stoi(lr[1]) };
        }
    }


    bool iterate = true;
    while(iterate) {
        iterate = false;

        for(const auto& [s, tpl] : between) {
            if(coord.find(s) == coord.end()) {
                auto [l, r] = tpl;
                if(coord.find(l) != coord.end() && coord.find(r) != coord.end()) {
                    iterate = true;

                    auto [lx, ly] = coord[l];
                    auto [rx, ry] = coord[r];

                    int x = (lx + rx) / 2;
                    int y = (ly + ry) / 2;

                    coord[s] = { x, y };
                }
            }
        }

        for(const auto& [s, tpl] : diff) {
            if(coord.find(s) == coord.end()) {
                auto [dx, dy, from] = tpl;
                if(coord.find(from) != coord.end()) {
                    iterate = true;

                    auto [fx, fy] = coord[from];

                    int x = fx + dx;
                    int y = fy + dy;

                    coord[s] = { x, y };
                }
            }
        }
    }

    std::cout << coord["SHOVEL"].first << ' ' << coord["SHOVEL"].second << '\n';


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}