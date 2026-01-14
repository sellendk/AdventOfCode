#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2025/day/11
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int nameToNum(const std::string& s) {
    return (int)(s[0] - 'a') * 26 * 26 + (int)(s[1] - 'a') * 26 + (int)(s[2] - 'a');
}

const int out = nameToNum("out");
const int you = nameToNum("you");

long long dfs(
    int i,
    std::vector<bool>& vis,
    const std::vector<std::vector<int>>& adj
) {
    if(i == out) return 1LL;

    long long ret = 0;

    for(auto j : adj[i]) {
        if(!vis[j]) {
            vis[j] = true;
            ret += dfs(j, vis, adj);
            vis[j] = false;
        }
    }


    return ret;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;

    int n = 20000;
    
    std::string s;
    std::vector<std::vector<int>> adj(n);
    std::vector<bool> vis(n);

    while(std::getline(std::cin, s)) {
        int id = nameToNum(s.substr(0, 3));
        
        std::vector<int> input;
        
        auto pos = s.find(' ');
        while(pos != std::string::npos) {
            input.push_back(nameToNum(s.substr(pos + 1, 3)));
            
            pos = s.find(' ', pos + 1);
        }

        adj[id] = input;
    }

    debug(you, out);

    vis[you] = true;
    ans = dfs(you, vis, adj);
    vis[you] = false;


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}