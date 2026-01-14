#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/21
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

// part 1 done by just eyeing the input

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    // boss does 8 damage and has 2 armor
    // this comes down to:
    //
    // if i win, i hit once more than the boss
    // so, in total i deal n * (pd - ba)
    // and the boss deals (n - 1) * (bd - pa)
    // for me to win, it needs to hold that
    // 100 <= n * (pd - ba) && 
    // n * (pd - ba) > (n - 1) * (bd - pa) &&
    // (n - 1) * (bd - pa) < 100

    int bh = 100;
    int bd = 8;
    int ba = 2;


    std::vector<std::vector<int>> weapons = {
        { 8, 4, 0 },
        { 10, 5, 0 },
        { 25, 6, 0 },
        { 40, 7, 0 },
        { 74, 8, 0 }
    };

    std::vector<std::vector<int>> armor = {
        { 13, 0, 1 },
        { 31, 0, 2 },
        { 53, 0, 3 },
        { 75, 0, 4 },
        { 102, 0, 5 },
        { 0, 0, 0}
    };

    std::vector<std::vector<int>> rings = {
        { 25, 1, 0 },
        { 50, 2, 0 },
        { 100, 3, 0 },
        { 20, 0, 1 },
        { 40, 0, 2 },
        { 80, 0, 3 },
        { 0, 0, 0},
        { 0, 0, 0}
    };

    ans = LLONG_MAX;

    // max damage you can build is 14
    // max armor you can build is 11

    for(int w = 0; w < 5; ++w) {
        for(int a = 0; a < 6; ++a) {
            for(int r1 = 0; r1 < 8; ++r1) {
                for(int r2 = r1 + 1; r2 < 8; ++r2) {
                    int pd = weapons[w][1] + rings[r1][1] + rings[r2][1];
                    int pa = armor[a][2] + rings[r1][2] + rings[r2][2];

                    int player_dmg = std::max(1, pd - ba);
                    int boss_dmg = std::max(1, bd - pa);

                    int n = (bh + player_dmg - 1) / player_dmg;
                    
                    if((n - 1) * boss_dmg < 100) {
                        // we lose with this config, calc costs now
                        long long cost = 
                            weapons[w ][0] + 
                              armor[a ][0] + 
                              rings[r1][0] + 
                              rings[r2][0];

                        if(cost < ans) {
                            debug(w, a, r1, r2, n, player_dmg, boss_dmg, cost);
                            ans = cost;
                        }
                    }
                }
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