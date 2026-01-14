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
    
    while(tt--) {
        std::string s;
        std::cin >> s;

        int sz = s.length();
        std::vector<int> nums;

        for(int i = 0; i < sz; ++i) {
            if('0' <= s[i] && s[i] <= '9') nums.push_back(s[i] - '0');
        }

        if(!nums.empty()) {
            int crr = 10 * nums[0] + nums.back();
            //debug(crr);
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