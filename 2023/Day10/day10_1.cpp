#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/10
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

std::vector<std::string> grid;
std::vector<std::vector<bool>> vis;
int si, sj, n;
long long steps;

bool north(int i, int j) {
    if(vis[i][j]) return false;
    return i >= 0 && (grid[i][j] == '|' || grid[i][j] == '7' || grid[i][j] == 'F');
}
bool east(int i, int j) {
    if(vis[i][j]) return false;
    return j < n && (grid[i][j] == '-' || grid[i][j] == '7' || grid[i][j] == 'J');
}
bool south(int i, int j) {
    if(vis[i][j]) return false;
    return i < n && (grid[i][j] == '|' || grid[i][j] == 'L' || grid[i][j] == 'J');
}
bool west(int i, int j) {
    if(vis[i][j]) return false;
    return j >= 0 && (grid[i][j] == '-' || grid[i][j] == 'L' || grid[i][j] == 'F');
}
bool move(int& i, int& j) {
    vis[i][j] = true;
    bool moved = false;

    if((grid[i][j] == '|' || grid[i][j] == 'L' || grid[i][j] == 'J') && north(i - 1, j)) {
        i--;
        moved = true;
    } else if((grid[i][j] == '-' || grid[i][j] == 'F' || grid[i][j] == 'L') && east(i, j + 1)) {
            j++;
            moved = true;
    } else if((grid[i][j] == '|' || grid[i][j] == 'F' || grid[i][j] == '7') && south(i + 1, j)) {
            i++;
            moved = true;
    } else if((grid[i][j] == '-' || grid[i][j] == 'J' || grid[i][j] == '7') && west(i, j - 1)) {
            j--;
            moved = true;
    }

    steps++;

    return moved;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;

    n = 140;
    steps = 0;

    grid.resize(n);
    vis.resize(n, std::vector<bool>(n));
    si = sj = 0;

    for(int i = 0; i < n; ++i) {
        std::cin >> grid[i];
        for(int j = 0; j < n; ++j) {
            if(grid[i][j] == 'S') {
                si = i;
                sj = j;
            }
        }
    }

    int i = si + 1, j = sj;
    steps++;
    while(move(i, j)) {
        debug(steps, i, j);
    }

    ans = (steps + 1) / 2;


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}