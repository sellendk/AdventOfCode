#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/6
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

const int n = 130;

std::array<int, 4> x = { 0, -1, 0, 1 };
std::array<int, 4> y = { 1, 0, -1, 0 };

bool obstacle(
    int i, 
    int j, 
    int d, 
    std::vector<std::string>& inputs, 
    std::array<std::array<std::array<int, n>, n>, 4>& vis, 
    int n
) {
    if(i < 0 || j < 0 || i >= n || j >= n) return false;

    bool ret = false;

    if(inputs[i][j] == '#') {
        ret = obstacle(i - y[d], j - x[d], (d + 1) % 4, inputs, vis, n);
    } else {
        if(vis[d][i][j]) {
            return true;
        }

        ++vis[d][i][j];
        ret = obstacle(i + y[d], j + x[d], d, inputs, vis, n);
        --vis[d][i][j];
    }

    return ret;
}

void dfs(
    int i, 
    int j, 
    int d, 
    std::vector<std::string>& inputs, 
    std::array<std::array<std::array<int, n>, n>, 4>& vis, 
    std::array<std::array<int, n>, n>& obs, 
    int n
) {
    if(i < 0 || j < 0 || i >= n || j >= n) return;

    if(inputs[i][j] == '#') {
        dfs(i - y[d], j - x[d], (d + 1) % 4, inputs, vis, obs, n);
    } else {
        // pretend, this is a new obstacle
        if(obs[i][j] == 0) {
            inputs[i][j] = '#';
            if(obstacle(i - y[d], j - x[d], (d + 1) % 4, inputs, vis, n)) {
                obs[i][j] = 1;
            } else {
                obs[i][j] = 2;
            }
        }

        // continue as usual
        ++vis[d][i][j];
        inputs[i][j] = 'X';
        dfs(i + y[d], j + x[d], d, inputs, vis, obs, n);
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::string> inputs;
    while(std::getline(std::cin, s)) {
        inputs.push_back(s);
    }
    
    std::array<std::array<std::array<int, n>, n>, 4> vis = {};
    std::array<std::array<int, n>, n> obs = {};

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) {
            if(inputs[i][j] == '^') {
                inputs[i][j] = 'X';
                vis[2][i][j] = 1;
                dfs(i - 1, j, 2, inputs, vis, obs, n);
            }
        }
    }

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) {
            if(obs[i][j] == 1) {
                //debug(i, j, obs[i][j]);
                ++ans;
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