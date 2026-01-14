#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/6

int main() {
    // -------------------------------------------
    auto start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;

    // std::string dummy1;
    // std::vector<int> time(4), rec(4);
    // std::cin >> dummy1 >> time[0] >> time[1] >> time[2] >> time[3];
    // std::cin >> dummy1 >> rec[0]  >> rec[1]  >> rec[2]  >> rec[3];

    long long time = 42686985LL;
    long long record = 284100511221341LL;

    for(long long t = 1; t < time; ++t) {
        long long speed = t;
        long long dist = speed * (time - t);
        if(dist > record) ans++;
    }
    

    std::cout << ans << '\n';

    // -------------------------------------------
    auto end = std::chrono::steady_clock::now();
    auto dur = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Duration: " << dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}