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

void markClique(
    const std::unordered_set<int>& clique,
    std::vector<bool>& mark,
    bool print
) {
    std::set<int> ord(clique.begin(), clique.end());

    for(auto n : ord) {
        mark[n] = true;

        if(print) {
            char l = n / 26 + 'a';
            char r = n % 26 + 'a';
            std::cout << l << r << ',';
        }
    }

    if(print) std::cout << '\n';
}

std::unordered_set<int> intersect(
    const std::unordered_set<int>& a,
    const std::vector<int>& b
) {
    std::unordered_set<int> ret;

    for(auto bi : b) {
        if(a.find(bi) != a.end()) {
            ret.insert(bi);
        }
    }

    return ret;
}

void dfs(
    int cnt,
    int node,
    std::unordered_set<int>& clique,
    std::vector<bool>& vis,
    std::vector<bool>& mark,
    const std::vector<std::vector<int>>& adj,
    long long& mx
) {
    if(clique.size() < mx) return;

    if(cnt == clique.size()) {
        markClique(clique, mark, clique.size() > mx);
        mx = std::max(mx, (long long)clique.size());
        return;
    }

    for(auto i : clique) {
        if(!vis[i] && !mark[i] && adj[i].size() > mx) {
            auto sect = intersect(clique, adj[i]);
            sect.insert(i);

            vis[i] = true;
            dfs(cnt + 1, i, sect, vis, mark, adj, mx);
            vis[i] = false;
        }
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------
    
    long long ans = 0LL;

    const long long mx = 26 * 26;

    std::string s;
    std::vector<std::vector<int>> adj(mx);
    std::vector<bool> vis(mx), mark(mx);

    while(std::getline(std::cin, s)) {
        int l = (s[0] - 'a') * 26 + (s[1] - 'a');
        int r = (s[3] - 'a') * 26 + (s[4] - 'a');
        adj[l].push_back(r);
        adj[r].push_back(l);
    }
    
    for(int i = 0; i < mx; ++i) {
        if(adj[i].size() + 1 > ans) {
            std::unordered_set<int> clique(adj[i].begin(), adj[i].end());
            clique.insert(i);

            vis[i] = true;
            dfs(1, i, clique, vis, mark, adj, ans);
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