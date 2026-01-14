#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/24
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt


void dfs(
    int j,
    long long weight,
    std::vector<int>& group1,
    std::vector<std::vector<int>>& groups,
    const std::vector<long long>& weights,
    const long long goal
) {
    if(!groups.empty() && groups[0].size() < group1.size()) return;

    if(weight == goal) {
        if(groups.empty()) {
            groups.push_back(group1);
        } else {
            if(groups[0].size() > group1.size()) {
                groups.clear();
                groups.push_back(group1);
            } else if(groups[0].size() == group1.size()) {
                groups.push_back(group1);
            }
        }

        return;
    }

    // probably some memo stuff with weight + index hashing if it is possible
    // to get a proper group1 with correct size

    int n = weights.size();

    for(int i = j; i < n; ++i) {
        if(weight + weights[i] <= goal) {
            group1.push_back(i);
            dfs(i + 1, weight + weights[i], group1, groups, weights, goal);
            group1.pop_back();
        }
    }
}


long long getQuantumEntanglement(
    const std::vector<int>& g,
    const std::vector<long long>& w
) {
    long long ret = 1;
    for(auto i : g) ret *= w[i];
    return ret;
}


bool isBalanced(
    int j,
    int weight,
    bool first,
    const std::vector<long long>& weights,
    std::vector<bool>& vis,
    const long long goal
) {
    if(weight == goal) {
        return first ? isBalanced(0, 0, false, weights, vis, goal) : true;
    }

    // probably some memo stuff with weight + index hashing if it is possible
    // to get a proper group1 with correct size

    int n = weights.size();

    for(int i = j; i < n; ++i) {
        if(!vis[i] && weight + weights[i] <= goal) {
            vis[i] = true;
            
            if(isBalanced(i + 1, weight + weights[i], first, weights, vis, goal)) {
                return true;
            }

            vis[i] = false;
        }
    }


    return false;
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    std::string s;
    std::vector<long long> weights;

    while(std::getline(std::cin, s)) {
        weights.push_back(std::stoll(s));
    }

    std::sort(weights.begin(), weights.end(), std::greater<long long>());

    int n = weights.size();
    long long ttl = std::accumulate(weights.begin(), weights.end(), 0LL);
    long long goal = ttl / 4;

    std::vector<int> group1;
    std::vector<std::vector<int>> groups;

    dfs(0, 0, group1, groups, weights, goal);
    debug(groups.size(), groups[0]);

    ans = LLONG_MAX;

    for(const auto& g : groups) {
        long long qe = getQuantumEntanglement(g, weights);
        if(qe >= ans) continue;

        std::vector<bool> vis(weights.size());
        for(auto i : g) vis[i] = true;

        if(isBalanced(0, 0, true, weights, vis, goal)) {
            debug(g, qe);
            ans = std::min(ans, qe);
        }
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}