#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/23
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt


long long getMinimumRectangleArea(const std::vector<std::pair<int, int>>& elves) {
    long long mn_x = LLONG_MAX;
    long long mx_x = LLONG_MIN;
    long long mn_y = LLONG_MAX;
    long long mx_y = LLONG_MIN;

    for(const auto& [y, x] : elves) {
        mn_x = std::min(mn_x, (long long)x);
        mx_x = std::max(mx_x, (long long)x);
        mn_y = std::min(mn_y, (long long)y);
        mx_y = std::max(mx_y, (long long)y);
    }

    debug(mn_x, mx_x, mn_y, mx_y);
    return (mx_x - mn_x + 1LL) * (mx_y - mn_y + 1LL) - (long long)elves.size();
}


bool lonely(
    int i,
    int j, 
    const std::vector<std::string>& grid
) {
    int cnt = 0;

    // top row
    cnt += grid[i - 1][j - 1] == '#';
    cnt += grid[i - 1][j    ] == '#';
    cnt += grid[i - 1][j + 1] == '#';

    // left and right
    cnt += grid[i    ][j - 1] == '#';
    cnt += grid[i    ][j + 1] == '#';

    // bottom row
    cnt += grid[i + 1][j - 1] == '#';
    cnt += grid[i + 1][j    ] == '#';
    cnt += grid[i + 1][j + 1] == '#';

    return cnt == 0;
}


int determineDirection(
    int y,
    int x,
    const std::vector<std::string>& grid,
    std::vector<int>& d,
    const std::vector<std::vector<int>>& dx,
    const std::vector<std::vector<int>>& dy
) {
    if(lonely(y, x, grid)) return -1;

    for(int i = 0; i < 4; ++i) {
        int cnt = 0;

        for(int k = 0; k < 3; ++k) {
            int di = y + dy[d[i]][k];
            int dj = x + dx[d[i]][k];
            if(grid[di][dj] == '.') ++cnt;
        }

        if(cnt == 3) return d[i];
    }


    return -1;
}


void playRound(
    std::vector<std::pair<int, int>>& elves,
    std::vector<std::vector<int>>& dir,
    std::vector<std::string>& grid,
    const std::vector<std::vector<int>>& dx,
    const std::vector<std::vector<int>>& dy
) {
    std::vector<int> proposed_direction(elves.size(), -1);
    std::unordered_map<long long, int> proposed_position;

    // first half of round, determine each elves direction
    for(int i = 0; i < elves.size(); ++i) {
        int d = determineDirection(elves[i].first, elves[i].second, grid, dir[i], dx, dy);
        proposed_direction[i] = d;

        for(int j = 0; j < 3; ++j) {
            std::swap(dir[i][j], dir[i][j + 1]);
        }

        if(d != -1) {
            int y = elves[i].first + dy[d][1];
            int x = elves[i].second + dx[d][1];
            long long hash = (long long)(y << 10) | (long long)x;

            if(proposed_position.find(hash) != proposed_position.end()) {
                proposed_position[hash] = -1;
            } else {
                proposed_position[hash] = i;
            }
        }
    }

    // second half of round
    for(const auto& [p, elf] : proposed_position) {
        if(elf != -1) {
            long long pos = p;
            int x = pos & 1023;
            pos >>= 10;
            int y = pos & 1023;

            grid[elves[elf].first][elves[elf].second] = '.';
            grid[y][x] = '#';

            elves[elf] = {y, x};
        }
    }
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    std::string s;
    std::vector<std::string> grid;

    for(int i = 0; i < 15; ++i) grid.push_back(std::string(104, '.'));
    
    while(std::getline(std::cin, s)) {
        grid.push_back(std::string(15, '.') + s + std::string(15, '.'));
    }
    
    for(int i = 0; i < 15; ++i) grid.push_back(std::string(104, '.'));

    int n = grid.size();
    int m = grid[0].size();

    std::vector<std::pair<int, int>> elves;

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(grid[i][j] == '#') {
                elves.push_back({i, j});
            }
        }
    }

    std::vector<std::vector<int>> dir(elves.size(), {0, 1, 2, 3});
    
    std::vector<std::vector<int>> dx = { 
        {-1,  0,  1},
        {-1,  0,  1},
        {-1, -1, -1},
        { 1,  1,  1}
    };
    
    std::vector<std::vector<int>> dy = { 
        {-1, -1, -1},
        { 1,  1,  1},
        {-1,  0,  1},
        {-1,  0,  1}
    };

    for(int round = 0; round < 10; ++round) {
        //debug(round);
        playRound(elves, dir, grid, dx, dy);
        //for(int i = 0; i < grid.size(); ++i) debug(grid[i]);
    }


    ans = getMinimumRectangleArea(elves);
    

    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}