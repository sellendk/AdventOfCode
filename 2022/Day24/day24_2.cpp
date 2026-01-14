#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/24
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

// part 1:
// dfs with memo ~136ms
// bfs with memo ~ 73ms
//
// part 2:
// dfs with memo ~206ms
// bfs with memo ~142ms
//
// for dfs to work, it has to have a proper heuristic, 
// otherwise it runs into an infinite recursion

void printGrid(std::vector<std::string> grid) {
    int n = grid.size();
    int m = grid[0].size();

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(grid[i][j] == 32) grid[i][j] = '#';
            else if(grid[i][j] == 16) grid[i][j] = '.';
            else if(grid[i][j] == 17) grid[i][j] = '^';
            else if(grid[i][j] == 18) grid[i][j] = '>';
            else if(grid[i][j] == 20) grid[i][j] = 'v';
            else if(grid[i][j] == 24) grid[i][j] = '<';
            else grid[i][j] = 
                '0' + 
                (bool)(grid[i][j] & 1) +
                (bool)(grid[i][j] & 2) +
                (bool)(grid[i][j] & 4) +
                (bool)(grid[i][j] & 8);
        }
    }

    for(int i = 0; i < n; ++i) debug(grid[i]);
}

void moveGrid(std::vector<std::string>& grid) {
    int n = grid.size() - 1;
    int m = grid[0].size() - 1;

    auto tmp = grid;

    for(int i = 1; i < n; ++i) {
        for(int j = 1; j < m; ++j) {
            // up
            if(grid[i][j] & 1) {
                tmp[i][j] ^= 1;
                if(i == 1) tmp[n - 1][j] ^= 1;
                else tmp[i - 1][j] ^= 1;
            }

            // right
            if(grid[i][j] & 2) {
                tmp[i][j] ^= 2;
                if(j == m - 1) tmp[i][1] ^= 2;
                else tmp[i][j + 1] ^= 2;
            }

            // down
            if(grid[i][j] & 4) {
                tmp[i][j] ^= 4;
                if(i == n - 1) tmp[1][j] ^= 4;
                else tmp[i + 1][j] ^= 4;
            }

            // left
            if(grid[i][j] & 8) {
                tmp[i][j] ^= 8;
                if(j == 1) tmp[i][m - 1] ^= 8;
                else tmp[i][j - 1] ^= 8;
            }
        }
    }

    grid = tmp;
}


void bottomUp(
    int i,
    int j,
    int time,
    std::vector<std::vector<std::vector<long long>>>& memo,
    const std::pair<int, int>& ends,
    long long& ans,
    const std::vector<std::vector<std::string>>& grid,
    int n,
    int m,
    int sz
) {
    if(time >= ans) return;

    if(i == ends.first && j == ends.second) {
        ans = std::min(ans, (long long)time);
        return;
    }

    if(memo[i][j][time % sz] <= time) return;
    memo[i][j][time % sz] = time;

    int nxt = (time + 1) % sz;
    
    // move up
    if(i > 0 && grid[nxt][i - 1][j] == 16) {
        bottomUp(i - 1, j, time + 1, memo, ends, ans, grid, n, m, sz);
    }

    // move left
    if(j > 0 && grid[nxt][i][j - 1] == 16) {
        bottomUp(i, j - 1, time + 1, memo, ends, ans, grid, n, m, sz);
    }

    // move right
    if(j < m - 1 && grid[nxt][i][j + 1] == 16) {
        bottomUp(i, j + 1, time + 1, memo, ends, ans, grid, n, m, sz);
    }

    // move down
    if(i < n - 1 && grid[nxt][i + 1][j] == 16) {
        bottomUp(i + 1, j, time + 1, memo, ends, ans, grid, n, m, sz);
    }

    // only wait if we cant move?
    // if we couldn't move and needed to wait
    // and blizzard catches us, return. we died.
    if(grid[nxt][i][j] == 16) {
        bottomUp(i, j, time + 1, memo, ends, ans, grid, n, m, sz);
    }
}


void topDown(
    int i,
    int j,
    int time,
    std::vector<std::vector<std::vector<long long>>>& memo,
    const std::pair<int, int>& ends,
    long long& ans,
    const std::vector<std::vector<std::string>>& grid,
    int n,
    int m,
    int sz
) {
    if(time >= ans) return;

    if(i == ends.first && j == ends.second) {
        ans = std::min(ans, (long long)time);
        return;
    }

    if(memo[i][j][time % sz] <= time) return;
    memo[i][j][time % sz] = time;

    int nxt = (time + 1) % sz;

    // move down
    if(i < n - 1 && grid[nxt][i + 1][j] == 16) {
        topDown(i + 1, j, time + 1, memo, ends, ans, grid, n, m, sz);
    }

    // move right
    if(j < m - 1 && grid[nxt][i][j + 1] == 16) {
        topDown(i, j + 1, time + 1, memo, ends, ans, grid, n, m, sz);
    }

    // move left
    if(j > 0 && grid[nxt][i][j - 1] == 16) {
        topDown(i, j - 1, time + 1, memo, ends, ans, grid, n, m, sz);
    }
    
    // move up
    if(i > 0 && grid[nxt][i - 1][j] == 16) {
        topDown(i - 1, j, time + 1, memo, ends, ans, grid, n, m, sz);
    }

    // only wait if we cant move?
    // if we couldn't move and needed to wait
    // and blizzard catches us, return. we died.
    if(grid[nxt][i][j] == 16) {
        topDown(i, j, time + 1, memo, ends, ans, grid, n, m, sz);
    }
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    std::string s;
    std::vector<std::string> grid;

    while(std::getline(std::cin, s)) {
        for(auto& c : s) {
            if(c == '^')      c = 1 | 16;
            else if(c == '>') c = 2 | 16;
            else if(c == 'v') c = 4 | 16;
            else if(c == '<') c = 8 | 16;
            else if(c == '.') c = 16;
            else c = 32;
        }

        grid.push_back(s);
    }

    std::vector<std::vector<std::string>> grids = { grid };

    do {
        moveGrid(grid);
        grids.push_back(grid);
        // printGrid(grids.back());
        // debug("---");
    } while(grids[0] != grids.back());

    grids.pop_back();

    int n = grid.size();
    int m = grid[0].size();
    int sz = grids.size();

    debug(grids.size());

    ans = LLONG_MAX;

    std::vector<std::vector<std::vector<long long>>> memo(n, 
        std::vector<std::vector<long long>>(m, 
            std::vector<long long>(sz,
                LLONG_MAX
            )
        )
    );

    topDown(0, 1, 0, memo, {n - 1, m - 2}, ans, grids, n, m, sz);
    debug("first run finished", ans);
    
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            memo[i][j].assign(sz, LLONG_MAX);
        }
    }
    
    auto tmp = ans;
    ans = LLONG_MAX;
    bottomUp(n - 1, m - 2, tmp, memo, {0, 1}, ans, grids, n, m, sz);
    debug("second run finished", ans);
    
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            memo[i][j].assign(sz, LLONG_MAX);
        }
    }
    
    tmp = ans;
    ans = LLONG_MAX;
    topDown(0, 1, tmp, memo, {n - 1, m - 2}, ans, grids, n, m, sz);
    debug("third run finished", ans);
    
    // bfs
    // for(int i = 0; i < n; ++i) {
    //     for(int j = 0; j < m; ++j) {
    //         memo[i][j].assign(sz, LLONG_MAX);
    //     }
    // }

    // using t3i = std::tuple<int, int, int>;
    // std::priority_queue<t3i, std::vector<t3i>, std::greater<t3i>> pq;
    // pq.push({0, 0, 1});

    // std::vector<std::pair<int, int>> ends = {
    //     {n - 1, m - 2},
    //     {0, 1},
    //     {n - 1, m - 2}
    // };

    // ans = 0;

    // while(!pq.empty()) {
    //     auto [t, i, j] = pq.top();
    //     pq.pop();

    //     if(i == ends.back().first && j == ends.back().second) {
    //         debug(t);

    //         ends.pop_back();

    //         if(ends.empty()) {
    //             ans = t;
    //             break;
    //         }

    //         // reset stuff for new run
    //         pq = std::priority_queue<t3i, std::vector<t3i>, std::greater<t3i>>();

    //         for(int i = 0; i < n; ++i) {
    //             for(int j = 0; j < m; ++j) {
    //                 memo[i][j].assign(sz, LLONG_MAX);
    //             }
    //         }
    //     }

    //     if(memo[i][j][t % sz] <= t) continue;
    //     memo[i][j][t % sz] = t;

    //     int nxt = (t + 1) % sz;

    //     // move down
    //     if(i < n - 1 && grids[nxt][i + 1][j] == 16) {
    //         pq.push({t + 1, i + 1, j});
    //     }

    //     // move right
    //     if(j < m - 1 && grids[nxt][i][j + 1] == 16) {
    //         pq.push({t + 1, i, j + 1});
    //     }

    //     // move left
    //     if(j > 0 && grids[nxt][i][j - 1] == 16) {
    //         pq.push({t + 1, i, j - 1});
    //     }

    //     // move up
    //     if(i > 0 && grids[nxt][i - 1][j] == 16) {
    //         pq.push({t + 1, i - 1, j});
    //     }

    //     // only wait if we cant move?
    //     // if we couldn't move and needed to wait
    //     // and blizzard catches us, return. we died.
    //     if(grids[nxt][i][j] == 16) {
    //         pq.push({t + 1, i, j});
    //     }
    // }


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}