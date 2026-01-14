#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/12
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::string> grid;

    int si = 0, sj = 0;
    int ei = 0, ej = 0;

    while(std::getline(std::cin, s)) {
        int j = 0;
        for(auto c : s) {
            if(c == 'S') {
                si = grid.size();
                sj = j;
            }

            if(c == 'E') {
                ei = grid.size();
                ej = j;
            }

            ++j;
        }

        grid.push_back(s);
    }

    int n = grid.size();
    int m = grid[0].size();

    grid[si][sj] = 'a';
    grid[ei][ej] = 'z';

    std::vector<std::vector<bool>> vis(n, std::vector<bool>(m));
    vis[si][sj] = true;
    
    using t3i = std::tuple<int, int, int>;
    std::priority_queue<t3i, std::vector<t3i>, std::greater<t3i>> pq;
    pq.push({0, si, sj});
    
    while(!pq.empty()) {
        auto [c, i, j] = pq.top();
        pq.pop();

        if(i == ei && j == ej) {
            ans = c;
            break;
        }

        if(i + 1 < n && grid[i + 1][j] - 1 <= grid[i][j] && !vis[i + 1][j]) {
            vis[i + 1][j] = true;
            pq.push({c + 1, i + 1, j});
        }

        if(i - 1 >= 0 && grid[i - 1][j] - 1 <= grid[i][j] && !vis[i - 1][j]) {
            vis[i - 1][j] = true;
            pq.push({c + 1, i - 1, j});
        }

        if(j + 1 < m && grid[i][j + 1] - 1 <= grid[i][j] && !vis[i][j + 1]) {
            vis[i][j + 1] = true;
            pq.push({c + 1, i, j + 1});
        }

        if(j - 1 >= 0 && grid[i][j - 1] - 1 <= grid[i][j] && !vis[i][j - 1]) {
            vis[i][j - 1] = true;
            pq.push({c + 1, i, j - 1});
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