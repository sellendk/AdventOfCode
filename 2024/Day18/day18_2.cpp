#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/18
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int dy[] = { -1, 0, 1,  0 };
int dx[] = {  0, 1, 0, -1 };

const int N = 70;

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    using t3i = std::tuple<int, int, int>;

    std::string s;
    std::vector<std::pair<int, int>> coords;

    while(std::getline(std::cin, s)) {
        auto pos = s.find(',');
        int x = std::stoi(s.substr(0, pos));
        int y = std::stoi(s.substr(pos + 1, std::string::npos));
        coords.push_back({y, x});
    }
    

    int l = 0, r = coords.size() - 1;
    
    while(l <= r) {
        int m = (l + r) / 2;
        std::vector<std::vector<bool>> grid(N + 1, std::vector<bool>(N + 1));

        for(int i = 0; i <= m; ++i) {
            auto [y, x] = coords[i];
            grid[y][x] = true;
        }

        std::vector<std::vector<int>> dist(N + 1, std::vector<int>(N + 1, INT_MAX));
        std::priority_queue<t3i, std::vector<t3i>, std::greater<t3i>> pq;
        pq.push({0, 0, 0});

        while(!pq.empty()) {
            auto [d, i, j] = pq.top();
            pq.pop();

            if(i == N && j == N) break;

            for(int k = 0; k < 4; ++k) {
                int ik = i + dy[k];
                int jk = j + dx[k];
                int dk = d + 1;

                if(ik >= 0 && jk >= 0 && ik <= N && jk <= N && !grid[ik][jk] && dk < dist[ik][jk]) {
                    dist[ik][jk] = dk;
                    pq.push({dk, ik, jk});
                }
            }
        }

        if(dist[N][N] == INT_MAX) {
            debug(l, r, m, coords[m], dist[N][N]);
            r = m - 1;
        } else {
            debug(l, r, m, coords[m], dist[N][N]);
            l = m + 1;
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