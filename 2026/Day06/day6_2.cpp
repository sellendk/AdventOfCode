#include <bits/stdc++.h>
#include <thread>
// #ifdef LOCAL
// #include <cpinc/debug.h>
// #else
// #define debug(...)
// #define debugv(...)
// #endif

// https://adventofcode.com/2026/day/6
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

// for part 2 i just tried out all possible corner/vert combination by hand and
// inspected the output myself to see if the shift for all 3 ids is the same
// once i found a combination, then i just added the shift to the 2026 id coordinates
// done.

const int NUM_ELEMENTS = 3000;

constexpr inline long long binom(long long n, long long k) noexcept
{
    return
      (        k> n  )? 0 :          // out of range
      (k==0 || k==n  )? 1 :          // edge
      (k==1 || k==n-1)? n :          // first
      (     k+k < n  )?              // recursive:
      (binom(n-1,k-1) * n)/k :       //  path to k=1   is faster
      (binom(n-1,k) * n)/(n-k);      //  path to k=n-1 is faster
}


std::vector<int> splitInts(const std::string& str) {
    std::vector<int> result;
    std::stringstream ss(str);
    std::string token;

    while (std::getline(ss, token, ',')) {
        result.push_back(std::stoi(token));
    }

    return result;
}

int dijkstra(
    int src,
    std::vector<int>& sp,
    const std::vector<std::vector<int>>& adj
) {
    using pii = std::pair<int, int>;
    std::priority_queue<pii, std::vector<pii>, std::greater<pii>> mnq;

    // start at src
    mnq.push(std::make_pair(0, src));

    while(!mnq.empty()) {
        auto [dist, node] = mnq.top();
        mnq.pop();

        if(dist >= sp[node]) continue;
        sp[node] = dist;

        for(auto nxt : adj[node]) {
            if(sp[nxt] > dist + 1) {
                int w = dist + 1;
                mnq.push(std::make_pair(w, nxt));
            }
        }
    }


    return -1;
}


std::vector<int> findNext(
    const std::vector<int>& l,
    const std::vector<int>& t,
    const std::vector<bool>& vis
) {
    std::vector<int> ret = {};

    if(l.empty() && t.empty()) {
        
    } else if(l.empty()) {
        for(auto j : t) {
            if(!vis[j]) ret.push_back(j);
        }
    } else if(t.empty()) {
        for(auto i : l) {
            if(!vis[i]) ret.push_back(i);
        }
    } else {   
        for(auto i : l) {
            if(vis[i]) continue;
            for(auto j : t) {
                if(vis[j]) continue;
                if(i == j) ret.push_back(i);
            }
        }
    }

    return ret;
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    std::string s;

    
    std::vector<std::vector<int>> adj(NUM_ELEMENTS);
    std::unordered_map<int, int> nodeToId;
    std::unordered_map<int, int> IdToNode;
    int id = -1;
    
    while(std::getline(std::cin, s)) {
        auto dash = s.find('-');
        int start = std::stoi(s.substr(0, dash));
        s = s.substr(dash + 1, s.length());
        auto end = splitInts(s);

        for(auto e : end) {
            adj[start].push_back(e);
            adj[e].push_back(start);

            if(nodeToId.find(e) == nodeToId.end()) {
                nodeToId[e] = ++id;
                IdToNode[id] = e;
            }
        }

        if(nodeToId.find(start) == nodeToId.end()) {
            nodeToId[start] = ++id;
            IdToNode[id] = start;
        }
    }

    std::vector<int> starts;
    for(int i = 0; i < NUM_ELEMENTS; ++i) {
        if(adj[i].size() == 2) {
            starts.push_back(i);
        }
    }

    std::vector<int> sp(NUM_ELEMENTS, INT_MAX);

    for(auto s : starts) {
        dijkstra(s, sp, adj);
        std::cout << s << '\n';
    }

    int mx = -1;

    for(int i = 0; i < NUM_ELEMENTS; ++i) {
        if(sp[i] < INT_MAX) {
            if(sp[i] > mx) {
                mx = sp[i];
                ans = i;
            }
        }
    }

    int corner = 3;
    int vert = 1;

    int sr = std::sqrt(id + 1);
    std::vector<std::vector<int>> grid(sr, std::vector<int>(sr, -1));
    grid[0][0] = starts[corner];
    grid[0][1] = adj[starts[corner]][vert];
    grid[1][0] = adj[starts[corner]][vert ^ 1];

    std::vector<bool> vis(id + 1);
    vis[starts[corner]] = true;
    vis[adj[starts[corner]][vert]] = true;
    vis[adj[starts[corner]][vert ^ 1]] = true;

    bool iterate = true;
    while(iterate) {
        iterate = false;

        for(int i = 0; i < sr; ++i) {
            for(int j = 0; j < sr; ++j) {
                if(grid[i][j] != -1) continue;
                
                // set this one
                std::vector<int> l = j > 0 ? adj[grid[i][j - 1]] : std::vector<int>();
                std::vector<int> t = i > 0 ? adj[grid[i - 1][j]] : std::vector<int>();
                auto u = findNext(l, t, vis);

                if(u.size() == 1) {
                    // its unique
                    grid[i][j] = u[0];
                    vis[u[0]] = true;
                    iterate = true;
                }
            }
        }
    }

    std::vector<std::pair<int, int>> pairs(5);

    for(int i = 0; i < sr; ++i) {
        for(int j = 0; j < sr; ++j) {
            if(grid[i][j] == 1) {
                pairs[1] = {i, j};
            } else if(grid[i][j] == 2) {
                pairs[2] = {i, j};
            } else if(grid[i][j] == 3) {
                pairs[3] = {i, j};
            } else if (grid[i][j] == 2026) {
                pairs[4] = {i, j};
            }

            std::cout << grid[i][j] << " \n"[j == sr - 1];
        }
    }

    std::vector<std::pair<int, int>> coord = {
        {-1, -1},
        {47, 30},
        {29, 59},
        {56, 35}
    };

    std::cout << "2026 " << pairs[4].second << ' ' << pairs[4].first << '\n';

    for(int p = 1; p < 4; ++p) {
        auto [i, j] = pairs[p];
        auto [x, y] = coord[p];
        auto [t, s] = pairs[4];

        int dx = x - j;
        int dy = y - i;

        std::cout << dx << ' ' << dy << ' ';
        std::cout << "2026 would then be " << t + dy << ' ' << s + dx << '\n';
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