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

bool dfs(
    long long l, 
    long long r, 
    long long i, 
    const std::vector<long long>& program,
    long long iterations
) {
    if(i == iterations) {
        debug(l / 8LL);
        return true;
    }

    bool ret = false;

    for(long long j = l; j <= r; ++j) {
        std::vector<long long> combo = { 0, 1, 2, 3, j, 0, 0 };
        long long& A = combo[4];
        long long& B = combo[5];
        long long& C = combo[6];
        long long output = 0;

        for(int ip = 0; ip < iterations; ip += 2) {
            int opcode = program[ip];
            int operand = program[ip + 1];

            switch(opcode) {
                case 0: A = A / (1 << combo[operand]); break;
                case 1: B ^= operand; break;
                case 2: B = combo[operand] % 8; break;
                case 3: /*if(A != 0LL) ip = operand - 2;*/ break; // only one run anyway
                case 4: B ^= C; break;
                case 5: output = combo[operand] % 8LL; break;
                case 6: B = A / (1 << combo[operand]); break;
                case 7: C = A / (1 << combo[operand]); break;
                default: break;
            }
        } 
        
        if(output == program[iterations - 1 - i]) {
            ret |= dfs(j * 8LL, j * 8LL + 7LL, i + 1, program, iterations);
        }

        if(ret) break;
    }


    return ret;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    // the idea to solve this is to reverse engineer the solution
    // go from right to left and see what values for A give the desired output
    // e.g. for Program: 2,4,1,7,7,5,1,7,4,6,0,3,5,5,3,0
    // look at the right most value: 0
    // since we do integer division and this is the last digit, A is 0 after dividing it by 8
    // i.e. A has to be in [1, 7] and those are all values we need to consider
    // for all these values we do a single run and look what B % 8 equals
    // if it equals the digit we are currently looking at, then we go one digit to the left
    // i.e. we need to look at all As such that if we divide A by 8, we get the previous
    // successfull A, this means, A has to be in range [A_prv * 8, A_prv * 8 + 7] 
    // (mind the integer division)
    // recurse this process until we found a solution

    std::string s;

    std::vector<long long> program;
    // 0 - adv: A = A / 2^combo[operand] (integer division)
    // 1 - bxl: B ^= operand
    // 2 - bst: B = combo[operand] % 8
    // 3 - jnz: if(A != 0) ip = operand
    // 4 - bxc: B ^= C (operand gets discarded)
    // 5 - out: std::cout << combo[operand] % 8 << ','
    // 6 - bdv: B = A / 2^combo[operand] (integer division)
    // 7 - cdv: C = A / 2^combo[operand] (integer division)

    std::vector<long long> combo = { 1, 2, 3, 4, 5, 6 };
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

    long long iterations = program.size();
    dfs(1, 7, 0, program, iterations);


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}