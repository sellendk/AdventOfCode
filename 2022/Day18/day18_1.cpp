#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/18
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int surfaceArea(
    int i,
    int j,
    int k,
    int n,
    const std::vector<std::vector<std::vector<bool>>>& vol
) {
    int covered = 0;

    covered += i - 1 >= 0 ? vol[i - 1][j][k] : 0;
    covered += i + 1  < n ? vol[i + 1][j][k] : 0;
    covered += j - 1 >= 0 ? vol[i][j - 1][k] : 0;
    covered += j - 1  < n ? vol[i][j + 1][k] : 0;
    covered += k - 1 >= 0 ? vol[i][j][k - 1] : 0;
    covered += k + 1  < n ? vol[i][j][k + 1] : 0;

    return 6 - covered;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;

    std::vector<std::vector<std::vector<bool>>> vol(25, 
        std::vector<std::vector<bool>>(25, 
            std::vector<bool>(25,
                false
            )
        )
    );

    while(std::getline(std::cin, s)) {
        auto pos = s.find(',');
        auto pos2 = s.find(',', pos + 1);

        int x = std::stoi(s.substr(0, pos));
        int y = std::stoi(s.substr(pos + 1, pos2 - pos - 1));
        int z = std::stoi(s.substr(pos2 + 1, std::string::npos));

        vol[y][x][z] = true;
    }

    for(int i = 0; i < 25; ++i) {
        for(int j = 0; j < 25; ++j) {
            for(int k = 0; k < 25; ++k) {
                if(vol[i][j][k]) {
                    ans += surfaceArea(i, j, k, 25, vol);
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