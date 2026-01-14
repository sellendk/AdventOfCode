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

long long getHash(long long a, long long b, long long c, long long d) {
    a += 10LL;
    b += 10LL;
    c += 10LL;
    d += 10LL;

    long long hash = (a << 15) | (b << 10) | (c << 5) | d;
    return hash;
}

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

    const long long full = (1LL << 20) - 1LL;

    std::unordered_map<long long, long long> sequences;

    for(int i = 0; i < n; ++i) {
        std::unordered_set<long long> us;

        long long hash = getHash(0, diff[i][0], diff[i][1], diff[i][2]);

        for(int j = 3; j < 2000; ++j) {
            hash <<= 5;
            hash |= diff[i][j] + 10LL;
            hash &= full;

            if(us.find(hash) == us.end()) {
                us.insert(hash);
                sequences[hash] += nums[i][j + 1] % 10LL;
            }
        }
    }

    for(const auto& [s, c] : sequences) ans = std::max(ans, c);


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}