#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/21
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int n, m, si, sj, steps;
std::vector<std::vector<bool>> vis;
std::map<std::pair<int, int>, int> points;
std::vector<std::string> input;

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    std::string s;
    while(std::getline(std::cin, s)) {
        input.push_back(s);
    }

    n = input.size();
    m = input[0].size();
    vis.resize(n, std::vector<bool>(m));

    si = -1, sj = -1;
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(input[i][j] == 'S') {
                si = i;
                sj = j;
                break;
            }
        }
        if(si != -1) break;
    }

    steps = 64;

    std::queue<std::tuple<int, int, int>> bfs;
    bfs.push({si, sj, 0});

    while(!bfs.empty()) {
        auto [i, j, dist] = bfs.front();
        bfs.pop();

        if(i < 0 || i >= n || j < 0 || j >= m 
        || (input[i][j] == '#') || vis[i][j]) continue;

        vis[i][j] = true;
        points[{i, j}] = dist;

        bfs.push({i + 1, j, dist + 1});
        bfs.push({i - 1, j, dist + 1});
        bfs.push({i, j - 1, dist + 1});
        bfs.push({i, j + 1, dist + 1});
    }

    for(auto [id, dist] : points) {
        int i = id.first;
        int j = id.second;
        if((dist <= steps) && (dist % 2 == 0)) {
            input[i][j] = 'O';
            ans++;
        }
    }

    for(auto ip : input) {
        std::cout << ip << '\n';
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}