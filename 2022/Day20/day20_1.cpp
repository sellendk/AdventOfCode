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
    std::vector<std::pair<int, int>>& nums,
    const std::vector<std::pair<int, int>> og
) {
    int n = nums.size();

    for(int i = 0; i < n; ++i) {
        int move = og[i].first;
        if(move == 0) continue;

        int id;
        
        for(int j = 0; j < n; ++j) {
            if(nums[j].second == i) {
                id = j;
                break;
            }
        }

        int inc = move < 0 ? -1 : 1;

        //debug(id, og[i], move);
        int lb = std::min(-move, move);
        int ub = std::max(-move, move);

        //int np = (((id + og[i]) % n) + n) % n;
        
        for(int j = 0; lb < j && j < ub; j += inc) {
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

    std::vector<std::pair<int, int>> nums;

    while(std::getline(std::cin, s)) {
        nums.push_back({std::stoi(s), nums.size()});
    }

    //debug(nums);

    mix(nums, nums);

    int n = nums.size();

    for(int i = 0; i < n; ++i) {
        if(nums[i].first == 0) {
            int move1000 = nums[(i + 1000) % n].first;
            int move2000 = nums[(i + 2000) % n].first;
            int move3000 = nums[(i + 3000) % n].first;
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