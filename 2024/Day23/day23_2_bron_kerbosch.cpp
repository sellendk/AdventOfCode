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

void bronKerbosch(
    std::unordered_set<int>&& R,
    std::unordered_set<int>&& P,
    std::unordered_set<int>&& X,
    std::unordered_map<int, 
    std::unordered_set<int> >& graph,
    std::vector<std::unordered_set<int> >& cliques
) {
    if (P.empty() && X.empty()) {
        cliques.push_back(R);
        return;
    }

    while (!P.empty()) {
        int v = *P.begin();
        std::unordered_set<int> newR = R;
        newR.insert(v);

        std::unordered_set<int> newP;
        for (int p : P) {
            if (graph[v].find(p) != graph[v].end()) {
                newP.insert(p);
            }
        }

        std::unordered_set<int> newX;
        for (int x : X) {
            if (graph[v].find(x) != graph[v].end()) {
                newX.insert(x);
            }
        }

        bronKerbosch(move(newR), move(newP), move(newX), graph, cliques);
        P.erase(v);
        X.insert(v);
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------
    
    long long ans = 0LL;

    const long long mx = 26 * 26;

    std::string s;
    std::unordered_map<int, std::unordered_set<int>> adj(mx);
    while(std::getline(std::cin, s)) {
        int l = (s[0] - 'a') * 26 + (s[1] - 'a');
        int r = (s[3] - 'a') * 26 + (s[4] - 'a');
        adj[l].insert(r);
        adj[r].insert(l);
    }

    std::unordered_set<int> vertices;
    for(const auto& pair : adj) {
        vertices.insert(pair.first);
    }

    std::vector<std::unordered_set<int>> cliques;
    bronKerbosch({}, std::move(vertices), {}, adj, cliques);

    std::unordered_set<int> cg;
    for(const auto& clique : cliques) {
        if(clique.size() > ans) {
            cg = clique;
            ans = clique.size();
        }
    }

    std::set<int> ord(cg.begin(), cg.end());

    for(auto n : ord) {
        char l = n / 26 + 'a';
        char r = n % 26 + 'a';
        std::cout << l << r << ',';
    }
    std::cout << '\n';


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}