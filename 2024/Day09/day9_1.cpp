#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/9
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

long long getHash(int i, int j) {
    return ((long long)i << 32) | (long long)j;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    while(std::getline(std::cin, s));

    int n = s.length();

    std::vector<int> fs;

    int id = 0;
    for(int i = 0; i < n; ++i) {
        int c = INT_MAX;

        if(!(i & 1)) {
            // even index
            c = id++;
        }

        for(int j = s[i] - '0'; j > 0; --j) {
            fs.push_back(c);
        }
    }

    n = fs.size();
    int i = 0;
    while(i < n) {
        if(fs[i] != INT_MAX) {
            ++i;
        } else {
            while(fs.back() == INT_MAX) {
                fs.pop_back();
                --n;
            }

            fs[i] = fs.back();
            fs.pop_back();
            --n;
        }
    }

    for(i = 0; i < n; ++i) {
        ans += (long long)(i * fs[i]);
    }

    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}