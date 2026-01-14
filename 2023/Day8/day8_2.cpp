#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/8

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long tt = 750;
    long long ans = 0;
    std::string instr;
    std::cin >> instr;

    int n = instr.length();
    std::map<std::string, std::pair<std::string, std::string>> ms;

    std::vector<std::string> seeds;

    while(tt--) {
        std::string s1, dummy1, s2, s3;
        std::cin >> s1 >> dummy1 >> s2 >> s3;
        
        s2.erase(0, 1);
        s2.pop_back();
        s3.pop_back();
        ms[s1] = {s2, s3};

        if(s1[2] == 'A') seeds.push_back(s1);
    }

    long long id = 0;
    long long cnt = 0;
    std::vector<std::string> cseeds = seeds;
    std::vector<long long> seed_cnt(cseeds.size());

    for(int i = 0; i < cseeds.size(); ++i) {
        id = 0;
        while(cseeds[i][2] != 'Z') {
            if(instr[id % n] == 'L') cseeds[i] = ms[cseeds[i]].first;
            else cseeds[i] = ms[cseeds[i]].second;

            seed_cnt[i]++;
            id++;
        }
    }

    ans = seed_cnt[0];
    for(auto s : seed_cnt) {
        ans = std::lcm(ans, s);
    }

    
    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}