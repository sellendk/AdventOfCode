#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/19
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

void collectResources(
    const std::vector<int>& robots,
    std::vector<int>& resources
) {
    for(int i = 0; i < 4; ++i) {
        resources[i] += robots[i];
    }
}

void uncollectResources(
    const std::vector<int>& robots,
    std::vector<int>& resources
) {
    for(int i = 0; i < 4; ++i) {
        resources[i] -= robots[i];
    }
}

long long getHash(
    int rem,
    const std::vector<int>& robots,
    const std::vector<int>& resources
) {
    long long hash = 0;
    hash += rem;

    for(int i = 0; i < 4; ++i) {
        hash *= 100LL;
        hash += robots[i];
        hash *= 100LL;
        hash += resources[i];
    }


    return hash;
}

bool cantReachMax(
    int rem,
    int bots,
    int opened,
    int mx
) {
    // assume we can produce each minute one geode robot
    return opened + rem * bots + rem * (rem - 1) / 2 <= mx;
}

void numberGeodes(
    int rem,
    std::vector<int>& robots,
    std::vector<int>& resources,
    std::unordered_set<long long>& memo,
    const std::vector<int>& ore,
    const std::vector<int>& cly,
    const std::vector<int>& obs,
    const std::vector<int>& geo
) {
    if(rem == 33) {
        resources[4] = std::max(resources[4], resources[3]);
        return;
    }

    if(cantReachMax(33 - rem, robots[3], resources[3], resources[4])) return;

    long long hash = getHash(rem, robots, resources);
    if(memo.find(hash) != memo.end()) return;
    memo.insert(hash);

    int ret = resources[3];

    // dont create a robot if no resources available
    bool robot_created = false;
    
    // create ore robot
    if(resources[0] >= ore[0]) {
        robot_created = true;

        // collect resources
        collectResources(robots, resources);

        resources[0] -= ore[0];
        ++robots[0];

        numberGeodes(rem + 1, robots, resources, memo, ore, cly, obs, geo);

        --robots[0];
        resources[0] += ore[0];

        // uncollect resources
        uncollectResources(robots, resources);
    }

    // create clay robot
    if(resources[0] >= cly[0]) {
        robot_created = true;

        // collect resources
        collectResources(robots, resources);
        
        resources[0] -= cly[0];
        ++robots[1];

        numberGeodes(rem + 1, robots, resources, memo, ore, cly, obs, geo);

        --robots[1];
        resources[0] += cly[0];

        // uncollect resources
        uncollectResources(robots, resources);
    }

    // create obsidian robot
    if(resources[0] >= obs[0] && resources[1] >= obs[1]) {
        robot_created = true;

        // collect resources
        collectResources(robots, resources);
        
        resources[0] -= obs[0];
        resources[1] -= obs[1];
        ++robots[2];

        numberGeodes(rem + 1, robots, resources, memo, ore, cly, obs, geo);

        --robots[2];
        resources[0] += obs[0];
        resources[1] += obs[1];

        // uncollect resources
        uncollectResources(robots, resources);
    }

    // create geode robot
    if(resources[0] >= geo[0] && resources[2] >= geo[2]) {
        robot_created = true;

        // collect resources
        collectResources(robots, resources);
        
        resources[0] -= geo[0];
        resources[2] -= geo[2];
        ++robots[3];

        numberGeodes(rem + 1, robots, resources, memo, ore, cly, obs, geo);

        --robots[3];
        resources[0] += geo[0];
        resources[2] += geo[2];

        // uncollect resources
        uncollectResources(robots, resources);
    }

    // collect resources
    collectResources(robots, resources);

    // dont create robot
    numberGeodes(rem + 1, robots, resources, memo, ore, cly, obs, geo);

    // uncollect resources
    uncollectResources(robots, resources);


    return;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 1LL;
    
    std::string s;

    while(std::getline(std::cin, s)) {
        std::vector<int> nums;
        
        int num = 0;
        for(auto c : s) {
            if('0' <= c && c <= '9') {
                num *= 10;
                num += c - '0';
            } else {
                if(num) nums.push_back(num);
                num = 0;
            }
        }
        
        std::vector<int> ore      = { nums[1],       0,       0 };
        std::vector<int> clay     = { nums[2],       0,       0 };
        std::vector<int> obsidian = { nums[3], nums[4],       0 };
        std::vector<int> geode    = { nums[5],       0, nums[6] };
        
        long long id = nums[0];

        std::vector<int> robots = { 1, 0, 0, 0 };
        std::vector<int> resources = { 0, 0, 0, 0, 0 };

        std::unordered_set<long long> memo;

        numberGeodes(1, robots, resources, memo, ore, clay, obsidian, geode);
        debug(nums, id, resources[4]);

        ans *= resources[4];

        if(id == 3) break;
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