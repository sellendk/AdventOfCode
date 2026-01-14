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

std::vector<std::vector<int>> lagoon;
int n, m;

void dfs(int i, int j) {
    if(i < 0 || i >= n || j < 0 || j >= m || lagoon[i][j]) return;

    lagoon[i][j] = 2;
    dfs(i - 1, j);
    dfs(i, j + 1);
    dfs(i + 1, j);
    dfs(i, j - 1);
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    int x = 0, y = 0;
    int mn_n = 0, mn_m = 0;
    int mx_n = 0, mx_m = 0;
    std::string s;
    std::vector<std::vector<std::string>> plans;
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
        plan.back().pop_back();
        plans.push_back(plan);

        int steps = std::stoi(plan[1]);
        if(plan[0] == "U") y -= steps;
        if(plan[0] == "R") x += steps;
        if(plan[0] == "D") y += steps;
        if(plan[0] == "L") x -= steps;
        mn_n = std::min(mn_n, y);
        mx_n = std::max(mx_n, y);
        mn_m = std::min(mn_m, x);
        mx_m = std::max(mx_m, x);
    }

    n = mx_n - mn_n + 1;
    m = mx_m - mn_m + 1;
    lagoon.resize(n, std::vector<int>(m));
    x = -mn_m, y = -mn_n;
    lagoon[x][y] = 1;
    for(auto plan : plans) {
        int steps = std::stoi(plan[1]);

        if(plan[0] == "U") {
            for(int i = 1; i <= steps; ++i) {
                lagoon[--y][x] = 1;
            }
        }
        if(plan[0] == "R") {
            for(int i = 1; i <= steps; ++i) {
                lagoon[y][++x] = 1;
            }
        }
        if(plan[0] == "D") {
            for(int i = 1; i <= steps; ++i) {
                lagoon[++y][x] = 1;
            }
        }
        if(plan[0] == "L") {
            for(int i = 1; i <= steps; ++i) {
                lagoon[y][--x] = 1;
            }
        }
    }

    for(int i = 0; i < n; ++i) dfs(i, 0);
    for(int i = 0; i < n; ++i) dfs(i, m - 1);
    for(int j = 0; j < m; ++j) dfs(0, j);
    for(int j = 0; j < m; ++j) dfs(n - 1, j);

    ans = n * m;
    for(auto l : lagoon) {
        for(auto li : l) {
            if(li == 2) ans--;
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