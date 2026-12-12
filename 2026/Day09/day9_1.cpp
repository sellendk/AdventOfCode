#include <bits/stdc++.h>
#include <thread>
// #ifdef LOCAL
// #include <cpinc/debug.h>
// #else
// #define debug(...)
// #define debugv(...)
// #endif

// https://adventofcode.com/2026/day/9
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

std::unordered_map<char, int> charToNum;
std::unordered_map<char, int> numToChar;
std::array<int, 13> cost = {};

constexpr inline long long binom(long long n, long long k) noexcept
{
    return
      (        k> n  )? 0 :          // out of range
      (k==0 || k==n  )? 1 :          // edge
      (k==1 || k==n-1)? n :          // first
      (     k+k < n  )?              // recursive:
      (binom(n-1,k-1) * n)/k :       //  path to k=1   is faster
      (binom(n-1,k) * n)/(n-k);      //  path to k=n-1 is faster
}

std::vector<std::string> stripAndSplit(const std::string& str, char delimiter) {
    std::vector<std::string> result;
    std::stringstream ss(str);
    std::string token;

    while (std::getline(ss, token, delimiter)) {
        while(!token.empty() && token.back() == ' ') token.pop_back();
        while(!token.empty() && token[0] == ' ') token = token.substr(1, token.length());
        result.push_back(token);
    }

    return result;
}

bool isValidTile(int t) {
    return std::popcount((size_t)t) == 2;
}

bool isOpenInDirectionD(char g, int d, bool forced = false) {
    if(forced && g == '.') return false;
    int tile = charToNum[g];
    return tile & d;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    charToNum['#'] = 0;
    charToNum['L'] = 3;
    charToNum['|'] = 5;
    charToNum['J'] = 9;
    charToNum['F'] = 6;
    charToNum['-'] = 10;
    charToNum['7'] = 12;
    charToNum['.'] = 15;

    numToChar[0] = '#';
    numToChar[3] = 'L';
    numToChar[5] = '|';
    numToChar[9] = 'J';
    numToChar[6] = 'F';
    numToChar[10] = '-';
    numToChar[12] = '7';
    numToChar[15] = '.';

    // |, - F, 7, L, J
    cost[charToNum['L']] = 11; // L: t - r
    cost[charToNum['|']] =  2; // |: t - b
    cost[charToNum['J']] = 13; // J: t - l
    cost[charToNum['F']] =  5; // F: r - b
    cost[charToNum['-']] =  3; // -: r - l
    cost[charToNum['7']] =  7; // 7: b - l

    // t - 1
    // r - 2
    // b - 4
    // l - 8

    long long ans = 0;
    std::string s;
    std::vector<std::string> grid;

    while(std::getline(std::cin, s)) {
        grid.push_back(s);
    }

    int n = grid.size();
    int m = grid[0].size();

    bool iterate = true;
    while(iterate) {
        iterate = false;

        for(int i = 0; i < n; ++i) {
            for(int j = 0; j < m; ++j) {
                if(grid[i][j] == '.') {
                    int tile = 0;
                    tile |= i > 0     && isOpenInDirectionD(grid[i - 1][j], 4, true) ? 1 : 0;
                    tile |= j + 1 < m && isOpenInDirectionD(grid[i][j + 1], 8, true) ? 2 : 0;
                    tile |= i + 1 < n && isOpenInDirectionD(grid[i + 1][j], 1, true) ? 4 : 0;
                    tile |= j > 0     && isOpenInDirectionD(grid[i][j - 1], 2, true) ? 8 : 0;

                    if(isValidTile(tile)) {
                        // if exatly two directions are viable, the tile is forced
                        grid[i][j] = numToChar[tile];
                        iterate = true;
                        continue;
                    }

                    tile = 0;
                    tile |= i > 0     && isOpenInDirectionD(grid[i - 1][j], 4) ? 1 : 0;
                    tile |= j + 1 < m && isOpenInDirectionD(grid[i][j + 1], 8) ? 2 : 0;
                    tile |= i + 1 < n && isOpenInDirectionD(grid[i + 1][j], 1) ? 4 : 0;
                    tile |= j > 0     && isOpenInDirectionD(grid[i][j - 1], 2) ? 8 : 0;

                    if(isValidTile(tile)) {
                        // if exatly two directions are viable, the tile is forced
                        grid[i][j] = numToChar[tile];
                        iterate = true;
                    }
                }
            }
        }
    }


    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(grid[i][j] != '#' && grid[i][j] != '.') {
                int base = cost[charToNum[grid[i][j]]];
                ans += base * (1 + i + j * 1000);
            }
        }
        std::cout << grid[i] << '\n';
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