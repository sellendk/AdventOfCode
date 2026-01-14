#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/11
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long n = 140;
    long long m = 140;
    long long tt = n;
    long long ans = 0;

    std::vector<std::string> u;
    std::vector<std::pair<long long, long long>> g;
    std::set<int> rows, cols;
    for(int i = 0; i < n; ++i) {   
        rows.insert(i);
    }
    for(int j = 0; j < m; ++j) {
        cols.insert(j);
    }

    for(int i = 0; i < n; ++i) {
        std::string s;
        std::cin >> s;
        u.push_back(s);

        for(int j = 0; j < m; ++j) {
            if(s[j] == '#') {
                rows.erase(i);
                cols.erase(j);
            }
        }
    }

    // expand
    std::string exp(m, '.');
    for(auto it = rows.rbegin(); it != rows.rend(); ++it) {
        u.insert(u.begin() + (*it), exp);
    }

    n = u.size();

    for(auto it = cols.rbegin(); it != cols.rend(); ++it) {
        for(int i = 0; i < n; ++i) {
            u[i].insert(u[i].begin() + (*it), '.');
        }
    }

    m = u[0].size();

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(u[i][j] == '#') {
                g.push_back({i, j});
            }
        }
    }

    int sz = g.size();
    for(int i = 0; i < sz - 1; ++i) {
        for(int j = i + 1; j < sz; ++j) {
            long long sum = std::abs(g[i].first - g[j].first) + std::abs(g[i].second - g[j].second);
            ans += sum;
        }
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}