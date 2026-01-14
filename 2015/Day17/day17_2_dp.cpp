#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/17
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

// two main ways:
// 1: dfs + memo
// 2: direct dp

long long dfs(
    int i,
    int liter,
    std::vector<std::vector<long long>>& memo,
    const std::vector<int>& container,
    const int n
) {
    if(liter == 0) return 1LL;
    if(i == n) return 0LL;

    if(memo[i][liter] != -1LL) return memo[i][liter];

    long long ret = 0;

    // skip this container
    ret += dfs(i + 1, liter, memo, container, n);

    // fill this one
    if(liter >= container[i]) {
        ret += dfs(i + 1, liter - container[i], memo, container, n);
    }


    return memo[i][liter] = ret;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;
    std::vector<int> container;

    while(std::getline(std::cin, s)) {
        container.push_back(std::stoll(s));
    }

    int n = container.size();
    
    // memo version
    // std::vector<std::vector<long long>> memo(n, std::vector<long long>(151));
    // ans = dfs(0, 150, memo, container, n);

    // dp version
    std::vector<std::vector<long long>> dp(n + 1, std::vector<long long>(151));
    dp[0][0] = 1;
    
    for(int j = 0; j < n; ++j) {
        for(int liter = 150; liter >= 0; --liter) {
            if(liter - container[j] >= 0) {
                for(int i = n; i >= 1; --i) { 
                    dp[i][liter] += dp[i - 1][liter - container[j]];
                }
            }
        }
    }

    for(int i = 1; i <= n; ++i) {
        debug(i, dp[i][150]);
        ans += dp[i][150];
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