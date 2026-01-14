#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/17
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    std::string s;
    std::vector<long long> program;
    std::vector<long long> combo = { 0, 1, 2, 3, 4, 5, 6 };

    for(int i = 0; i < 5; ++i) {
        std::getline(std::cin, s);
        auto pos = s.find(':') + 2;
        
        if(i == 0) combo[4] = std::stoll(s.substr(pos, std::string::npos));
        else if(i == 1) combo[5] = std::stoll(s.substr(pos, std::string::npos));
        else if(i == 2) combo[6] = std::stoll(s.substr(pos, std::string::npos));
        else {
            int n = s.length();
            for(int j = pos; j < n; j += 2) program.push_back(s[j] - '0');
        }
    }

    long long& A = combo[4];
    long long& B = combo[5];
    long long& C = combo[6];

    debug(A, B, C);
    debug(program);

    // 0 - adv: A = A / 2^combo[operand] (integer division)
    // 1 - bxl: B ^= operand
    // 2 - bst: B = combo[operand] % 8
    // 3 - jnz: if(A != 0) ip = operand
    // 4 - bxc: B ^= C (operand gets discarded)
    // 5 - out: std::cout << combo[operand] % 8 << ','
    // 6 - bdv: B = A / 2^combo[operand] (integer division)
    // 7 - cdv: C = A / 2^combo[operand] (integer division)

    int n = program.size();

    for(int ip = 0; ip < n; ip += 2) {
        int opcode = program[ip];
        int operand = program[ip + 1];

        switch(opcode) {
            case 0: A = A / (1 << combo[operand]); break;
            case 1: B ^= operand; break;
            case 2: B = combo[operand] % 8; break;
            case 3: if(A != 0LL) ip = operand - 2; break;
            case 4: B ^= C; break;
            case 5: std::cout << combo[operand] % 8 << ','; break;
            case 6: B = A / (1 << combo[operand]); break;
            case 7: C = A / (1 << combo[operand]); break;
            default: break;
        }
        //debug(opcode, operand, combo[operand], combo);
    }


    std::cout << '\n';
    debug(combo);
    //std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}