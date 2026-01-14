#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/13
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

std::pair<int, int> rl(
    const std::vector<std::string>& pattern, 
    int n, 
    int m, 
    std::pair<int, int> prv) 
{
    int rows = 0;
    for(int i = 0; i < n - 1; ++i) {
        bool horizontal = true;
        int u = i;
        int d = i + 1;

        while(u >= 0 && d < n) {
            if(pattern[u--] != pattern[d++]) {
                horizontal = false;
                break;
            }
        }

        if(horizontal) {
            if(prv.first != i + 1) {
                rows = i + 1;
                break;
            }
        }
    }

    int cols = 0;
    for(int i = 0; i < m - 1; ++i) {
        bool vertical = true;
        int l = i;
        int r = i + 1;
        while(l >= 0 && r < m) {
            for(int j = 0; j < n; ++j) {
                if(pattern[j][l] != pattern[j][r]) {
                    vertical = false;
                    break;
                }
            }
            
            if(!vertical) {
                break;
            } else {
                l--;
                r++;
            }
        }

        if(vertical) {
            if(prv.second != i + 1) {
                cols = i + 1;
                break;
            }
        }
    }


    return {rows, cols};
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;

    std::string s;
    int id = -1;
    while(std::getline(std::cin, s)) {
        id++;
        std::vector<std::string> patterns = { s };

        while(std::getline(std::cin, s)) {
            if(s == "") break;
            patterns.push_back(s);
        }

        long long n = patterns.size();
        int m = patterns[0].size();

        int num = 0;
        auto prv = rl(patterns, n, m, {0, 0});

        bool refl = false;
        for(int x = 0; x < n; ++x) {
            for(int y = 0; y < m; ++y) {
                auto tmp = patterns;
                if(tmp[x][y] == '#') tmp[x][y] = '.';
                else tmp[x][y] = '#';

                num = 0;
                auto crr = rl(tmp, n, m, prv);
                
                if(crr.first > 0 || crr.second > 0) {
                    debug(id, num, prv, crr);
                    ans += crr.second + 100 * crr.first;
                    refl = true;
                    break;
                }
           }

           if(refl) break;
        }
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}