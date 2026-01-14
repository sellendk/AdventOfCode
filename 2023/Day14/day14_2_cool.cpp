#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/14
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

long long load(const std::vector<std::string>& p, int n, int m) {
    long long res = 0;

    for(int i = 0; i < n; ++i) {
        long long rocks = 0;
        for(int j = 0; j < m; ++j) {
            if(p[i][j] == 'O') rocks++;
        }
        res += rocks * (n - i);
    }

    return res;
}

void north(std::vector<std::string>& p, int n, int m) {
    for(int j = 0; j < m; ++j) {
        int mx = 0;
        for(int i = 0; i < n; ++i) {
            if(p[i][j] == 'O') {
                p[i][j] = '.';
                p[mx++][j] = 'O';
            }
            if(p[i][j] == '#') {
                mx = i + 1;
            }
        }
    }
}

void west(std::vector<std::string>& p, int n, int m) {
    for(int i = 0; i < n; ++i) {
        int mx = 0;
        for(int j = 0; j < m; ++j) {
            if(p[i][j] == 'O') {
                p[i][j] = '.';
                p[i][mx++] = 'O';
            }
            if(p[i][j] == '#') {
                mx = j + 1;
            }
        }
    }
}

void south(std::vector<std::string>& p, int n, int m) {
    for(int j = 0; j < m; ++j) {
        int mx = n - 1;
        for(int i = n - 1; i >= 0; --i) {
            if(p[i][j] == 'O') {
                p[i][j] = '.';
                p[mx--][j] = 'O';
            }
            if(p[i][j] == '#') {
                mx = i - 1;
            }
        }
    }
}

void east(std::vector<std::string>& p, int n, int m) {
    for(int i = 0; i < n; ++i) {
        int mx = m - 1;
        for(int j = m - 1; j >= 0; --j) {
            if(p[i][j] == 'O') {
                p[i][j] = '.';
                p[i][mx--] = 'O';
            }
            if(p[i][j] == '#') {
                mx = j - 1;
            }
        }
    }
}

void cycle(std::vector<std::string>& p, int n, int m) {
    north(p, n, m);
    west(p, n, m);
    south(p, n, m);
    east(p, n, m);
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    long long cycles = 1000000000LL;
    long long tt = cycles;

    std::string s;
    int id = -1;
    while(std::getline(std::cin, s)) {
        id++;
        std::vector<std::string> patterns = { s };

        while(std::getline(std::cin, s)) {
            if(s == "") break;
            patterns.push_back(s);
        }

        int n = patterns.size();
        int m = patterns[0].size();

        std::map<std::vector<std::string>, int> loads;
        int sz = 0;
        id = 0;
        auto crr = patterns;
        while(tt--) {
            cycle(crr, n, m);

            if(loads.find(crr) != loads.end()) {
                sz = id - loads[crr];
                break;
            } else {
                loads[crr] = id;
            }

            id++;
        }

        // get board id
        for(int i = 0; i < sz; ++i) {
            int bid = cycles - (id - sz + i + 1); // + 1 is important because of 0-indexed id
            if(bid % sz == 0) {
                id = (id - sz + i);
                break;
            }
        }

        for(auto ld : loads) {
            if(ld.second == id) {
                ans = load(ld.first, n, m);
                break;
            }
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