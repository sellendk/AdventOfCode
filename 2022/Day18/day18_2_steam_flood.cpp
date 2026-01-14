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

// ~3ms over ~265ms with brute force dfs for each droplet

bool isEdge(int i, int j, int k, int nx, int ny, int nz) {
    return i == 0 || j == 0 || k == 0 || i == ny - 1 || j == nx - 1 || k == nz - 1;
}


void dfs(
    int i,
    int j,
    int k,
    std::vector<std::vector<std::vector<bool>>>& steam,
    const std::vector<std::vector<std::vector<bool>>>& vol,
    const int nx,
    const int ny,
    const int nz
) {
    if(i - 1 >= 0 && !steam[i - 1][j][k] && !vol[i - 1][j][k]) {
        steam[i - 1][j][k] = true;
        dfs(i - 1, j, k, steam, vol, nx, ny, nz);
    }

    if(i + 1 < ny && !steam[i + 1][j][k] && !vol[i + 1][j][k]) {
        steam[i + 1][j][k] = true;
        dfs(i + 1, j, k, steam, vol, nx, ny, nz);
    }

    if(j - 1 >= 0 && !steam[i][j - 1][k] && !vol[i][j - 1][k]) {
        steam[i][j - 1][k] = true;
        dfs(i, j - 1, k, steam, vol, nx, ny, nz);
    }

    if(j + 1 < nx && !steam[i][j + 1][k] && !vol[i][j + 1][k]) {
        steam[i][j + 1][k] = true;
        dfs(i, j + 1, k, steam, vol, nx, ny, nz);
    }

    if(k - 1 >= 0 && !steam[i][j][k - 1] && !vol[i][j][k - 1]) {
        steam[i][j][k - 1] = true;
        dfs(i, j, k - 1, steam, vol, nx, ny, nz);
    }

    if(k + 1 < ny && !steam[i][j][k + 1] && !vol[i][j][k + 1]) {
        steam[i][j][k + 1] = true;
        dfs(i, j, k + 1, steam, vol, nx, ny, nz);
    }
}


int surfaceArea(
    int i,
    int j,
    int k,
    const std::vector<std::vector<std::vector<bool>>>& steam,
    const int nx,
    const int ny,
    const int nz
) {
    int area = 0;

    area += i - 1 >= 0 ? steam[i - 1][j][k] : 1;
    area += i + 1 < ny ? steam[i + 1][j][k] : 1;
    area += j - 1 >= 0 ? steam[i][j - 1][k] : 1;
    area += j + 1 < nx ? steam[i][j + 1][k] : 1;
    area += k - 1 >= 0 ? steam[i][j][k - 1] : 1;
    area += k + 1 < nz ? steam[i][j][k + 1] : 1;

    return area;
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;

    int nx = 0, ny = 0, nz = 0;

    std::vector<std::tuple<int, int, int>> droplets;

    while(std::getline(std::cin, s)) {
        auto pos = s.find(',');
        auto pos2 = s.find(',', pos + 1);

        int x = std::stoi(s.substr(0, pos));
        int y = std::stoi(s.substr(pos + 1, pos2 - pos - 1));
        int z = std::stoi(s.substr(pos2 + 1, std::string::npos));

        nx = std::max(nx, x + 1);
        ny = std::max(ny, y + 1);
        nz = std::max(nz, z + 1);

        droplets.push_back({y, x, z});
    }


    std::vector<std::vector<std::vector<bool>>> vol(ny, 
        std::vector<std::vector<bool>>(nx, 
            std::vector<bool>(nz,
                false
            )
        )
    );

    auto steam = vol;

    for(auto [i, j, k] : droplets) {
        vol[i][j][k] = true;
    }


    // flood volume with steam from edge
    for(int i = 0; i < nx; ++i) {
        for(int j = 0; j < ny; ++j) {
            for(int k = 0; k < nz; ++k) {
                if(isEdge(i, j, k, nx, ny, nz) && !steam[i][j][k] && !vol[i][j][k]) {
                    dfs(i, j, k, steam, vol, nx, ny, nz);
                }
            }
        }
    }
    
    for(int i = 0; i < ny; ++i) {
        for(int j = 0; j < nx; ++j) {
            for(int k = 0; k < nz; ++k) {
                if(vol[i][j][k]) {
                    ans += surfaceArea(i, j, k, steam, nx, ny, nz);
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