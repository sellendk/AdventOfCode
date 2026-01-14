#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/10
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

long long dfs(
    int i, 
    int j, 
    std::vector<std::vector<bool>>& vis, 
    const std::vector<std::string>& inputs,
    int n
) {
    vis[i][j] = true;

    if(inputs[i][j] == '9') {
        return 1;
    }

    char c = inputs[i][j];

    long long ret = 0;

    if(i + 1 < n  && !vis[i + 1][j] && inputs[i + 1][j] == c + (char)1) {
        ret += dfs(i + 1, j, vis, inputs, n);
    }

    if(i - 1 >= 0 && !vis[i - 1][j] && inputs[i - 1][j] == c + (char)1) {
        ret += dfs(i - 1, j, vis, inputs, n);
    }

    if(j + 1 < n  && !vis[i][j + 1] && inputs[i][j + 1] == c + (char)1) {
        ret += dfs(i, j + 1, vis, inputs, n);
    }

    if(j - 1 >= 0 && !vis[i][j - 1] && inputs[i][j - 1] == c + (char)1) {
        ret += dfs(i, j - 1, vis, inputs, n);
    }


    return ret;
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

    int n = inputs.size();

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) {
            if(inputs[i][j] == '0') {
                std::vector<std::vector<bool>> vis(n, std::vector<bool>(n));
                ans += dfs(i, j, vis, inputs, n);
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