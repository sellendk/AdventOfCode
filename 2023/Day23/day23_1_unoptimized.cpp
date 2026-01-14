#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/23
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt
    
std::vector<std::string> trail;
std::vector<std::vector<bool>> vis;
std::set<int> steps;
int n, m;

void dfs(int i, int j, int dist, std::unordered_set<int> vis) {
    int id = i * m + j;
    if(i < 0 || i >= n || j < 0 || j >= m || trail[i][j] == '#' 
    || vis.find(id) != vis.end()) {
        return;
    }

    if(i == n - 1 && j == m - 2) {
        steps.insert(dist);
        return;
    }

    vis.insert(id);

    if(trail[i][j] == '<') dfs(i, j - 1, dist + 1, vis);
    else if(trail[i][j] == '>') dfs(i, j + 1, dist + 1, vis);
    else if(trail[i][j] == 'v') dfs(i + 1, j, dist + 1, vis);
    else if(trail[i][j] == '^') dfs(i - 1, j, dist + 1, vis);
    else if(trail[i][j] = '.') {
        dfs(i - 1, j, dist + 1, vis);
        dfs(i + 1, j, dist + 1, vis);
        dfs(i, j - 1, dist + 1, vis);
        dfs(i, j + 1, dist + 1, vis);
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;

    std::string s;
    while(std::getline(std::cin, s)) {
        trail.push_back(s);
    }

    n = trail.size();
    m = trail[0].size();
    vis.clear();
    vis.resize(n, std::vector<bool>(m));

    dfs(0, 1, 0, {});


    ans = *steps.rbegin();
    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}