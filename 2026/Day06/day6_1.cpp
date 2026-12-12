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


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    std::string s;

    
    std::vector<std::vector<int>> adj(NUM_ELEMENTS);
    
    while(std::getline(std::cin, s)) {
        auto dash = s.find('-');
        int start = std::stoi(s.substr(0, dash));
        s = s.substr(dash + 1, s.length());
        auto end = splitInts(s);

        for(auto e : end) {
            adj[start].push_back(e);
            adj[e].push_back(start);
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


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}