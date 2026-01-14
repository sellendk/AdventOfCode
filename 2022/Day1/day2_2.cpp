#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/1
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

void insertIntoTopThree(
    long long crr,
    std::multiset<long long>& tt
) {
    if(tt.size() < 3) {
        tt.insert(crr);
    } else {
        if(crr > *tt.begin()) {
            tt.erase(tt.begin());
            tt.insert(crr);
        }
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    long long crr = 0;

    std::multiset<long long> tt;
    
    while(std::getline(std::cin, s)) {
        if(s.empty()) {
            insertIntoTopThree(crr, tt);
            
            crr = 0;
            continue;
        }
        
        crr += std::stoll(s);
    }
    
    insertIntoTopThree(crr, tt);

    for(const auto& c : tt) ans += c;
    

    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}