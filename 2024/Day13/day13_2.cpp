#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/13
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<long long> inputs;
    while(std::getline(std::cin, s)) {
        if(s.empty()) continue;
        int n = s.length();
        long long tmp = 0;
        for(int i = 0; i < n; ++i) {
            bool num = '0' <= s[i] && s[i] <= '9';
            if(num) {
                tmp *= 10;
                tmp += (long long)(s[i] - '0');
            } 

            if(!num || i == n - 1) {
                if(tmp) inputs.push_back(tmp);
                tmp = 0;
            }
        }
    }

    int n = inputs.size();

    const long long upsi = 10000000000000LL;

    for(int i = 0; i < n; i += 6) {
        long long ax = inputs[i + 0], ay = inputs[i + 1];
        long long bx = inputs[i + 2], by = inputs[i + 3];
        long long  x = inputs[i + 4] + upsi, y = inputs[i + 5] + upsi;

        long long a = 0;
        std::unordered_set<long long> endings;

        while(true) {
            // check for cycles
            // at some point it will repeat, because x % m == (x * m) % m
            // so, at the latest after bx iterations, this will repeat and we will
            // never find a solution
            // (could also done via a loop over bx)
            long long mod = (x - a * ax) % bx;
            if(endings.find(mod) != endings.end()) break;

            if( mod == 0 ) {
                // here, we have the 'smallest' (in terms of a or b is smallest) solution for x
                // i.e. it holds that a * ax + b * bx == x
                // this must not mean its also the solution for y
                long long b = (x - a * ax) / bx;
                
                // since we know the relation of ax and bx (ax / bx), we know in what
                // ratio we can alter a and b such that the solution doesnt change
                // i.e. ax * br == bx * ar
                // and also t * ax * br == t * bx * ar
                // if a * ax + b * bx == x
                // then a * ax + b * bx + t * ax * br == x + t * bx * ar
                // then a * ax + b * bx + t * ax * br - t * bx * ar == x
                // then a * ax + b * bx + t * (ax * br - bx * ar) == x
                // then t * (ax * br - bx * ar) == x - a * ax - b * bx
                // then t == (x - a * ax - b * bx) / (ax * br - bx * ar)
                //
                // we scale a and b with t and ar / br
                // i.e. all a = a + t * ar and b = b - t * ar are valid solutions for x
                // since the t we use for x is the same as for y, we can use the above
                // equation for y and just calculate t
                // --> t == (y - a * ay - b * by) / (ay * br - by * ar)
                long long gcd = std::gcd(ax, bx);
                long long ar = ax / gcd, br = bx / gcd;

                long long num = y - a * ay - b * by;
                long long den = br * ay - ar * by;

                if(num % den == 0) {
                    long long t = num / den;
                    ans += (a + br * t) * 3LL + (b - ar * t);
                }

                break;
            }

            endings.insert(mod);

            ++a;
        }
    }
    
    
    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}