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

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::vector<long long>> inputs;
    std::vector<char> operands;
    
    while(std::getline(std::cin, s)) {
        std::vector<long long> input;

        int i = 0;
        while(s[i] == ' ') ++i;
        s.erase(0, i);
        
        while(!s.empty()) {
            auto pos = s.find(' ');
            
            if(pos != std::string::npos) {
                if(s[0] == '*' || s[0] == '+') {
                    operands.push_back(s[0]);
                } else {
                    input.push_back(std::stoll(s.substr(0, pos)));
                }
            } else {
                if(s[0] == '*' || s[0] == '+') {
                    operands.push_back(s[0]);
                } else {
                    input.push_back(std::stoll(s));
                }
                
                break;
            }

            while(s[pos] == ' ') ++pos;
            s.erase(0, pos);
        }
        debug(input);

        inputs.push_back(input);
    }

    if(inputs.back().empty()) inputs.pop_back();

    debug(operands);

    int n = inputs[0].size();
    for(int j = 0; j < n; ++j) {
        long long sol = 0;
        if(operands[j] == '*') sol = inputs[0][j] * inputs[1][j] * inputs[2][j] * inputs[3][j];
        else sol = inputs[0][j] + inputs[1][j] + inputs[2][j] + inputs[3][j];
        ans += sol;
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}