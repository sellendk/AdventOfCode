#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/3
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int getPriority(char s) {
    int prio = (int)(s - 'a') + 1;
    if(s < 'a') prio += 58;
    return prio;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;

    std::vector<int> bs(53);
    int cnt = 0;
    
    while(std::getline(std::cin, s)) {
        int n = s.length();

        if(++cnt % 3 == 0) {
            for(int i = 0; i < n; ++i) {
                int prio = getPriority(s[i]);
                if(bs[prio] == 2) {
                    ans += prio;
                    break;
                }
            }

            bs.assign(53, 0);
        } else {
            std::vector<bool> vis(53);

            for(int i = 0; i < n; ++i) {
                int prio = getPriority(s[i]);

                if(!vis[prio]) {
                    ++bs[prio];
                    vis[prio] = true;
                }
            }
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