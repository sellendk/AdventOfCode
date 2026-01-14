#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/16
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

std::vector<std::string> contraption;
std::vector<std::vector<std::set<std::pair<int, int>>>> vis;
long long ans, tmp, n, m;
std::pair<int, int> dir[4] = {
    {0, -1},
    {1, 0},
    {0, 1},
    {-1, 0}
};

void dfs(int i, int j, std::pair<int, int> cd) {
    if(i < 0 || i >= n || j < 0 || j >= m) return;
    if(vis[i][j].find(cd) != vis[i][j].end()) return;

    if(vis[i][j].empty()) tmp++;
    vis[i][j].insert(cd);


    if(contraption[i][j] == '\\') {
        if(cd == dir[0]) dfs(i, j - 1, dir[3]);
        if(cd == dir[1]) dfs(i + 1, j, dir[2]);
        if(cd == dir[2]) dfs(i, j + 1, dir[1]);
        if(cd == dir[3]) dfs(i - 1, j, dir[0]);
    } else if(contraption[i][j] == '/') {
        if(cd == dir[0]) dfs(i, j + 1, dir[1]);
        if(cd == dir[1]) dfs(i - 1, j, dir[0]);
        if(cd == dir[2]) dfs(i, j - 1, dir[3]);
        if(cd == dir[3]) dfs(i + 1, j, dir[2]);
    } else if(contraption[i][j] == '-') {
        if(cd == dir[1] || cd == dir[3]) {
            dfs(i, j + cd.first, cd);
        }
        else {
            dfs(i, j + 1, dir[1]);
            dfs(i, j - 1, dir[3]);
        }
    } else if(contraption[i][j] == '|') {
        if(cd == dir[0] || cd == dir[2]) {
            dfs(i + cd.second, j, cd);
        }
        else {
            dfs(i - 1, j, dir[0]);
            dfs(i + 1, j, dir[2]);
        }
    } else if(contraption[i][j] == '.') {
        dfs(i + cd.second, j + cd.first, cd);
    }
}

void reset() {
    tmp = 0;
    vis.clear();
    vis.resize(n, std::vector<std::set<std::pair<int, int>>>(m));
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    ans = 0, tmp = 0;

    std::string s;

    while(std::getline(std::cin, s)) {
        if(s == "") break;
        contraption.push_back(s);
    }

    n = contraption.size();
    m = contraption[0].size();
    vis.resize(n, std::vector<std::set<std::pair<int, int>>>(m));

    for(int i = 1; i < n - 1; ++i) {
        reset(); dfs(i, 0, dir[1]); ans = std::max(ans, tmp);
        reset(); dfs(i, m - 1, dir[3]); ans = std::max(ans, tmp);
    }

    for(int j = 1; j < m - 1; ++j) {
        reset(); dfs(0, j, dir[2]); ans = std::max(ans, tmp);
        reset(); dfs(n - 1, j, dir[0]); ans = std::max(ans, tmp);
    }

    reset(); dfs(0, 0, dir[1]); ans = std::max(ans, tmp);
    reset(); dfs(0, 0, dir[2]); ans = std::max(ans, tmp);
    reset(); dfs(0, m - 1, dir[3]); ans = std::max(ans, tmp);
    reset(); dfs(0, m - 1, dir[2]); ans = std::max(ans, tmp);
    reset(); dfs(n - 1, 0, dir[1]); ans = std::max(ans, tmp);
    reset(); dfs(n - 1, 0, dir[0]); ans = std::max(ans, tmp);
    reset(); dfs(n - 1, m - 1, dir[3]); ans = std::max(ans, tmp);
    reset(); dfs(n - 1, m - 1, dir[0]); ans = std::max(ans, tmp);


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}