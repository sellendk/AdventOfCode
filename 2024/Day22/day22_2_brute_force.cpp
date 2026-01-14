#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/22
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------
    
    long long ans = 0LL;
    
    const long long prune = 16777216LL;

    std::string s;
    std::vector<long long> numbers;
    while(std::getline(std::cin, s)) {
        numbers.push_back(std::stoll(s));
    }

    int n = numbers.size();

    std::vector<std::vector<long long>> diff(n);
    std::vector<std::vector<long long>> nums(n);

    for(int i = 0; i < n; ++i) {
        nums[i].push_back(numbers[i]);

        for(int j = 0; j < 2000; ++j) {
            long long f = numbers[i] * 64LL;
            f ^= numbers[i];
            f %= prune;

            long long s = f / 32LL;
            s ^= f;
            s %= prune;

            long long t = s * 2048LL;
            t ^= s;
            t %= prune;

            numbers[i] = t;
            diff[i].push_back((numbers[i] % 10) - (nums[i].back() % 10));

            nums[i].push_back(numbers[i]);
        }
    }

    for(int a = -9; a <= 9; ++a) {
        debug(a);

        for(int b = -9; b <= 9; ++b) {
            if(a + b >  9) break;
            if(a + b < -9) continue;

            for(int c = -9; c <= 9; ++c) {
                if(a + b + c >  9) break;
                if(a + b + c < -9) continue;

                for(int d = -9; d <= 9; ++d) {
                    if(a + b + c + d > 9) break;
                    if(a + b + c + d < 0) continue;

                    long long mx = 0;

                    for(int i = 0; i < n; ++i) {
                    
                        for(int j = 3; j < 2000; ++j) {

                            if(diff[i][j - 3] == a && diff[i][j - 2] == b &&
                                diff[i][j - 1] == c && diff[i][j] == d) {
                                mx += (nums[i][j + 1] % 10LL);
                                break;
                            }

                        }

                    }

                    ans = std::max(ans, mx);

                }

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