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
    int used,
    std::vector<std::vector<std::vector<long long>>>& memo,
    const std::vector<int>& container,
    const int n
) {
    if(liter == 0) return 1LL;
    if(i == n) return 0LL;

    if(memo[i][liter][used] != -1LL) return memo[i][liter][used];

    long long ret = 0;

    // skip this container
    ret += dfs(i + 1, liter, used, memo, container, n);

    // fill this one
    if(liter >= container[i]) {
        ret += dfs(i + 1, liter - container[i], used + 1, memo, container, n);
    }


    return memo[i][liter][used] = ret;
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

    int mn = INT_MAX;
    
    std::vector<std::vector<std::vector<long long>>> memo(n, 
        std::vector<std::vector<long long>>(151, 
            std::vector<long long>(n + 1, 
                -1LL
            )
        )
    );

    dfs(0, 150, 0, memo, container, n);

    for(int used = 1; used <= n; ++used) {
        int mn = 0;
        for(int i = 0; i < n; ++i) {
            if(memo[i][container[i]][used] != -1) {
                mn = used + 1;
                debug(i, used, memo[i][container[i]][used]);
                ans += memo[i][container[i]][used];
            }
        }

        if(mn) break;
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