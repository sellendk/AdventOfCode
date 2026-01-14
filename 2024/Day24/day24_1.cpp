#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/24
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

using t4s = std::tuple<std::string, std::string, std::string, std::string>;

// t4s getTuple(const std::string& s) {
//     t4s t;

//     if(s.find("AND") != std::string::npos) {
//         auto s0 = s.substr(0, 3);
//         auto s1 = s.substr(4, 3);
//         auto s2 = s.substr(8, 3);
//         auto s3 = s.substr(15, 3);
//         t = {s0, s1, s2, s3};
//     } else if(s.find("XOR") != std::string::npos) {
//         auto s0 = s.substr(0, 3);
//         auto s1 = s.substr(4, 3);
//         auto s2 = s.substr(8, 3);
//         auto s3 = s.substr(15, 3);
//         t = {s0, s1, s2, s3};
//     } else {
//         auto s0 = s.substr(0, 3);
//         auto s1 = s.substr(4, 2);
//         auto s2 = s.substr(7, 3);
//         auto s3 = s.substr(14, 3);
//         t = {s0, s1, s2, s3};
//     }

//     return t;
// }

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------
    
    long long ans = 0LL;

    std::string s;
    std::unordered_map<std::string, bool> wires;
    std::vector<t4s> gates;
    while(std::getline(std::cin, s)) {
        if(s.empty()) continue;

        if(s.find(':') != std::string::npos) {
            wires[s.substr(0, 3)] = s.back() - '0';
        } else {
            if(s.find("AND") != std::string::npos) {
                auto s0 = s.substr(0, 3);
                auto s1 = s.substr(4, 3);
                auto s2 = s.substr(8, 3);
                auto s3 = s.substr(15, 3);
                gates.push_back({s0, s1, s2, s3});
            } else if(s.find("XOR") != std::string::npos) {
                auto s0 = s.substr(0, 3);
                auto s1 = s.substr(4, 3);
                auto s2 = s.substr(8, 3);
                auto s3 = s.substr(15, 3);
                gates.push_back({s0, s1, s2, s3});
            } else {
                auto s0 = s.substr(0, 3);
                auto s1 = s.substr(4, 2);
                auto s2 = s.substr(7, 3);
                auto s3 = s.substr(14, 3);
                gates.push_back({s0, s1, s2, s3});
            }
        }
    }

    bool found = false;
    int n = gates.size();
    while(n) {
        for(int i = 0; i < n; ++i) {
            const auto& [w1, g, w2, w3] = gates[i];
            if(wires.find(w1) == wires.end()) continue;
            if(wires.find(w2) == wires.end()) continue;

            bool b1 = wires[w1];
            bool b2 = wires[w2];
            bool b3 = false;

            if(g == "AND") b3 = b1 & b2;
            if(g == "XOR") b3 = b1 ^ b2;
            if(g == "OR") b3 = b1 | b2;

            wires[w3] = b3;

            std::swap(gates[i], gates[n - 1]);
            --n; --i;
        }
    }

    std::set<std::string> bits;
    for(const auto& [wire, val] : wires) {
        if(wire[0] == 'z') bits.insert(wire);
    }

    long long bit = 1;
    std::string binary;
    for(const auto& wire : bits) {
        if(wires[wire]) ans += bit;
        binary += wires[wire] + '0';
        bit <<= 1;
    }

    std::reverse(binary.begin(), binary.end());
    debug(binary);


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}