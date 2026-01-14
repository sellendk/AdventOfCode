#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/8
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;
    std::vector<std::string> grid;

    while(std::getline(std::cin, s)) {
        int n = s.length();

        // need to account for the quotes at the ends
        // which got pruned by the input
        int mx = n;
        
        for(int i = 1; i < n; ++i) {
            if(s[i - 1] == '\\') {
                if(s[i] == 'x') {
                    mx -= 3;
                    i += 2;
                } else if(s[i] == '\\') {
                    --mx;
                    ++i;
                } else if(s[i] == '\"') {
                    --mx;
                    ++i;
                }
            }
        }
        
        ans += n + 2 - mx;
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}