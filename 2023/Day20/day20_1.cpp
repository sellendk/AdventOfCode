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

    int tt = 1000;
    std::vector<long long> impulses(2);
    while(tt--) {
        impulses[0]++;
        std::queue<std::tuple<std::string, std::string, int>> q;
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
                for(auto m : modules[dst]) {
                    q.push({m, dst, imp});
                }
            }
        }
    }

    debug(impulses);
    ans = impulses[0] * impulses[1];
    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}