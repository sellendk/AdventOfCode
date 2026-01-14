#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/20
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

long long findMinX(std::vector<long long> num, std::vector<long long> rem, int k) 
{ 
    long long x = 1; // Initialize result 
  
    // As per the Chinese remainder theorem, 
    // this loop will always break. 
    while (true) 
    { 
        // Check if remainder of x % num[j] is  
        // rem[j] or not (for all j from 0 to k-1) 
        long long j; 
        for (j=0; j<k; j++ ) 
            if (x%num[j] != rem[j]) 
               break; 
  
        // If all remainders matched, we found x 
        if (j == k) 
            return x; 
  
        // Else try next number 
        x++; 
    } 
  
    return x; 
} 

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0, low = 0, high = 0;

    std::map<std::string, std::vector<std::string>> modules;
    std::map<std::string, std::map<std::string, int>> cons;
    std::map<std::string, int> ff;
    std::map<std::string, char> mt;
    std::vector<std::string> broadcaster;

    std::string s;
    while(std::getline(std::cin, s)) {
        char type = 'b';
        if(s[0] == '%' || s[0] == '&') {
            type = s[0];
            s.erase(0, 1);
        }

        auto pos = s.find(' ');
        std::string name = s.substr(0, pos);
        s.erase(0, pos + 4);

        std::vector<std::string> dest;

        while(!s.empty()) {
            auto pos = s.find(',');
            if(pos != std::string::npos) {
                dest.push_back(s.substr(0, pos));
            } else {
                dest.push_back(s);
                break;
            }
            s.erase(0, pos + 2);
        }

        mt[name] = type;
        if(type == '%') {
            ff[name] = 0;
            modules[name] = dest;
        } else if(type == '&') {
            modules[name] = dest;
        } else {
            broadcaster = dest;
        }
    }

    // check conjunction inputs
    for(auto m : modules) {
        for(auto mi : m.second) {
            if(mt[mi] == '&') {
                cons[mi][m.first] = 0;
            }
        }
    }

    std::set<std::string> cm;
    for(auto c : cons["gf"]) {
        cm.insert(c.first);
    }
    debug(cm);

    long long bp = 0;
    int tt = 10000;
    std::vector<long long> impulses(2);
    std::map<std::string, std::set<long long>> cycles;
    while(tt--) {
        bp++;
        impulses[0]++;
        std::queue<std::tuple<std::string, std::string, long long>> q;
        for(auto m : broadcaster) {
            q.push({m, "broadcaster", 0});
        }

        while(!q.empty()) {
            auto [dst, src, imp] = q.front();
            impulses[imp]++;
            q.pop();

            if(mt[dst] == '%') {
                if(imp == 0) {
                    ff[dst] ^= 1;
                    for(auto m : modules[dst]) {
                        q.push({m, dst, ff[dst]});
                    }
                }
            } else {
                cons[dst][src] = imp;

                bool high = true;
                for(auto m : cons[dst]) {
                    if(m.second == 0) {
                        high = false;
                        break;
                    }
                }

                imp = high ? 0 : 1;
                if(imp == 1 && cm.find(dst) != cm.end()) {
                    cycles[dst].insert(bp);
                }
                for(auto m : modules[dst]) {
                    q.push({m, dst, imp});
                }
            }
        }
    }

    long long lcm = *cycles.begin()->second.begin();
    for(auto cy : cycles) {
        //debug(cy.second);
        long long c0 = *cy.second.begin();
        lcm = std::lcm(lcm, c0);
    }


    debug(lcm, bp, impulses);
    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}