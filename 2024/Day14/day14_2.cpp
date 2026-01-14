#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

#include <conio.h>

// https://adventofcode.com/2024/day/14
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

const int N = 103;
const int M = 101;
const int MX = N * M;

const int N2 = N / 2;
const int M2 = M / 2;

void printGrid(const std::vector<std::vector<long long>>& grid) {
    for(int i = 0; i < N; ++i) {
        for(int j = 0; j < M; ++j) {
            std::cout << grid[i][j];
        }
        std::cout << '\n';
    }
    std::cout << '\n';
}

void printGrid(const std::bitset<MX>& grid) {
    for(int i = 0; i < N; ++i) {
        for(int j = 0; j < M; ++j) {
            int id = i * M + j;
            std::cout << grid[id];
        }
        std::cout << '\n';
    }
    std::cout << '\n';
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    // need to manually search the resulting grids
    // first, the problem states that they "very rarely" do form a christmas tree.
    // that means, that the grids have repeat at some point and found out that there are only 
    // ~10400 different grids
    // then, i assumed that if there is a christmas tree in the grid, it has some lines
    // that have many robots on them
    // then, i just calculated each grid, searched for grids where some number (cnt) of robots
    // are in one grid-line and just looked at the grids and eventually saw a christmas tree 
    // flying by in the console output
    // (i first checked cnt == 50 and there was no grid, then i check cnt == 30 and there 
    // were 55 different grids which you can check manually)

    long long ans = 0;
    
    std::string s;
    std::vector<std::vector<long long>> inputs;
    while(std::getline(std::cin, s)) {
        inputs.push_back({});
        s.push_back(' ');

        int n = s.length();
        std::string tmp = "";

        for(int i = 0; i < n; ++i) {
            if( ('0' <= s[i] && s[i] <= '9') || s[i] == '-') {
                tmp += s[i];
            } else {
                if(!tmp.empty()) inputs.back().push_back(std::stoll(tmp));
                tmp = "";
            }
        }
    }

    int n = inputs.size();

    std::unordered_set<std::bitset<MX>> memo;

    long long t = 1LL;
    while(true) {
        std::bitset<MX> grid(0);

        for(int i = 0; i < n; ++i) {
            int x = inputs[i][0] + t * inputs[i][2];
            int y = inputs[i][1] + t * inputs[i][3];

            x = ((x % M) + M) % M;
            y = ((y % N) + N) % N;

            int id = y * M + x;

            grid[id] = true;
        }

        for(int i = 0; i < N; ++i) {
            int cnt = 0;
            for(int j = 0; j < M; ++j) {
                int id = i * M + j;
                cnt += (int)grid[id];
            }

            if(cnt >= 30) {
                debug(t);
                ++ans;
                printGrid(grid);
                break;
            }
        }

        if(memo.find(grid) != memo.end()) {
            debug(memo.size());
            break;
        } else {
            memo.insert(grid);
        }

        ++t;
    }
    
    
    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}