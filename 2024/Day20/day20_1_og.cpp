#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/20
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int si = 0, sj = 0;
int ei = 0, ej = 0;
int csi = -1, csj = -1;
int cei = -1, cej = -1;

void dfs(
    int i, 
    int j, 
    long long cnt, 
    std::vector<std::string>& grid, 
    int cheat,
    int n, 
    long long& mn
) {
    if(grid[i][j] == '#') return;

    if(i == ei && j == ej) {
        mn = std::min(mn, cnt);
        return;
    }

    //if(cheat && i == cei && j == cej && cnt - cheat > 2) return;

    //if(i == csi && j == csj) cheat = cnt;

    grid[i][j] = '#';

    if(i - 1 >= 0) dfs(i - 1, j, cnt + 1, grid, cheat, n, mn);
    if(j + 1  < n) dfs(i, j + 1, cnt + 1, grid, cheat, n, mn);
    if(i + 1  < n) dfs(i + 1, j, cnt + 1, grid, cheat, n, mn);
    if(j - 1 >= 0) dfs(i, j - 1, cnt + 1, grid, cheat, n, mn);

    grid[i][j] = '.';
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    std::string s;
    std::vector<std::string> grid;
    while(std::getline(std::cin, s)) {
        grid.push_back(s);
    }

    int n = grid.size();

    long long mx = LLONG_MAX;

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) {
            if(grid[i][j] == 'S') {
                grid[i][j] = '.';
                si = i, sj = j;
            }

            if(grid[i][j] == 'E') {
                grid[i][j] = '.';
                ei = i, ej = j;
            }
        }
    }

    auto backup = grid;
    dfs(si, sj, 0, grid, INT_MAX, n, mx);
    debug(mx);


    for(int i = 1; i < n - 1; ++i) {
        for(int j = 1; j < n - 1; ++j) {
            if(grid[i][j] == '#') {
                grid = backup;

                grid[i][j] = '.';
                csi = i, csj = j;

                long long tmp1 = LLONG_MAX;
                //auto c = grid[i][j + 1];
                //grid[i][j + 1] = '.';
                cei = i, cej = j + 1;
                dfs(si, sj, 0, grid, 0, n, tmp1);
                //grid[i][j + 1] = c;

                long long tmp2 = LLONG_MAX;
                //c = grid[i + 1][j];
                //cei = i + 1, cej = j;
                //grid[i + 1][j] = '.';
                //dfs(si, sj, 0, grid, 0, n, tmp2);
                //grid[i + 1][j] = c;

                long long tmn = std::min(tmp1, tmp2);
                if(tmn + 100LL <= mx) {
                    debug(i, j, mx - tmn, tmn, mx);
                    ++ans;
                }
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