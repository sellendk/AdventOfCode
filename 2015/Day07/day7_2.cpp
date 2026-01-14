#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/7
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int simulate(
    std::vector<std::string> instr,
    std::unordered_map<std::string, unsigned short> reg
) {
    while(!instr.empty()) {
        int n = instr.size();
        std::vector<int> del;

        for(int i = 0; i < n; ++i) {
            const auto s = instr[i];
            
            if(s[0] == 'N') {
                auto pos1 = s.find(' ');
                auto pos2 = s.find(' ', pos1 + 1);
                auto from = s.substr(pos1 + 1, pos2 - pos1 - 1);
                auto to = s.substr(pos2 + 4, std::string::npos);
                if(reg.find(from) != reg.end()) {
                    reg[to] = ~reg[from];
                    del.push_back(i);
                }
            } else {
                auto pos1 = s.find(' ');
                auto pos2 = s.find(' ', pos1 + 1);
                auto pos3 = s.find(' ', pos2 + 1);

                if(pos3 == std::string::npos) {
                    auto from = s.substr(0, pos1);
                    auto to = s.substr(pos2 + 1, std::string::npos);
                    if(reg.find(from) != reg.end()) {
                        reg[to] = reg[from];
                        del.push_back(i);
                        continue;
                    }
                }

                auto l = s.substr(0, pos1);
                auto r = s.substr(pos2 + 1, pos3 - pos2 - 1);
                if('0' <= l[0] && l[0] <= '9') reg[l] = (unsigned short)std::stoi(l);
                if('0' <= r[0] && r[0] <= '9') reg[r] = (unsigned short)std::stoi(r);

                if(reg.find(l) != reg.end() && reg.find(r) != reg.end()) {
                    auto com = s.substr(pos1 + 1, pos2 - pos1 - 1);
                    auto to = s.substr(pos3 + 4, std::string::npos);

                    if(com == "AND") {
                        reg[to] = reg[l] & reg[r];
                    } else if(com == "OR") {
                        reg[to] = reg[l] | reg[r];
                    } else if(com == "LSHIFT") {
                        reg[to] = reg[l] << std::stoi(r);
                    } else {
                        reg[to] = reg[l] >> std::stoi(r);
                    }

                    del.push_back(i);
                }
            }
        }

        std::sort(del.begin(), del.end());
        while(!del.empty()) {
            instr.erase(instr.begin() + del.back());
            del.pop_back();
        }
    }


    return reg["a"];
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;
    std::vector<std::string> instr;
    std::unordered_map<std::string, unsigned short> reg;

    while(std::getline(std::cin, s)) {
        auto pos = s.find('-');
        bool has_let = false;

        for(int i = 0; i < pos; ++i) {
            if('a' <= s[i] && s[i] <= 'z') {
                has_let = true;
                break;
            }
        }

        if(has_let) {
            instr.push_back(s);
        } else {
            reg[s.substr(pos + 3, std::string::npos)] = std::stoi(s.substr(0, pos - 1));
        }
    }

    ans = simulate(instr, reg);
    debug(ans);
    reg["b"] = ans;
    ans = simulate(instr, reg);


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}