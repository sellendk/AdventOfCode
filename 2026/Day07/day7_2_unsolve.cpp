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

    while (std::getline(ss, token, delimiter)) {
        while(!token.empty() && token.back() == ' ') token.pop_back();
        while(!token.empty() && token[0] == ' ') token = token.substr(1, token.length());
        result.push_back(token);
    }

    return result;
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    std::string s;

    std::unordered_map<std::string, std::pair<int, int>> coord;
    std::unordered_multimap<std::string, std::tuple<int, int, std::string>> diff;
    std::unordered_multimap<std::string, std::pair<std::string, std::string>> between;

    while(std::getline(std::cin, s)) {
        auto split = stripAndSplit(s, ' ');
        int n = split.size();

        if(s.contains("between")) {
            between.insert({split[0], { split[n - 3], split[n - 1] } });

        } else if(s.contains("from")) {
            auto lr = stripAndSplit(split[n - 3], ',');
            diff.insert({ split[0], { std::stoi(lr[0]), std::stoi(lr[1]), split[n - 1] } });
            //diff.insert({ split[n - 1], { -std::stoi(lr[0]), -std::stoi(lr[1]), split[0] } });
        } else {
            auto lr = stripAndSplit(split[n - 1], ',');
            coord.insert({ split[0], { std::stoi(lr[0]), std::stoi(lr[1]) } });
        }
    }


    bool iterate = true;
    while(iterate) {
        iterate = false;

        for(const auto& [s, tpl] : between) {
            auto [l, r] = tpl;

            auto si = coord.find(s);
            auto li = coord.find(l);
            auto ri = coord.find(r);

            int sb = si == coord.end();
            int lb = li == coord.end();
            int rb = ri == coord.end();

            if(sb + lb + rb == 2) {
                if(lb && rb) {
                    iterate = true;

                    auto [lx, ly] = coord[l];
                    auto [rx, ry] = coord[r];

                    int x = (lx + rx) / 2;
                    int y = (ly + ry) / 2;

                    coord[s] = { x, y };
                }

                if(lb && sb) {
                    iterate = true;

                    auto [lx, ly] = coord[l];
                    auto [sx, sy] = coord[s];

                    int dx = sx - lx;
                    int dy = sy - ly;

                    coord[r] = { sx + dx, sy + dy };
                }

                if(rb && sb) {
                    iterate = true;

                    auto [rx, ry] = coord[r];
                    auto [sx, sy] = coord[s];

                    int dx = sx - rx;
                    int dy = sy - ry;

                    coord[l] = { sx + dx, sy + dy };
                }
            }
        }

        for(const auto& [s, tpl] : diff) {
            // TODO: go both directions
            // if one of them is in coords, then the other can be computed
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

    std::unordered_set<std::string> tst;
    tst.insert("X");
    
    iterate = true;
    while(iterate) {
        iterate = false;

        for(const auto& [s, p] : between) {
            auto [l, r] = p;
            if(
                tst.find(s) != tst.end() ||
                tst.find(l) != tst.end() ||
                tst.find(r) != tst.end()
            ) {
                if(
                    tst.find(s) == tst.end() || 
                    tst.find(l) == tst.end() || 
                    tst.find(r) == tst.end()
                ) {
                    iterate = true;
                    tst.insert(s);
                    tst.insert(l);
                    tst.insert(r);
                    std::cout << s << " is between " << l << " and " << r << '\n';
                }
            }
        }

        for(const auto& [s, t] : diff) {
            auto [dx, dy, dst] = t;

            if(
                tst.find(s) != tst.end() ||
                tst.find(dst) != tst.end()
            ) {
                if(
                    tst.find(s) == tst.end() ||
                    tst.find(dst) == tst.end()
                ) {
                    iterate = true;
                    tst.insert(s);
                    tst.insert(dst);
                    std::cout << s << " is x, y from " << dst << '\n';
                }
            }
        }
    }

    std::cout << "X is at " << coord["X"].first << ' ' << coord["X"].second << '\n';
    std::cout << "S is at " << coord["S"].first << ' ' << coord["S"].second << '\n';
    std::cout << "SHOVEL is at " << coord["SHOVEL"].first << ' ' << coord["SHOVEL"].second << '\n';


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}