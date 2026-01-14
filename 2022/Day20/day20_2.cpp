#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/20
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

void mix(
    std::vector<std::pair<long long, long long>>& nums,
    const std::vector<std::pair<long long, long long>>& og
) {
    long long n = nums.size();

    for(int i = 0; i < n; ++i) {
        long long move = og[i].first % (n - 1LL);
        if(move == 0) continue;

        long long id;
        
        for(int j = 0; j < n; ++j) {
            if(nums[j].second == i) {
                id = j;
                break;
            }
        }

        long long inc = move < 0 ? -1 : 1;

        //debug(id, og[i], move);
        long long lb = std::min(-move, move);
        long long ub = std::max(-move, move);
        
        for(long long j = 0; lb < j && j < ub; j += inc) {
            std::swap(nums[id], nums[(id + inc + n) % n]);
            id = (id + inc + n) % n;
        }
        //debug(nums);
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;

    long long key = 811589153LL;
    //long long key = 1LL;

    std::vector<std::pair<long long, long long>> og;

    while(std::getline(std::cin, s)) {
        og.push_back({std::stoll(s) * key, og.size()});
    }

    //debug(nums);

    auto nums = og;

    for(int i = 0; i < 10; ++i) {
        mix(nums, og);
    }

    int n = nums.size();

    for(int i = 0; i < n; ++i) {
        if(nums[i].first == 0) {
            long long move1000 = nums[(i + 1000) % n].first;
            long long move2000 = nums[(i + 2000) % n].first;
            long long move3000 = nums[(i + 3000) % n].first;
            debug(i, move1000, move2000, move3000);
            ans = move1000 + move2000 + move3000;
            break;
        }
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