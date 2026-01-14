#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/16
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int dfs(
    int valve,
    int rem,
    int pressure,
    int opened,
    std::vector<int>& flow,
    std::vector<int>& valves,
    std::vector<bool>& vis,
    const std::vector<std::vector<int>>& dist
) {
    if(rem <= 0 || opened == valves.size()) return pressure;

    int ret = pressure;

    for(auto v : valves) {
        if(!vis[v] && dist[valve][v] < rem) {
            vis[v] = true;
            rem -= dist[valve][v] + 1;

            ret = std::max(
                ret,
                dfs(v, rem, pressure + rem * flow[v], opened + 1, flow, valves, vis, dist)
            );

            rem += dist[valve][v] + 1;
            vis[v] = false;
        }
    }


    return ret;
}


int shortestDistance(
    int start,
    int end,
    const std::vector<std::vector<int>>& adj
) {
    std::vector<bool> vis(676);

    using p2i = std::pair<int, int>;
    std::priority_queue<p2i, std::vector<p2i>, std::greater<p2i>> pq;
    pq.push({0, start});
    
    vis[start] = true;

    while(!pq.empty()) {
        auto [d, v] = pq.top();
        pq.pop();

        if(v == end) return d;

        for(auto vi : adj[v]) {
            if(!vis[vi]) {
                vis[vi] = true;
                pq.push({d + 1, vi});
            }
        }
    }


    return -1;
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;

    std::unordered_map<std::string, int> ids;

    {
        int id = 0;
        std::string valve = "AA";
        --valve[1];
        do {
            if(valve[1] == 'Z') {
                ++valve[0];
                valve[1] = 'A' - 1;
            }

            ++valve[1];

            ids[valve] = id++;
        } while(valve != "ZZ");

        debug(ids.size());
    }

    int n = ids.size();

    std::vector<std::vector<int>> adj(n);
    std::vector<int> flow(n);
    std::vector<int> valves;

    while(std::getline(std::cin, s)) {
        s += ',';
        int id = ids[s.substr(6, 2)];

        auto pos1 = s.find('=');
        auto pos2 = s.find(';');
        flow[id] = std::stoi(s.substr(pos1 + 1, pos2 - pos1 - 1));

        if(flow[id]) valves.push_back(id);

        pos1 = s.find(',');

        while(pos1 != std::string::npos) {
            adj[id].push_back(ids[s.substr(pos1 - 2, 2)]);
            pos1 = s.find(',', pos1 + 1);
        }
    }

    std::vector<std::vector<int>> dist(n, std::vector<int>(n));

    for(auto i : valves) {
        // from start to valves
        dist[0][i] = shortestDistance(0, i, adj);

        for(auto j : valves) {
            if(i == j) continue;

            // from valves to other valves
            int sd = shortestDistance(i, j, adj);
            dist[i][j] = dist[j][i] = sd;
        }
    }

    debug(valves.size());
    std::vector<bool> vis(n);
    ans = dfs(0, 30, 0, 0, flow, valves, vis, dist);
    

    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}