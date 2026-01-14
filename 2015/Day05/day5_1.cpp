#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/5
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;
    std::vector<std::string> grid;

    while(std::getline(std::cin, s)) {
        std::vector<int> let(26);
        bool twice = false;
        bool clean = true;

        char prv = 0;

        for(auto c : s) {
            if(prv == 'a' && c == 'b') { clean = false; break; }
            if(prv == 'c' && c == 'd') { clean = false; break; }
            if(prv == 'p' && c == 'q') { clean = false; break; }
            if(prv == 'x' && c == 'y') { clean = false; break; }

            if(prv == c) twice = true;

            ++let[c - 'a'];

            prv = c;
        }

        bool vowel = 
            let['a' - 'a'] + 
            let['e' - 'a'] + 
            let['i' - 'a'] + 
            let['o' - 'a'] +
            let['u' - 'a'] >= 3;

        debug(s, vowel, twice, clean);
        ans += (int)(vowel & twice & clean);
    }

    int n = grid.size();
    int m = grid[0].size();




    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}