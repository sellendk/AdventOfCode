#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/7
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

std::array<long long, 4> pows = { 1, 10, 100, 1000 };

int szll(long long i) {
    if(i <= 9) return 1;
    else if(i <= 99) return 2;
    return 3;
}

long long concatenate(long long l, long long r) {
    return l * pows[szll(r)] + r;
}

bool dfs(int i, long long crr, const std::vector<long long>& eq, int n) {
    if(i == n) return crr == eq[0];

    bool ret = dfs(i + 1, crr + eq[i], eq, n);
    if(!ret) ret |= dfs(i + 1, crr * eq[i], eq, n);
    if(!ret) ret |= dfs(i + 1, concatenate(crr, eq[i]), eq, n);

    return ret;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::vector<long long>> inputs;
    while(std::getline(std::cin, s)) {
        std::vector<long long> input;
        
        bool first = true;
        while(!s.empty()) {
            auto pos = s.find(' ');
            
            if(first) {
                first = false;
                input.push_back(std::stoll(s.substr(0, pos - 1)));
                s.erase(0, pos + 1);
                pos = s.find(' ');
            }
            
            if(pos != std::string::npos) {
                input.push_back(std::stoll(s.substr(0, pos)));
            } else {
                input.push_back(std::stoll(s));
                break;
            }

            s.erase(0, pos + 1);
        }

        inputs.push_back(input);
    }

    int n = inputs.size();
    for(int i = 0; i < n; ++i) {
        if(dfs(1, 0, inputs[i], inputs[i].size())) {
            ans += inputs[i][0];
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