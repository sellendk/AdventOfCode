#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/6
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;

    std::vector<std::vector<bool>> grid(1000, std::vector<bool>(1000, false));

    while(std::getline(std::cin, s)) {
        int n = s.length();

        bool toggle = s[1] == 'o';
        bool onoff = s[6] == 'n';

        int l = 0, r = 0, t = 0, b = 0;
        auto pos = s.find(',');

        int i = pos - 1;
        int p = 1;
        while('0' <= s[i] && s[i] <= '9') {
            l += p * (int)(s[i] - '0');
            p *= 10;
            --i;
        }

        i = pos + 1;
        while(i < n && '0' <= s[i] && s[i] <= '9') {
            t *= 10;
            t += s[i] - '0';
            ++i;
        }
        
        pos = s.find(',', pos + 1);
        i = pos - 1;
        p = 1;
        
        while('0' <= s[i] && s[i] <= '9') {
            r += p * (int)(s[i] - '0');
            p *= 10;
            --i;
        }

        i = pos + 1;
        while(i < n && '0' <= s[i] && s[i] <= '9') {
            b *= 10;
            b += s[i] - '0';
            ++i;
        }

        if(toggle) {
            for(i = t; i <= b; ++i) {
                for(int j = l; j <= r; ++j) {
                    grid[i][j] = !grid[i][j];
                }
            }
        } else {
            for(i = t; i <= b; ++i) {
                for(int j = l; j <= r; ++j) {
                    grid[i][j] = onoff;
                }
            }
        }

        debug(toggle, onoff, l, r, t, b);
    }

    int n = grid.size();
    int m = grid[0].size();

    debug(n, m);

    for(int i = 0; i < n; ++i) {
        ans += std::count(grid[i].begin(), grid[i].end(), true);
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}