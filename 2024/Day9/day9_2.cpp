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
    std::vector<std::pair<int, int>> files, free;

    int id = 0;
    for(int i = 0; i < n; ++i) {
        int c = INT_MAX;
        int space = s[i] - '0';

        if(!(i & 1)) {
            // even index
            c = id++;
            if(space) files.push_back({space, fs.size()});
        } else {
            if(space) free.push_back({space, fs.size()});
        }

        for(int j = space; j > 0; --j) {
            fs.push_back(c);
        }
    }

    int sz = files.size();
    for(int i = sz - 1; i >= 0; --i) {
        const auto& [f, fi] = files[i];
        for(auto& [s, j] : free) {
            if(j > fi) break;
            if(f > s) continue;

            for(int k = 0; k < f; ++k) {
                fs[j + k] = i;
                fs[fi + k] = INT_MAX;
            }

            s -= f;
            j += f;
            break;
        }
    }

    n = fs.size();
    for(int i = 0; i < n; ++i) {
        if(fs[i] != INT_MAX) {
            ans += (long long)(i * fs[i]);
        }
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}