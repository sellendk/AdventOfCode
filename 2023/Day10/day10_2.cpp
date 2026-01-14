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
std::vector<std::vector<bool>> vis, out;
int si, sj, n, m;
long long steps;

bool north(int i, int j) {
    if(vis[i][j]) return false;
    return i >= 0 && (grid[i][j] == '|' || grid[i][j] == '7' || grid[i][j] == 'F');
}
bool east(int i, int j) {
    if(vis[i][j]) return false;
    return j < m && (grid[i][j] == '-' || grid[i][j] == '7' || grid[i][j] == 'J');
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
    m = 140;
    steps = 0;

    grid.resize(n);
    vis.resize(n, std::vector<bool>(m));
    out.resize(n, std::vector<bool>(m));
    si = sj = 0;

    for(int i = 0; i < n; ++i) {
        std::cin >> grid[i];
        for(int j = 0; j < m; ++j) {
            if(grid[i][j] == 'S') {
                si = i;
                sj = j;
            }
        }
    }

    int x = si + 1, y = sj;
    vis[si][sj] = true;
    steps++;
    while(move(x, y));

    ans = (steps + 1) / 2;

    int tot = 0;
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(vis[i][j]) continue;
            int lhs = 0, rhs = 0, up = 0, down = 0;

            for(int l = j - 1; l >= 0; --l) {
                if(!vis[i][l]) continue;
                // either check 7 and F or J and L
                // basically this boils down to checking whether you stay in the object
                // or move in/out
                // e.g. |...F---7.x.| and you are at 'x'
                // if you move to the left, then you always stay either inside the object
                // or stay outside the object. the crossing of a F7 or LJ element
                // doesnt change that. Whereas a FJ or 7L element will let you
                // move either in or out of the object
                // --> thus we are only counting the 'real' crossings of the object
                if(grid[i][l] == '|' || grid[i][l] == '7' || grid[i][l] == 'F' || grid[i][l] == 'S') lhs++;
            }

            if( (lhs & 1) ) {
                tot++;
                //debug(i, j, lhs);
            }
        }
    }

    // for(int i = 0; i < n; ++i) {
    //     for(int j = 0; j < m; ++j) {
    //         std::cout << vis[i][j];
    //     }
    //     std::cout << '\n';
    // }

    std::cout << ans << ' ' << tot << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}