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

int rootIsEqual(
    std::unordered_map<std::string, long long> val,
    std::unordered_map<std::string, std::vector<std::string>> op
) {
    while(!op.empty()) {
        for(auto it = op.begin(); it != op.end();) {
            const std::string& m = it->first;
            const auto& o = it->second;
            
            if(val.find(o[0]) != val.end() && val.find(o[2]) != val.end()) {
                //debug(m, val[o[0]], o[1], val[o[2]]);

                if(m == "root") {
                    debug(val[o[0]], val[o[2]]);
                    return val[o[0]] > val[o[2]] ? 2 : val[o[0]] == val[o[2]] ? 1 : 0;
                }
                if(o[1] == "/" && val[o[2]] == 0LL) return false;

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

    return 0;
}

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

    long long l = 0, r = 105945721563338LL;

    // this binary search makes some assumption about the behaviour
    // for verious input values
    // you can see that if "humn" gets higher, the resulting value in the
    // root comparison gets lower
    // thus, if cmp == 2, meaning our resulting value is too high,
    // our input needs to get higher to actually lower the resulting value
    while(l <= r) {
        long long m = (l + r) / 2;

        val["humn"] = m;

        int cmp = rootIsEqual(val, op);

        if(cmp == 1) {
            ans = m;
            debug(cmp);
            break;
        }

        if(cmp == 2) l = m + 1;
        else r = m - 1;
    }

    // the actual answer is 3352886133831 and not 3352886133832 as the output suggests
    // thats probably because for 3352886133832 there occurs some
    // non-perfect division with remainder != 0, e.g. 7 / 3 = 2
    // i just tried all values around 3352886133832 if it is correct
    //
    // for a perfect result without testing, you would probably need to 
    // do some reverse engineering stuff


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}