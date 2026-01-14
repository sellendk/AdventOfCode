#include <bits/stdc++.h>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/3

int main() {
    // -------------------------------------------
    auto start = std::chrono::steady_clock::now();
    // -------------------------------------------

    int ans = 0;

    std::vector<std::string> sc;
    std::string s;
    while(std::cin >> s) {
        sc.push_back(s);
    }

    int n = sc.size();
    int m = sc[0].size();

    for(int i = 0; i < n; ++i) {
        std::string num = "";
        int cnt = 0;
        for(int j = 0; j < m; ++j) {

            bool digit = '0' <= sc[i][j] && sc[i][j] <= '9';
            if(digit) {
                cnt++;
                num.push_back(sc[i][j]);
            }
            if(!digit || (j == m - 1)) {
                if(cnt) {
                    int start = j - cnt;
                    int end = j - 1;
                    for(int y = std::max(0, i - 1); y <= std::min(n - 1, i + 1); ++y) {
                        bool found = false;

                        for(int x = std::max(0, start - 1); x <= std::min(m - 1, end + 1); ++x) {
                            if((sc[y][x] != '.') && ((sc[y][x] < '0') || ('9' < sc[y][x]))) {
                                found = true;
                                break;
                            }
                        }

                        if(found) {
                            ans += std::stoi(num);
                            break;
                        }
                    }
                }

                cnt = 0;
                num.clear();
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