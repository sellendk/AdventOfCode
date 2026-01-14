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
// 6555315065024

long long tri(long long t) {
    return (t * (t + 1LL)) / 2LL;
}

long long fac(long long f) {
    long long res = 1;
    for(long long i = 1; i <= f; ++i) {
        res *= f;
    }
    return res;
}

long long binom(long long n, long long k) {
    long long num = fac(n);
    long long den = fac(k) * fac(n - k);
    return num / den;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long tt = 1;
    long long ans = 1;

    std::vector<std::string> springs(tt);
    for(int i = 0; i < tt; ++i) {
        std::string cnt;
        std::cin >> springs[i] >> cnt;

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
        std::string crr = springs[i];
        for(int j = 0; j < 4; ++j) {
            cnts.insert(cnts.begin(), tc.begin(), tc.end());
            springs[i] += "?" + crr;
        }

        int n = cnts.size();
        int m = springs[i].length();
        int length = n - 1;
        for(auto c : cnts) length += c;

        crr = springs[i];

        std::vector<int> marks;
        std::vector<std::pair<int, int>> runs;
        int run = 0;
        int start = 0;
        for(int j = 0; j < m; ++j) {
            if(crr[j] != '.') {
                if(run == 0) start = j;
                run++;
            }
            if(crr[j] == '.' || j == m - 1) {
                if(run > 0) runs.push_back({start, run});
                run = 0;
            }

            if(crr[j] == '?') {
                marks.push_back(j);
            }
        }

        debugv(cnts, runs);

        std::vector<int> starts(n), ends(n);

        std::string tmp = crr;
        int forced = 0, opt = 0, cj = 0;
        for(int k = 0; k < m; ++k) {
            bool force = false;
            while(k < m && tmp[k] == '#') {
                forced++;
                k++;
                force = true;
            }
            if(force) k--;

            if(forced > cnts[cj]) {
                while(cnts[cj] < forced) {
                    cj--;
                }
            }

            if(opt + forced >= cnts[cj]) {
                starts[cj] = k - cnts[cj] + 1;
                k++;
                cj++;
                forced = 0;
                opt = 0;
                continue;
            }

            if(tmp[k] == '?') {
                opt++;
            }

            if(opt + forced >= cnts[cj]) {
                if(tmp[k + 1] == '#') {
                    continue;
                }
                starts[cj] = k - cnts[cj] + 1;
                k++;
                cj++;
                forced = 0;
                opt = 0;
                continue;
            }

            if(tmp[k] == '.') {
                forced = 0;
                opt = 0;
            }
        }

        forced = 0, opt = 0, cj = n - 1;
        for(int k = m - 1; k >= 0; --k) {
            bool force = false;
            while(k >= 0 && tmp[k] == '#') {
                forced++;
                k--;
                force = true;
            }
            if(force) k++;

            if(forced > 0 && cj < 0) {
                cj = 0;
            }

            if(cj >= 0 && forced > cnts[cj]) {
                while(cnts[cj] < forced) {
                    cj++;
                }
            }

            if(cj >= 0 && opt + forced >= cnts[cj]) {
                ends[cj] = k;
                k--;
                cj--;
                forced = 0;
                opt = 0;
                continue;
            }

            if(tmp[k] == '?') {
                opt++;
            }

            if(cj >= 0 && opt + forced >= cnts[cj]) {
                if(tmp[k - 1] == '#') {
                    continue;
                }
                ends[cj] = k;
                k--;
                cj--;
                forced = 0;
                opt = 0;
                continue;
            }

            if(tmp[k] == '.') {
                forced = 0;
                opt = 0;
            }
        }

        debugv(tmp, starts, ends);

        std::vector<std::vector<int>> segs(runs.size());
        std::vector<int> lengths(n);
        for(int j = 0; j < n; ++j) {
            for(int k = 0; k < runs.size(); ++k) {
                int st = runs[k].first;
                int en = st + runs[k].second - 1;

                bool hl = st <= starts[j] && starts[j] <= en;
                bool hr = st <= ends[j] && ends[j] <= en;
                bool full = hl && hr;

                if(full) {
                    lengths[j] += ends[j] - starts[j] + 1;
                    segs[k].push_back(j);
                }
                else if(hl) {
                    lengths[j] += en - starts[j] + 1;
                    segs[k].push_back(j);
                }
                else if(hr) {
                    lengths[j] += ends[j] - st + 1;
                    segs[k].push_back(j);
                }
                if(starts[j] < st && en < ends[j]) {
                    segs[k].push_back(j);
                    lengths[j] += en - st + 1;
                }
            }
        }

        debug(lengths);

        long long mul = 0;
        long long triangle = 0, tric = 0, c = 0;
        for(int j = n - 1; j >= 0; --j) {
            if(lengths[j] == 1) {
                mul = 0;
                triangle = 0;
            } else {
                if(mul == 0) {
                    mul += lengths[j];
                    tric = tri(lengths[j]);
                    c = lengths[j];
                    triangle = lengths[j];
                } else {
                    long long fr = 1;
                    mul *= fr;
                    mul += (triangle / c) *  tric;
                    triangle *= triangle;
                }

                ans *= mul;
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