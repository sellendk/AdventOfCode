#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/16
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;
    std::unordered_map<std::string, int> id;
    id["children"]    = 0;
    id["cats"]        = 1;
    id["samoyeds"]    = 2;
    id["pomeranians"] = 3;
    id["akitas"]      = 4;
    id["vizslas"]     = 5;
    id["goldfish"]    = 6;
    id["trees"]       = 7;
    id["cars"]        = 8;
    id["perfumes"]    = 9;
    
    // children, cats, samoyeds, pomeranians, akitas, vizslas, goldfish, trees, cars, perfumes
    std::vector<int> cmp =       { 1, 2, 1, 0, 1, 1, 0, 2, 1, 1 };
    std::vector<int> compounds = { 3, 7, 2, 3, 0, 0, 5, 3, 2, 1 };

    int cnt = 1;

    while(std::getline(std::cin, s)) {
        s += ',';
        
        std::vector<int> sue(10, INT_MAX);
        
        auto pos = s.find(':');
        s.erase(0, pos + 2);
        
        while(!s.empty()) {
            pos = s.find(':');
            auto pos2 = s.find(',');
            
            auto compound = s.substr(0, pos);
            auto val = std::stoi(s.substr(pos + 2, pos2 - pos - 2));

            sue[id[compound]] = val;

            s.erase(0, pos2 + 2);
        }

        bool is_real_aunt_sue = true;

        for(int i = 0; i < 10; ++i) {
            if(sue[i] == INT_MAX) continue;

            if(cmp[i] == 0 && sue[i] >= compounds[i]) {
                is_real_aunt_sue = false;
                break;
            } else if(cmp[i] == 1 && sue[i] != compounds[i]) {
                is_real_aunt_sue = false;
                break;
            } else if(cmp[i] == 2 && sue[i] <= compounds[i]) {
                is_real_aunt_sue = false;
                break;
            }
        }

        if(is_real_aunt_sue) {
            debug(cnt, sue);
            ans = cnt;
        }

        ++cnt;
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