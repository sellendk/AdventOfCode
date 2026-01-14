#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/8
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

long long getHash(int i, int j) {
    return ((long long)i << 32) | (long long)j;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::vector<std::pair<int, int>>> inputs(130);
    int i = 0, n = 0;
    while(std::getline(std::cin, s)) {
        n = s.length();
        for(int j = 0; j < n; ++j) {
            if(s[j] != '.') {
                inputs[s[j]].push_back({i, j});
            }
        }
        ++i;
    }

    std::unordered_set<long long> us;

    for(int i = 0; i < 130; ++i) {
        int sz = inputs[i].size();

        for(int a = 0; a < sz; ++a) {
            auto [ay, ax] = inputs[i][a];

            for(int b = a + 1; b < sz; ++b) {
                auto [by, bx] = inputs[i][b];

                int x = bx - ax;
                int y = by - ay;

                int vx = bx + x;
                int vy = by + y;

                if(vx >= 0 && vx < n && vy >= 0 && vy < n) {
                    us.insert(getHash(vx, vy));
                    vx += x;
                    vy += y;
                }

                vx = ax - x;
                vy = ay - y;

                if(vx >= 0 && vx < n && vy >= 0 && vy < n) {
                    us.insert(getHash(vx, vy));
                    vx -= x;
                    vy -= y;
                }
            }

        }
        
    }

    ans = us.size();


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}