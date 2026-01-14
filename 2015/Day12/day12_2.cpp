#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/12
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;

    
    while(std::getline(std::cin, s)) {
        int n = s.length();

        long long num = 0;
        std::vector<int> nums = { 0 };
        
        bool minus = false;
        std::vector<char> last_open_bracket = { '{' };

        for(int i = 2; i < n; ++i) {
            if( s[i - 2] == 'r' && 
                s[i - 1] == 'e' && 
                s[i] == 'd' && 
                last_open_bracket.back() == '{'
            ) {
                int open = 1;
                nums.pop_back();
                last_open_bracket.pop_back();

                while(open != 0) {
                    ++i;
                    if(s[i] == '{') ++open;
                    else if(s[i] == '}') --open;
                }

                continue;
            }

            char c = s[i];

            if(c == '{') {
                nums.push_back(0);
            } else if(c == '}') {
                int tmp = nums.back();
                nums.pop_back();

                if(nums.empty()) ans = tmp;
                else nums.back() += tmp;
            }

            if('0' <= c && c <= '9') {
                num *= 10;
                num += c - '0';
            } else {
                nums.back() += minus ? -num : num;
                num = 0;

                if(c == '-') minus = true;
                else minus = false;

                if(c == '{' || c == '[') last_open_bracket.push_back(c);
                if(c == '}' || c == ']') last_open_bracket.pop_back();
            }
        }

        ans += num;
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