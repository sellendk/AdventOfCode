#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/23
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

std::vector<std::string> perm;

void permute(std::string& p, int l, int r) {
    if(l == r) {
        perm.push_back(p);
    } else {
        for(int i = l; i <= r; i++) {
            std::swap(p[l], p[i]);
            permute(p, l + 1, r);
            std::swap(p[l], p[i]);
        }
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0, ans2 = 0;

    std::string s = "abcdefghij";
    permute(s, 0, s.length() - 1);

    debug(perm.size());

    std::set<std::tuple<int, int, int>> combs;

    for(auto p : perm) {
        int ai = -1, bi = -1, ci = -1;
        int id = 0;
        for(auto c : p) {
            if(c == 'a') ai = id;
            if(c == 'b') bi = id;
            if(c == 'c') ci = id;
            id++;
        }

        if(ai + 1 < bi && bi + 1 < ci) {
            ans2++;

            if(combs.find({ai, bi, ci}) == combs.end()) {
                combs.insert({ai, bi, ci});
                ans++;
            }
        }
    }

    // int n = 4;
    // for(int m = 5; m <= 15; ++m) {
    //     std::vector<int> bumps(m, 1);

    //     for(int i = 1; i < n; ++i) {
    //         for(int j = m - 2; j >= 0; --j) {
    //             bumps[j] += bumps[j + 1];
    //         }
    //     }

    //     debug(m, bumps);
    // }


    std::cout << ans << ' ' << ans2 << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}