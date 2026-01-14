#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/23
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt


bool executeInstruction(
    int& i,
    unsigned int& a,
    unsigned int& b,
    const std::vector<std::string>& program
) {
    debug(i, a, b, program[i]);

    if(program[i][0] == 'h') {
        if(program[i].back() == 'a') a /= 2;
        else b /= 2;
        ++i;
    } else if(program[i][0] == 't') {
        if(program[i].back() == 'a') a *= 3;
        else b *= 3;
        ++i;
    } else if(program[i][0] == 'i') {
        if(program[i].back() == 'a') ++a;
        else ++b;
        ++i;
    } else {
        if(program[i][1] == 'm') {
            int offset = std::stoi(program[i].substr(5, std::string::npos));
            if(program[i][4] == '+') i += offset;
            else i -= offset;
        } else if(program[i][2] == 'e') {
            int offset = std::stoi(program[i].substr(8, std::string::npos));
            int tmp = i;
            if(program[i][4] == 'a' && (a % 2 == 0)) {
                if(program[i][7] == '+') i += offset;
                else i -= offset;
            } else if(program[i][4] == 'b' && (b % 2 == 0)) {
                if(program[i][7] == '+') i += offset;
                else i -= offset;
            }
            if(tmp == i) ++i;
        } else {
            int offset = std::stoi(program[i].substr(8, std::string::npos));
            int tmp = i;
            if(program[i][4] == 'a' && (a == 1)) {
                if(program[i][7] == '+') i += offset;
                else i -= offset;
            } else if(program[i][4] == 'b' && (b == 1)) {
                if(program[i][7] == '+') i += offset;
                else i -= offset;
            }
            if(tmp == i) ++i;
        }
    }


    return 0 <= i && i < program.size();
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    std::string s;
    
    unsigned int a = 1, b = 0;

    std::vector<std::string> program;

    while(std::getline(std::cin, s)) {
        program.push_back(s);
    }

    int i = 0;
    while(executeInstruction(i, a, b, program));

    debug(a, b);


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}