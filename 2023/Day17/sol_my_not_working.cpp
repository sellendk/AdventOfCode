#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/17
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

using VI = std::vector<int>;
using VVI = std::vector<VI>;
using VVVI = std::vector<VVI>;
using VVVVI = std::vector<VVVI>;
using t5i = std::tuple<int, int, int, int, int>;

int n, m;
std::vector<std::string> graph;

int dx[] = {0, 1, 0, -1};
int dy[] = {-1, 0, 1, 0};
int op[] = {2, 3, 0, 1};

VVVVI dijkstra() {
    VVVVI dist(n, VVVI(m, VVI(4, VI(11, INT_MAX))));
    std::priority_queue<t5i, std::vector<t5i>, std::greater<t5i>> mnq;

    for(int i = 0; i < 4; ++i) {
        dist[0][0][i][0] = 0;
        mnq.push({0, 0, 0, i, 0});
    }

    while(!mnq.empty()) {
        auto [d, i, j, prv, cnt] = mnq.top();

        mnq.pop();

        if(d > dist[i][j][prv][cnt]) continue;

        for(int k = 0; k < 4; ++k) {
            int cnti = cnt;
            if(k == op[prv]) continue;
            if(cnt >= 3 && prv == k) continue;

            int ex = j + dx[k];
            int ey = i + dy[k];

            if(ex < 0 || ex >= m || ey < 0 || ey >= n) continue;

            int w = dist[i][j][prv][cnti] + (int)(graph[ey][ex] - '0');
            if(prv == k) {cnti++;}
            else {cnti = 1;}
            if(w < dist[ey][ex][k][cnti]) {
                dist[ey][ex][k][cnti] = w;
                mnq.push( {w, ey, ex, k, cnt} );
            }
        }
    }


    return dist;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    int ans = INT_MAX;
    
    std::string s;
    while(std::getline(std::cin, s)) {
        graph.push_back(s);
    }

    n = graph.size();
    m = graph[0].size();

    auto dists = dijkstra();

    debug("lol");

    for(int d = 0; d < 4; ++d) {
        for(int s = 0; s <= 3; ++s) {
            ans = std::min(ans, dists[n - 1][m - 1][d][s]);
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