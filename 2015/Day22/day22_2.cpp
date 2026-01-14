#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/22
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

std::vector<int> cost  = { 53, 73, 113, 173, 229 };
std::vector<int> dmg   = {  4,  2,   0,   0,   0 };
std::vector<int> timer = {  0,  0,   6,   6,   5 };
std::vector<int> armor = {  0,  0,   7,   0,   0 };
std::vector<int> mana  = {  0,  0,   0,   0, 101 };
std::vector<int> heal  = {  0,  2,   0,   0,   0 };

void dfs(
    int ph,
    int pm, 
    int bh,
    int bd,
    int shield,
    int poison,
    int recharge,
    int spend,
    bool turn,
    long long& ans
) {
    if(spend >= ans) return;

    // from "previous" turn
    if(bh <= 0) {
        ans = std::min(ans, (long long)spend);
        return;
    }

    // hard mode
    // at the start of each round, the player gets 1 damage
    if(--ph == 0) return;

    int arm = 0;

    // apply effects at the start of the round
    if(poison) {
        bh -= 3;
        --poison;
    }

    if(bh <= 0) {
        ans = std::min(ans, (long long)spend);
        return;
    }

    if(shield) {
        arm += 7;
        --shield;
    }

    if(recharge) {
        pm += 101;
        --recharge;
    }

    // play the actual turn
    if(turn) {
        // players turn
        // cast magic missile
        if(pm >= 53) {
            dfs(ph, pm - 53, bh - 4, bd, shield, poison, recharge, spend + 53, !turn, ans);
        } else {
            // "if you can't afford to cast any spell, you lose"
            return;
        }

        // cast drain
        if(pm >= 73) {
            dfs(ph + 2, pm - 73, bh - 2, bd, shield, poison, recharge, spend + 73, !turn, ans);
        }

        // cast shield
        if(pm >= 113 && !shield) {
            dfs(ph, pm - 113, bh, bd, 6, poison, recharge, spend + 113, !turn, ans);
        }

        // cast poison
        if(pm >= 173 && !poison) {
            dfs(ph, pm - 173, bh, bd, shield, 6, recharge, spend + 173, !turn, ans);
        }

        // cast magic missile
        if(pm >= 229 && !recharge) {
            dfs(ph, pm - 229, bh, bd, shield, poison, 5, spend + 229, !turn, ans);
        }
    } else {
        // bosses turn
        ph -= std::max(1, bd - arm);
        if(ph <= 0) return;

        dfs(ph, pm, bh, bd, shield, poison, recharge, spend, !turn, ans);
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    int player_hels = 50;
    int player_mana = 500;

    int boss_hels = 58;
    int boss_damasch = 9;

    ans = LLONG_MAX;

    dfs(50, 500, 58, 9, 0, 0, 0, 0, true, ans);



    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}