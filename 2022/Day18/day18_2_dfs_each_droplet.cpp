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

// ~265ms with brute force dfs for each droplet
// steam flooding only takes ~3ms


bool isEdge(int i, int j, int k, int n) {
    return i == 0 || j == 0 || k == 0 || i == n - 1 || j == n - 1 || k == n - 1;
}


bool dfs(
    int i,
    int j,
    int k,
    std::vector<std::vector<std::vector<bool>>>& vol,
    int n
) {
    if(isEdge(i, j, k, n)) return true;

    bool steamable = false;

    if(!vol[i - 1][j][k]) {
        vol[i - 1][j][k] = true;
        steamable |= dfs(i - 1, j, k, vol, n);
    }

    if(!steamable && !vol[i + 1][j][k]) {
        vol[i + 1][j][k] = true;
        steamable |= dfs(i + 1, j, k, vol, n);
    }

    if(!steamable && !vol[i][j - 1][k]) {
        vol[i][j - 1][k] = true;
        steamable |= dfs(i, j - 1, k, vol, n);
    }

    if(!steamable && !vol[i][j + 1][k]) {
        vol[i][j + 1][k] = true;
        steamable |= dfs(i, j + 1, k, vol, n);
    }

    if(!steamable && !vol[i][j][k - 1]) {
        vol[i][j][k - 1] = true;
        steamable |= dfs(i, j, k - 1, vol, n);
    }

    if(!steamable && !vol[i][j][k + 1]) {
        vol[i][j][k + 1] = true;
        steamable |= dfs(i, j, k + 1, vol, n);
    }


    return steamable;
}


bool steamable(
    int i,
    int j,
    int k,
    const std::vector<std::vector<std::vector<bool>>>& vol,
    int n
) {
    if(vol[i][j][k]) return false;
    auto vis = vol;
    return dfs(i, j, k, vis, n);
}


int surfaceArea(
    int i,
    int j,
    int k,
    int n,
    const std::vector<std::vector<std::vector<bool>>>& vol
) {
    int area = 0;

    area += i - 1 >= 0 ? steamable(i - 1, j, k, vol, n) : 1;
    area += i + 1  < n ? steamable(i + 1, j, k, vol, n) : 1;
    area += j - 1 >= 0 ? steamable(i, j - 1, k, vol, n) : 1;
    area += j - 1  < n ? steamable(i, j + 1, k, vol, n) : 1;
    area += k - 1 >= 0 ? steamable(i, j, k - 1, vol, n) : 1;
    area += k + 1  < n ? steamable(i, j, k + 1, vol, n) : 1;

    return area;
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