#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#include <cpinc/z3/include/z3++.h>
#else
#define debug(...)
#define debugv(...)
#endif

// g++ -std=c++17 -O3 -DLOCAL -o sol sol.cpp -LC:/msys64/ucrt64/include/cpinc/z3/bin -lz3 && sol.exe < input.txt
// g++ -std=c++17 -O3 -DLOCAL -o sol sol.cpp -IC:/msys64/ucrt64/include/cpinc/z3/include -LC:/msys64/ucrt64/include/cpinc/z3/bin -lz3 && sol.exe < input.txt

// https://adventofcode.com/2023/day/23
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

void getSub(std::string& input, std::vector<long long>& coord, char del, int id) {
    auto pos = input.find(del, 0); 
    coord[id] = std::stoll(input.substr(0, pos)); 
    input.erase(0, pos + 2);
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;

    std::string s;
    std::vector<std::vector<long long>> hails;
    while(std::getline(std::cin, s)) {
        std::vector<long long> coord(6);
        getSub(s, coord, ',', 0);
        getSub(s, coord, ',', 1);
        getSub(s, coord, '@', 2);
        getSub(s, coord, ',', 3);
        getSub(s, coord, ',', 4);
        coord[5] = std::stoll(s);
        hails.push_back(coord);
    }

    int n = hails.size();

    using namespace z3;
    z3::context c;

    z3::expr x = c.bool_const("x");
    z3::expr y = c.bool_const("y");
    z3::expr conjecture = (!(x && y)) == (!x || !y);
    
    z3::solver ss(c);
    // adding the negation of the conjecture as a constraint.
    ss.add(!conjecture);
    std::cout << ss << "\n";
    std::cout << ss.to_smt2() << "\n";
    
    for(int i = 0; i < n; ++i) {
        
    }

    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}