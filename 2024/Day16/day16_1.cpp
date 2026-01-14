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

bool dfs(
    int i, 
    int j, 
    int dir, 
    long long s, 
    std::vector<std::string>& grid, 
    std::vector<std::vector<long long>>& memo,
    long long& ans
) {
    if(grid[i][j] == 'E') {
        ans = std::min(ans, s);
        memo[i][j] = std::min(memo[i][j], ans);
        //debug(++cnt, s, ans);
        return true;
    }

    if(memo[i][j] <= s) return true;
    if(memo[i][j] == -1) return false;

    grid[i][j] = '#';
    bool ret = false;

    for(int k = -1; k <= 1; ++k) {
        int dk = ((dir + k) + 4) % 4;
        int ik = i + dy[dk];
        int jk = j + dx[dk];

        if(grid[ik][jk] != '#') {
            if(dfs(ik, jk, dk, s + score[(int)(dk != dir)], grid, memo, ans)) {
                ret = true;
                memo[i][j] = std::min(memo[i][j], s);
            }
        }
    }

    if(!ret) memo[i][j] == -1;
    grid[i][j] = '.';


    return ret;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = LLONG_MAX;
    
    std::string s;
    std::vector<std::string> inputs;
    while(std::getline(std::cin, s)) {
        inputs.push_back(s);
    }

    int n = inputs.size();

    std::vector<std::vector<long long>> memo(n + 1, std::vector<long long>(n + 1, LLONG_MAX));

    using tll = std::tuple<long long, long long, long long, long long>;
    std::priority_queue<tll, std::vector<tll>, std::greater<tll>> pq;

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) {
            if(inputs[i][j] == 'S') {
                //dfs(i, j, 1, 0LL, inputs, memo, ans);
                pq.push({0LL, i, j, 1});
            }
        }
    }

    // dijkstra
    while(!pq.empty()) {
        auto [s, i, j, dir] = pq.top();
        pq.pop();

        if(inputs[i][j] == 'E') {
            ans = s;
            debug(s, i, j);
            break;
        }

        //if(memo[i][j] <= s) continue;
        inputs[i][j] = '#';

        for(int k = -1; k <= 1; ++k) {
            int dk = ((dir + k) + 4) % 4;
            int ik = i + dy[dk];
            int jk = j + dx[dk];
            long long sk = s + score[(int)(dk != dir)];

            if(inputs[ik][jk] != '#' && memo[ik][jk] > sk) {
                memo[ik][jk] = sk;
                pq.push({sk, ik, jk, dk});
            }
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