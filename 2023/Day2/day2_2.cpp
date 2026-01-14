#include <bits/stdc++.h>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/2

int main() {
    // -------------------------------------------
    auto start = std::chrono::steady_clock::now();
    // -------------------------------------------

    int tt = 100;
    long long ans = 0;

    while(tt--) {
        std::string game, dummy;
        std::cin >> game >> dummy;

        bool imp = false;
        long long mnr = 0, mng = 0, mnb = 0;

        while(true) {
            long long x;
            std::string c;
            std::cin >> x >> c;

            bool br = (c.back() != ';') && (c.back() != ',');
            if(!br) c.pop_back();

            if(c == "red") mnr = std::max(mnr, x);
            if(c == "green") mng = std::max(mng, x);
            if(c == "blue") mnb = std::max(mnb, x);;

            if(br) break;
        }

        long long power = mnr * mng * mnb;
        ans += power;
    }

    std::cout << ans << '\n';

    // -------------------------------------------
    auto end = std::chrono::steady_clock::now();
    auto dur = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Duration: " << dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}