#include <bits/stdc++.h>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/1

int main() {
    // -------------------------------------------
    auto start = std::chrono::steady_clock::now();
    // -------------------------------------------

    int tt = 1000;
    long long ans = 0;

    std::string digits[] = {"one", "two", "three", "four", "five"
        , "six", "seven", "eight", "nine"};
    
    while(tt--) {
        std::string s;
        std::cin >> s;

        int sz = s.length();
        std::vector<std::pair<int, int>> nums;

        for(int i = 0; i < 9; ++i) {
            int first = s.find(digits[i]);
            if(first != std::string::npos) {
                nums.push_back({first, i + 1});
            }
            
            int last = s.rfind(digits[i]);
            if(last != std::string::npos) {
                nums.push_back({last, i + 1});
            }
        }

        for(int i = 0; i < sz; ++i) {
            if('0' <= s[i] && s[i] <= '9') nums.push_back({i, s[i] - '0'});
        }

        std::sort(nums.begin(), nums.end());

        if(!nums.empty()) {
            int crr = 10 * nums[0].second + nums.back().second;
            ans += crr;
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