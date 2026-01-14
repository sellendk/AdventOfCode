#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/16
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int dy[] = { -1, 0, 1,  0 };
int dx[] = {  0, 1, 0, -1 };
long long score[] = { 1LL, 1001LL };
int cnt = 0;

long long getHash(int i, int j) {
    return ((long long)i << 32) | (long long)j;
}

// too slow for the input, even with memoization
void dfs(
    int i, 
    int j, 
    int dir, 
    long long s, 
    std::vector<std::string>& grid,
    std::vector<std::pair<int, int>>& tiles,
    std::unordered_set<long long>& seats,
    long long ans
) {
    if(grid[i][j] == 'E') {
        debug(i, j);
        for(auto [ti, tj] : tiles) seats.insert(getHash(ti, tj));
        return;
    }

    if(s >= ans) return;

    grid[i][j] = '#';

    for(int k = -1; k <= 1; ++k) {
        int dk = ((dir + k) + 4) % 4;
        int ik = i + dy[dk];
        int jk = j + dx[dk];

        if(grid[ik][jk] != '#') {
            tiles.push_back({ik, jk});
            dfs(ik, jk, dk, s + score[(int)(dk != dir)], grid, tiles, seats, ans);
            tiles.pop_back();
        }
    }

    grid[i][j] = '.';
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = LLONG_MAX;
    
    std::string s;
    std::vector<std::string> inputs, backup;
    while(std::getline(std::cin, s)) {
        inputs.push_back(s);
    }

    int n = inputs.size();
    backup = inputs;

    std::vector<std::vector<long long>> memo(n + 1, std::vector<long long>(n + 1, LLONG_MAX));

    using tll = std::tuple<long long, long long, long long, long long, std::vector<std::pair<int, int>>>;
    std::priority_queue<tll, std::vector<tll>, std::greater<tll>> pq;

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) {
            if(inputs[i][j] == 'S') {
                //dfs(i, j, 1, 0LL, inputs, memo, ans);
                pq.push({0LL, i, j, 1, {{i, j}}});
            }
        }
    }

    inputs = backup;
    std::unordered_set<long long> seats;
    std::vector<std::pair<int, int>> tiles;

    //inputs[11][2] = '#';

    // dijkstra
    while(!pq.empty()) {
        auto [s, i, j, dir, t] = pq.top();
        pq.pop();

        if(ans < LLONG_MAX) {
            debug(s, i, j);
            //debug(t);
        }
        if(s > ans) break;

        if(inputs[i][j] == 'E') {
            for(auto [ti, tj] : t) {
                seats.insert(getHash(ti, tj));
                //debug(ti, tj);
            }
            ans = s;
            debug(s, i, j);
            continue;
        }

        if(ans < LLONG_MAX) {
            debug(i, j);
            break;
        }

        //if(memo[i][j] <= s) continue;
        //inputs[i][j] = '#';

        for(int k = -1; k <= 1; ++k) {
            int dk = ((dir + k) + 4) % 4;
            int ik = i + dy[dk];
            int jk = j + dx[dk];
            long long sk = s + score[(int)(dk != dir)];

            if(inputs[ik][jk] != '#' && memo[ik][jk] >= sk - 1000) {
                memo[ik][jk] = sk;
                t.push_back({ik, jk});
                pq.push({sk, ik, jk, dk, t});
                t.pop_back();
            }
        }
    }

    // now we know the best paths score
    // this should make dfs siginificantly faster

    // inputs = backup;
    // std::unordered_set<long long> seats;
    // std::vector<std::pair<int, int>> tiles;

    // for(int i = 0; i < n; ++i) {
    //     for(int j = 0; j < n; ++j) {
    //         if(inputs[i][j] == 'S') {
    //             dfs(i, j, 1, 0LL, inputs, tiles, seats, ans);
    //         }
    //     }
    // }

    debug(seats.size());

    
    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}