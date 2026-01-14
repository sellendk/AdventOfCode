#include <bits/stdc++.h>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/3

bool isDigit(char c) {
    return '0' <= c && c <= '9';
}

int main() {
    // -------------------------------------------
    auto start = std::chrono::steady_clock::now();
    // -------------------------------------------

    int ans = 0;

    std::vector<std::string> sc;
    std::vector<std::vector<std::pair<int, int>>> nums;
    std::string s;

    int m = 0;
    int id = 0;
    while(std::cin >> s) {
        sc.push_back(s);

        m = s.length();
        nums.push_back({});
        nums.back().resize(m, {-1, -1});

        int cnt = 0;
        std::string num = "";
        for(int i = 0; i < m; ++i) {
            if(isDigit(s[i])) {
                cnt++;
                num.push_back(s[i]);
            }
            if(!isDigit(s[i]) || (i == m - 1)) {
                if(cnt) {
                    int start = i - cnt;
                    int end = i - 1;
                    int crr = std::stoi(num);
                    for(int j = start; j <= end; ++j) {
                        nums.back()[j] = {id, crr};
                    }

                    id++;
                }

                cnt = 0;
                num.clear();
            }
        }
    }

    int n = sc.size();

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(sc[i][j] == '*') {
                std::set<std::pair<int, int>> ns;
                for(int y = std::max(0, i - 1); y <= std::min(n - 1, i + 1); ++y) {
                    for(int x = std::max(0, j - 1); x <= std::min(m - 1, j + 1); ++x) {
                        ns.insert(nums[y][x]);
                    }
                }
                
                ns.erase({-1, -1});
                if(ns.size() == 2) {
                    ans += ns.begin()->second * ns.rbegin()->second;
                }
            }
        }
    }
    

    std::cout << ans << '\n';

    // -------------------------------------------
    auto end = std::chrono::steady_clock::now();
    auto dur = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Duration: " << dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}