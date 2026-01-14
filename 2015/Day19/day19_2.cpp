#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/19
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

// two ways of doing this:
//
// 1: straight up Earley Parser
// 
// 2: transform ruleset into a context-free grammar in chomsky normal form
//    --> use CYK
//    a context free grammar in CNF only has two types of rules
//    1.) A -> BC (two non-terminal symbols)
//    2.) A -> a  (one terminal symbol)
//    DOESNT WORK THO! AT LEAST NOT NAIVELY. MAYBE SOME ETXRA STUFF NECESSARY
//
// 3.) be the greediest bitch possible and reverse the input string
//     --> there's only one possible way (so, no difficult stuff necessary)

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;

    std::unordered_map<std::string, std::vector<std::string>> replacements;
    std::unordered_map<std::string, std::string> reverse;

    while(std::getline(std::cin, s)) {
        if(s.empty()) continue;

        auto pos = s.find("=");

        if(pos != std::string::npos) {
            auto l = s.substr(0, pos - 1);
            auto r = s.substr(pos + 3, std::string::npos);

            replacements[l].push_back(r);
            reverse[r] = l;
        } else {
            break;
        }
    }
    
    while(s.length() > 3) {
        for(const auto& [r, l] : reverse) {
            auto pos = s.find(r);
            if(pos != std::string::npos) {
                s.replace(pos, r.length(), l);
                ++ans;
            }
        }
    }

    debug(s);


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}