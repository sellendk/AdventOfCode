#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/21
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    std::string s;

    std::unordered_map<std::string, long long> val;
    std::unordered_map<std::string, std::vector<std::string>> op;

    while(std::getline(std::cin, s)) {
        auto pos = s.find(' ');
        std::string monkey = s.substr(0, pos - 1);

        if('0' <= s[pos + 1] && s[pos + 1] <= '9') {
            val[monkey] = std::stoi(s.substr(pos + 1, std::string::npos));
        } else {
            op[monkey] = { s.substr(6, 4), s.substr(11, 1), s.substr(13, 4) };
        }
    }

    while(!op.empty()) {
        debug(op.size());
        for(auto it = op.begin(); it != op.end();) {
            std::string m = it->first;
            auto o = it->second;

            if(val.find(o[0]) != val.end() && val.find(o[2]) != val.end()) {
                if(o[1] == "+") val[m] = val[o[0]] + val[o[2]];
                else if(o[1] == "-") val[m] = val[o[0]] - val[o[2]];
                else if(o[1] == "*") val[m] = val[o[0]] * val[o[2]];
                else val[m] = val[o[0]] / val[o[2]];

                it = op.erase(it);
            } else {
                ++it;
            }
        }
    }

    ans = val["root"];


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}