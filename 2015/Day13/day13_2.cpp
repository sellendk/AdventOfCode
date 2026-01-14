#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/13
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

long long tableHappiness(
    const std::vector<int>& table,
    const std::vector<std::vector<int>>& happiness
) {
    long long ret = 0;

    for(int i = 1; i < 10; ++i) {
        ret += happiness[table[i - 1]][table[i]];
        ret += happiness[table[i]][table[i - 1]];
    }


    return ret;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;

    int id = 0;
    char prv = 'a';

    std::unordered_map<std::string, int> ids;
    ids["Alice"]   = 0;
    ids["Bob"]     = 1;
    ids["Carol"]   = 2;
    ids["David"]   = 3;
    ids["Eric"]    = 4;
    ids["Frank"]   = 5;
    ids["George"]  = 6;
    ids["Mallory"] = 7;

    std::vector<std::vector<int>> happiness(9, std::vector<int>(9));
    
    while(std::getline(std::cin, s)) {
        int happ = s.find("lose") != std::string::npos ? -1 : 1;

        std::string l = s.substr(0, s.find(' '));
        std::string r = s.substr(s.rfind(' ') + 1, std::string::npos);
        r.pop_back();

        int i = ids[l];
        int j = ids[r];
        int v = 0;
        for(auto c : s) {
            if('0' <= c && c <= '9') {
                v *= 10;
                v += c - '0';
            }
        }

        debug(l, r, i, j, v);

        happiness[i][j] = happ * v;
    }

    std::vector<int> table(9);
    std::iota(table.begin(), table.end(), 0);

    int fac = 40320 * 9;

    for(int i = 0; i < fac; ++i) {
        table.push_back(table[0]);
        ans = std::max(ans, tableHappiness(table, happiness));
        table.pop_back();

        std::next_permutation(table.begin(), table.end());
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