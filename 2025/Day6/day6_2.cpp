#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2025/day/6
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

long long getNum(
    const int j, 
    const int m, 
    const std::vector<std::string>& inputs
) {
    long long ret = 0;
    long long pow = 1;

    for(int i = m - 2; i >= 0; --i) {
        if(inputs[i][j] != ' ') {
            ret += (int)(inputs[i][j] - '0') * pow;
            pow *= 10LL;
        }
    }


    return ret;
}


long long addNums(const std::vector<long long>& nums) {
    long long add = 0;
    for(auto n : nums) add += n;
    return add;
}


long long multiplyNums(const std::vector<long long>& nums) {
    long long mul = 1;
    for(auto n : nums) mul *= n;
    return mul;
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::string> inputs;
    
    while(std::getline(std::cin, s)) {
        inputs.push_back(s);
    }

    int n = inputs[0].size();
    int m = inputs.size();

    std::vector<long long> nums;

    for(int j = n - 1; j >= 0; --j) {
        nums.push_back(getNum(j, m, inputs));

        if(inputs[m - 1][j] == '+') {
            ans += addNums(nums);
            
            --j;
            nums.clear();
        } else if(inputs[m - 1][j] == '*') {
            ans += multiplyNums(nums);

            --j;
            nums.clear();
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