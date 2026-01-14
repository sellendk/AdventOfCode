#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/12
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long tt = 1000;
    long long ans = 0;

    for(int i = 0; i < tt; ++i) {
        std::string s, cnt;
        std::cin >> s >> cnt;

        std::vector<int> cnts;
        while(!cnt.empty()) {
            auto pos = cnt.find(',');
            if(pos == std::string::npos) {
                cnts.push_back(std::stoi(cnt));
                break;
            } else {
                cnts.push_back(std::stoi(cnt.substr(0, pos)));
                cnt.erase(0, pos + 1);
            }
        }

        auto tc = cnts;
        std::string crr = s;
        for(int j = 0; j < 4; ++j) {
            cnts.insert(cnts.begin(), tc.begin(), tc.end());
            s += "?" + crr;
        }
        s += ".";

        int n = s.length();
        int k = cnts.size();
        cnts.push_back(n + 1);

        std::vector<std::vector<std::vector<long long>>> f(n + 1, std::vector<std::vector<long long>>(k + 2, std::vector<long long>(n + 2)));

        f[0][0][0] = 1;
        for(int x = 0; x < n; ++x) {
            for(int y = 0; y < k + 1; ++y) {
                for(int z = 0; z < n + 1; ++z) {
                    long long cur = f[x][y][z];
                    if(cur == 0) continue;

                    if(s[x] == '.' || s[x] == '?') {
                        if(z == 0 || z == cnts[y - 1]) {
                            f[x + 1][y][0] += cur;
                        }
                    }
                    if(s[x] == '#' || s[x] == '?') {
                        f[x + 1][y + (z == 0 ? 1 : 0)][z + 1] += cur;
                    }
                }
            }
        }

        ans += f[n][k][0];

        // ???????????? 3, 2, 1
        // 012345678901
        // ???.??.?....
        // ....???.??.?
        // 3 = {0, 4}
        // 2 = {4, 8}
        // 1 = {7, 11}

        // 012345678901
        // .###.##.#...
        // .###....##.#
        // 2 = {5, 8}
        // 1 = {8, 11}

        // ?###??????????###??????????###??????????###??????????###????????
        // .????????.
        // .##.#.....
        // .....##.#.
        // tri(5) * tri(5) * tri(5) * tri(5) * tri(4)
        // 15 ^ 4 * 10
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}