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

    long long n = 1000;
    long long ans = 0;

    std::vector<std::string> springs(n);

    for(int i = 0; i < n; ++i) {
        std::string cnt, crr;
        std::cin >> springs[i] >> cnt;
        crr = springs[i];

        int m = springs[i].length();

        std::vector<int> marks;
        for(int j = 0; j < m; ++j) {
            if(springs[i][j] == '?') {
                marks.push_back(j);
                crr[j] = '.';
            }
        }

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


        int num = marks.size();
        int mx = (1 << num) - 1;

        for(int j = 0; j <= mx; ++j) {
            std::string tmp = crr;
            for(int k = 0; k < num; ++k) {
                if(j & (1 << k)) {
                    tmp[marks[k]] = '#';
                }
            }
            //debug(tmp);

            // check if possible
            std::vector<int> runs;
            int run = 0;
            for(int k = 0; k < m; ++k) {
                if(tmp[k] == '#') run++;

                if(tmp[k] != '#' || k == m - 1) {
                    if(run > 0) runs.push_back(run);
                    run = 0;
                }
            }

            if(cnts.size() == runs.size()) {
                bool equal = true;
                for(int k = 0; k < cnts.size(); ++k) {
                    if(cnts[k] != runs[k]) {
                        equal = false;
                        break;
                    }
                }

                if(equal) ans++;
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