#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/12
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int x[4] = { 0, -1, 0, 1 };
int y[4] = { -1, 0, 1, 0 };

void dfs(
    int i,
    int j,
    char c,
    int id,
    long long& area,
    long long& perimeter,
    const std::vector<std::string>& inputs,
    std::vector<std::vector<int>>& vis,
    int n
) {
    ++area;
    vis[i][j] = id;

    for(int k = 0; k < 4; ++k) {
        int ik = i + y[k];
        int jk = j + x[k];

        if(ik >= 0 && ik < n && jk >= 0 && jk < n) {
            if(inputs[ik][jk] == c) {
                if(vis[ik][jk] == 0) {
                    dfs(ik, jk, c, id, area, perimeter, inputs, vis, n);
                } else {
                    if(vis[ik][jk] != id) {
                        ++perimeter;
                    }
                }
            } else {
                ++perimeter;
            }
        } else {
            ++perimeter;
        }
    }
}

void getCorners(
    int id,
    const std::vector<std::vector<int>>& vis,
    std::vector<std::pair<long long, long long>>& regions,
    int n
) {
    for(int i = -1; i < n; ++i) {
        for(int j = -1; j < n; ++j) {

            int tl = i >= 0 && j >= 0 ? vis[i][j] : 0;
            int tr = i >= 0 && j + 1 < n ? vis[i][j + 1] : 0;
            int bl = i + 1 < n && j >= 0 ? vis[i + 1][j] : 0;
            int br = i + 1 < n && j + 1 < n ? vis[i + 1][j + 1] : 0;

            if(tl == tr && tr == bl && bl == br) continue;

            if( tl == br ) {
                if(tl != tr && tl != bl) {
                    regions[tl].second += 2LL;
                    ++regions[bl].second;
                    ++regions[tr].second;
                } else if( (tl == tr) ^ (tl == bl) ) {
                    ++regions[tl].second;
                    
                    if(tl == tr) ++regions[bl].second;
                    else ++regions[tr].second;
                }
            } 
            
            else if( bl == tr ) {
                if(bl != tl && bl != br) {
                    regions[bl].second += 2LL;
                    ++regions[tl].second;
                    ++regions[br].second;
                } else if( (bl == tl) ^ (bl == br) ) {
                    ++regions[bl].second;

                    if(bl == tl) ++regions[br].second;
                    else ++regions[tl].second;
                }
            }

            else if ( tl != tr && tl != bl && tl != tr &&
                      tr != bl && tr != br && bl != br ) {
                ++regions[tl].second;
                ++regions[tr].second;
                ++regions[bl].second;
                ++regions[br].second;
            }

            else {
                if(tl != tr && tl != bl && tl != tr) ++regions[tl].second;
                if(tr != tl && tr != bl && tr != br) ++regions[tr].second;
                if(bl != tl && bl != tr && bl != br) ++regions[bl].second;
                if(br != tl && br != tr && br != bl) ++regions[br].second;
            }

        }
    }
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::string> inputs;
    while(std::getline(std::cin, s)) {
        inputs.push_back(s);
    }

    int n = s.length();
    std::vector<std::vector<int>> vis(n, std::vector<int>(n));
    std::vector<std::pair<long long, long long>> regions = {{0, 0}};

    int id = 0;
    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < n; ++j) {
            if(vis[i][j] == 0) {
                ++id;
                regions.push_back({0, 0});

                dfs(i, j, inputs[i][j], id, regions[id].first, regions[id].second, inputs, vis, n);
                regions[id].second = 0LL;
                //debug(i, j, inputs[i][j], regions[id]);

                ans += regions[id].first * regions[id].second;
            }
        }
    }
    
    getCorners(id, vis, regions, n);

    for(const auto& [area, sides] : regions) {
        ans += area * sides;
    }
    
    
    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}