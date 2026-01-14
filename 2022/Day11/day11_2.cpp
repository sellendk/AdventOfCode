#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/11
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;

    const int rounds = 10000;

    std::vector<std::vector<long long>> items;
    std::vector<long long> factor;
    std::vector<long long> test;
    std::vector<std::pair<int, int>> recipient;
    
    std::string s;
    
    int cnt = 0;
    
    while(std::getline(std::cin, s)) {
        int mod = cnt % 7;
        
        if(mod == 0 || mod == 6) { ++cnt; continue; }
        
        if(mod == 1) {
            // items
            s += ',';
            std::vector<long long> start;
            
            auto pos = s.find(',');
            while(pos != std::string::npos) {
                start.push_back(std::stoll(s.substr(pos - 2, 2)));
                pos = s.find(',', pos + 1);
            }
            
            items.push_back(start);
        }
        
        if(mod == 2) {
            bool old = s.back() == 'd';
            
            if(old) {
                factor.push_back(LLONG_MAX);
            } else {   
                long long f = std::stoll(s.substr(s.rfind(' ') + 1, std::string::npos));
                factor.push_back(f);
                
                if(s.find('*') != std::string::npos) {
                    factor.back() *= -1LL;
                }
            }
        }
        
        if(mod == 3) {
            long long t = std::stoll(s.substr(s.rfind(' ') + 1, std::string::npos));
            test.push_back(t);
        }
        
        if(mod == 4) recipient.push_back({s.back() - '0', -1});
        
        if(mod == 5) recipient.back().second = s.back() - '0';
        
        ++cnt;
    }
    
    int monkeys = items.size();
    
    long long lcm = 1LL;
    for(auto t : test) lcm *= t;
    
    std::vector<std::pair<long long, long long>> inspections(monkeys);
    for(int i = 0; i < monkeys; ++i) inspections[i].second = i;
    
    for(int i = 0; i < rounds; ++i) {
        for(int j = 0; j < monkeys; ++j) {
            inspections[j].first += items[j].size();
            
            for(auto item : items[j]) {
                long long worry = 0;
                if(factor[j] == LLONG_MAX) worry = item * item;
                else if(factor[j] < 0) worry = std::abs(item * factor[j]);
                else worry = item + factor[j];

                worry %= lcm;
                
                if(worry % test[j] == 0) items[recipient[j].first].push_back(worry);
                else items[recipient[j].second].push_back(worry);
            }
            
            items[j].clear();
        }
    }
    
    std::sort(inspections.begin(), inspections.end());
    
    debugv(items, factor, test, recipient, inspections);

    ans = inspections[monkeys - 2].first * inspections[monkeys - 1].first;
    

    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}