#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/22
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

void move(
    int& i,
    int& j,
    int moves, 
    std::vector<std::string>& grid,
    const int d,
    const int dx[],
    const int dy[]
) {
    const int n = grid.size();
    const int m = grid[0].length();

    for(int k = 0; k < moves; ++k) {
        int di = (i + dy[d] + n) % n;
        int dj = (j + dx[d] + m) % m;
        
        if(grid[di][dj] == '#') {
            // stop here
            return;
        } else if(grid[di][dj] == ' ') {
            while(grid[di][dj] == ' ') {
                di = (di + dy[d] + n) % n;
                dj = (dj + dx[d] + m) % m;
            }
            
            if(grid[di][dj] != '#') {
                i = di;
                j = dj;
            } else {
                return;
            }
        } else {
            // grid[di][dj] == '.'
            i = di;
            j = dj;
        }
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    std::string s;
    std::string path;
    std::vector<std::string> grid;

    bool instr = false;

    int mx_j = 0;

    while(std::getline(std::cin, s)) {
        if(s.empty()) {
            instr = true;
            continue;
        }

        if(instr) {
            path = s;
        } else {
            grid.push_back(s);
            mx_j = std::max(mx_j, (int)s.length());
        }
    }

    int n = grid.size();
    int m = grid[0].size();

    for(int i = 0; i < n; ++i) {
        grid[i].resize(mx_j, ' ');
    }

    int moves = 0;

    int d = 0;
    int dx[4] = { 1, 0, -1, 0 };
    int dy[4] = { 0, 1, 0, -1 };

    // determine starting position
    int si = 0, sj = 0;
    sj = grid[0].find('.');

    for(int i = 0; i < path.length(); ++i) {
        if('0' <= path[i] && path[i] <= '9') {
            moves *= 10;
            moves += path[i] - '0';
        } else {
            // move
            debug(si, sj, d, moves);
            move(si, sj, moves, grid, d, dx, dy);
            moves = 0;
            
            // change direction
            if(path[i] == 'R') d = (d + 1 + 4) % 4;
            else d = (d - 1 + 4) % 4;
        }
    }
    
    move(si, sj, moves, grid, d, dx, dy);
    debug(si, sj, d, moves);

    debug(si, sj, d);
    ans = (si + 1) * 1000 + (sj + 1) * 4 + d;

    // for(int i = 0; i < n; ++i) {
    //     debug(grid[i]);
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