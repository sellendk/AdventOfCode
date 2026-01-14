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
// part 2 implementation also works for one, 
// just need to change the ifs
// for my input it was 7 dmg and 3 armor:
// - longsword (7 dmg at 40 cost)
// - chainmail (2 armor at 31 cost)
// - +1 defense ring (1 armor at 20 cost)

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
        { 102, 0, 5 }
    };

    std::vector<std::vector<int>> rings = {
        { 25, 1, 0 },
        { 50, 2, 0 },
        { 100, 3, 0 },
        { 20, 0, 1 },
        { 40, 0, 2 },
        { 80, 0, 3 }
    };

    ans = LLONG_MAX;

    for(int pd = 0; pd <= 10; ++pd) {
        for(int pa = 0; pa <= 10; ++pa) {
            int player_dmg = std::max(1, pd - ba);
            int boss_dmg = std::max(1, bd - pa);
            int n = (bh + player_dmg - 1) / player_dmg;
            
            if((n - 1) * boss_dmg < 100) {
                debug(pd, pa);
                break;
                // we win with this config, calc costs now
                //int costs = ;
                //ans = std::min(ans, costs);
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