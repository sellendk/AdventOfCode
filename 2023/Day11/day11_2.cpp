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
    long long ans = 0;

    std::vector<std::string> u;
    std::vector<std::pair<long long, long long>> g;
    std::set<int> rows, cols;
    for(int i = 0; i < n; ++i) rows.insert(i);
    for(int j = 0; j < m; ++j) cols.insert(j);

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

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(u[i][j] == '#') {
                g.push_back({i, j});
            }
        }
    }

    int sz = g.size();
    long long expansion = 1000000;
    for(int i = 0; i < sz - 1; ++i) {
        for(int j = i + 1; j < sz; ++j) {
            int num_exp = 0;
            long long l = std::min(g[i].first, g[j].first);
            long long r = std::max(g[i].first, g[j].first);
            for(long long k = l; k <= r; ++k) {
                if(rows.find(k) != rows.end()) num_exp++;
            }
            long long sum = r - l + num_exp * (expansion - 1);

            num_exp = 0;
            l = std::min(g[i].second, g[j].second);
            r = std::max(g[i].second, g[j].second);
            for(long long k = l; k <= r; ++k) {
                if(cols.find(k) != cols.end()) num_exp++;
            }
            sum += r - l + num_exp * (expansion - 1);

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