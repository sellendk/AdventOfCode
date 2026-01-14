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

    int red = 12, green = 13, blue = 14;
    int id = 1;
    while(tt--) {
        std::string game, dummy;
        std::cin >> game >> dummy;
        debug(game, dummy);

        bool imp = false;

        while(true) {
            int x;
            std::string c;
            std::cin >> x >> c;

            bool br = (c.back() != ';') && (c.back() != ',');
            if(!br) c.pop_back();

            if(c == "red" && x > red) imp = true;
            if(c == "green" && x > green) imp = true;
            if(c == "blue" && x > blue) imp = true;

            if(br) break;
        }

        if(!imp) ans += id;
        id++;
    }

    std::cout << ans << '\n';

    // -------------------------------------------
    auto end = std::chrono::steady_clock::now();
    auto dur = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Duration: " << dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}