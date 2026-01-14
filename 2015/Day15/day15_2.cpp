#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/15
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;
    
    while(std::getline(std::cin, s)) {
        break;
    }

    std::vector<std::vector<long long>> ingr = {
        {3, 0, 0, -3, 2}, // sugar
        {-3, 3, 0, 0, 9}, // sprinkles
        {-1, 0, 4, 0, 1}, // candy
        {0, 0, -2, 2, 8}  // chocolate
    };

    for(int a = 0; a <= 100; ++a) {

        for(int b = 0; b <= 100; ++b) {
            if(a + b > 100) break;

            for(int c = 0; c <= 100; ++c) {
                if(a + b + c > 100) break;

                for(int d = 0; d <= 100; ++d) {

                    if(a + b + c + d == 100) {
                        int cal = ingr[0][4] * a + ingr[1][4] * b + 
                                  ingr[2][4] * c + ingr[3][4] * d;
                        if(cal != 500) break;

                        std::vector<long long> score(4);

                        for(int k = 0; k < 4; ++k) {
                            score[k] = std::max(
                                0LL, 
                                ingr[0][k] * a + ingr[1][k] * b + 
                                ingr[2][k] * c + ingr[3][k] * d
                            );
                        }

                        ans = std::max(ans, score[0] * score[1] * score[2] * score[3]);
                        break;
                    }

                }

            }

        }
        
    }
    

    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}