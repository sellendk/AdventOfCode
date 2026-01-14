#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/23
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

long long dfs(
    int i, 
    int dst,
    int c,
    std::vector<bool>& vis,
    const std::vector<std::vector<int>>& adj
) {
    if(i == 3) return c == dst;

    long long ret = 0;

    for(auto n : adj[c]) {
        if(!vis[n]) {
            vis[n] = true;
            ret += dfs(i + 1, dst, n, vis, adj);
            vis[n] = false;
        }
    }

    return ret;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------
    
    long long ans = 0LL;

    const long long mx = 26 * 26;

    std::string s;
    std::vector<std::vector<int>> adj(mx);
    std::vector<bool> vis(mx);

    while(std::getline(std::cin, s)) {
        int l = (s[0] - 'a') * 26 + (s[1] - 'a');
        int r = (s[3] - 'a') * 26 + (s[4] - 'a');
        adj[l].push_back(r);
        adj[r].push_back(l);
    }

    for(int i = 0; i < mx; ++i) {
        char l = i / 26 + 'a';
        char r = i % 26 + 'a';

        if(l == 't' && !adj[i].empty()) {
            ans += dfs(0, i, i, vis, adj);
            vis[i] = true;
        }
    }


    std::cout << ans / 2 << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}