#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/14
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

bool abyss(
    int i,
    int j,
    int l,
    int r,
    int b,
    std::vector<std::string>& cave
) {
    bool fall = true;

    while(fall) {
        fall = false;

        if(i + 1 > b) {
            return true;
        } else if(cave[i + 1][j] == '.') {
            ++i;
            fall = true;
        } else if(j - 1 < l) {
            return true;
        } else if(cave[i + 1][j - 1] == '.') {
            ++i;
            --j;
            fall = true;
        } else if(j + 1 > r) {
            return true;
        } else if(cave[i + 1][j + 1] == '.') {
            ++i;
            ++j;
            fall = true;
        }
    }


    cave[i][j] = 'o';
    return false;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;
    std::vector<std::string> cave(600, std::string(600, '.'));

    int gl = INT_MAX, gr = INT_MIN, gb = INT_MIN;
    
    while(std::getline(std::cin, s)) {
        std::vector<std::pair<int, int>> rocks;

        auto pos1 = s.find(',');
        auto pos2 = s.find(' ');
        int p = -4;
        
        while(pos1 != std::string::npos) {
            int x = std::stoi(s.substr(p + 4, pos1));
            int y = std::stoi(s.substr(pos1 + 1, pos2 - pos1 - 1));
            rocks.push_back({x, y});

            p = pos2;
            pos1 = s.find(',', pos2);
            pos2 = s.find(' ', pos1 + 1);
        }

        for(int k = 1; k < rocks.size(); ++k) {
            auto [l, t] = rocks[k - 1];
            auto [r, b] = rocks[k];

            int mn_x = std::min(l, r);
            int mx_x = std::max(l, r);
            int mn_y = std::min(t, b);
            int mx_y = std::max(t, b);

            gl = std::min(gl, mn_x);
            gr = std::max(gr, mx_x);
            gb = std::max(gb, mx_y);

            for(int i = mn_y; i <= mx_y; ++i) {
                for(int j = mn_x; j <= mx_x; ++j) {
                    cave[i][j] = '#';
                }
            }
        }
    }

    int si = 0, sj = 500;

    debug(gl, gr, gb);

    // for(int i = 0; i < cave.size(); ++i) {
    //     debug(cave[i]);
    // }

    while(!abyss(si, sj, gl, gr, gb, cave)) {
        ++ans;
    }

    // for(int i = 0; i < cave.size(); ++i) {
    //     debug(cave[i]);
    // }


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}