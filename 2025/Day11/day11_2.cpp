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
const int svr = nameToNum("svr");
const int dac = nameToNum("dac");
const int fft = nameToNum("fft");

std::vector<int> path;

long long dfs(
    int i,
    int dc,
    std::vector<bool>& vis,
    std::vector<std::vector<long long>>& memo,
    const std::vector<std::vector<int>>& adj,
    int end
) {

    if(i == end) {
        //debug(path);
        return dc == 3;
        //return 1;
    }

    if(memo[i][dc] != -1) {
        //debug("early", path, memo[i], dc);
        return memo[i][dc];
    }

    long long ret = 0;

    for(auto j : adj[i]) {
        if(!vis[j]) {
            if(j == fft) dc |= 2;
            else if(j == dac) dc |= 1;

            path.push_back(j);
            
            vis[j] = true;
            ret += dfs(j, dc, vis, memo, adj, out);
            vis[j] = false;

            path.pop_back();

            if(j == fft) dc ^= 2;
            else if(j == dac) dc ^= 1;
        }
    }

    //if()
    return memo[i][dc] = ret;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;

    int n = 20000;

    std::unordered_set<std::string> us;
    int crr = 0;
    
    std::string s;
    std::vector<std::vector<int>> adj(n);
    std::vector<bool> vis(n);
    std::vector<std::vector<long long>> memo(n, std::vector<long long>(4, -1));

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

    debug(you, out, svr, fft, dac);

    vis[svr] = true;
    ans = dfs(svr, 0, vis, memo, adj, out);
    vis[svr] = false;

    // memo.assign(n, -1);
    
    // vis[fft] = true;
    // long long fft_to_dac = dfs(fft, 0, vis, memo, adj, dac);
    // vis[fft] = false;
    // debug(fft_to_dac);

    // memo.assign(n, -1);

    // vis[dac] = true;
    // long long dac_to_fft = dfs(dac, 0, vis, memo, adj, fft);
    // vis[dac] = false;
    // debug(dac_to_fft);


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}