#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/22
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

using vi = std::vector<int>;
using vvi = std::vector<vi>;
using vvvi = std::vector<vvi>;


void getSub(std::string& input, std::vector<int>& coord, char del, int id) {
    auto pos = input.find(del, 0); 
    coord[id] = std::stoi(input.substr(0, pos)); 
    input.erase(0, pos + 1);
}

void setMinMax(std::vector<int>& dims, std::vector<int>& input) {
    if(input[0] > input[3]) std::swap(input[0], input[3]);
    if(input[1] > input[4]) std::swap(input[1], input[4]);
    if(input[2] > input[5]) std::swap(input[2], input[5]);

    dims[0] = std::min(dims[0], input[0]);
    dims[1] = std::min(dims[1], input[1]);
    dims[2] = std::min(dims[2], input[2]);
    dims[3] = std::max(dims[3], input[3]);
    dims[4] = std::max(dims[4], input[4]);
    dims[5] = std::max(dims[5], input[5]);
}

bool equalBricks(const std::vector<int>& b1, const std::vector<int>& b2) {
    int n = b1.size();
    for(int i = 0; i < n; ++i) {
        if(b1[i] != b2[i]) return false;
    }
    return true;
}

void setBrick(vvvi& cube, const std::vector<int>& brick, int val) {
    for(int x = brick[0]; x <= brick[3]; ++x) {
        for(int y = brick[1]; y <= brick[4]; ++y) {
            for(int z = brick[2]; z <= brick[5]; ++z) {
                cube[x][y][z] = val;
            }
        }
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;

    std::vector<std::vector<int>> bricks;
    std::vector<int> dims = {INT_MAX, INT_MAX, INT_MAX, 0, 0, 0};
    std::string s;
    while(std::getline(std::cin, s)) {
        std::vector<int> coord(6);
        getSub(s, coord, ',', 0);
        getSub(s, coord, ',', 2);
        getSub(s, coord, '~', 1);
        getSub(s, coord, ',', 3);
        getSub(s, coord, ',', 5);
        coord[4] = std::stoi(s);
        setMinMax(dims, coord);
        bricks.push_back(coord);
    }

    std::sort(bricks.begin(), bricks.end(), [](const auto& v1, const auto& v2) {
        if(v1[1] == v2[1]) {
            return v1[4] < v2[4];
        }

        return v1[1] < v2[1];
    });

    std::vector<std::set<int>> graph(bricks.size() + 1);
    std::set<int> disintegrate, dangerous;

    vvvi cube(dims[3] + 1, vvi(dims[4] + 1, vi(dims[5] + 1)));
    int id = 1;
    for(auto& brick : bricks) {
        disintegrate.insert(id);

        int collision = 0;
        int height = brick[4] - brick[1] + 1;
        for(int y = brick[1]; y >= 1; --y) {
            for(int x = brick[0]; x <= brick[3]; ++x) {
                for(int z = brick[2]; z <= brick[5]; ++z) {
                    if(cube[x][y][z]) {
                        collision = y;
                        goto stop;
                    }
                }
            }
        }

        stop:
        brick[1] = collision + 1;
        brick[4] = brick[1] + height - 1;
        for(int x = brick[0]; x <= brick[3]; ++x) {
            for(int z = brick[2]; z <= brick[5]; ++z) {
                if(cube[x][collision][z] != 0) {
                    graph[id].insert(cube[x][collision][z]);
                }
                for(int y = collision + 1; y < collision + 1 + height; ++y) {
                    cube[x][y][z] = id;
                }
            }
        }

        id++;
    }

    for(int i = 1; i < graph.size(); ++i) {
        for(auto g : graph[i]) {
            if(graph[i].size() == 1) {
                disintegrate.erase(g);
                dangerous.insert(g - 1);
            }
        }
    }

    auto nb = bricks;
    std::sort(nb.begin(), nb.end(), [](const auto& v1, const auto& v2) {
        if(v1[1] == v2[1]) {
            return v1[4] < v2[4];
        }

        return v1[1] < v2[1];
    });

    for(auto i : dangerous) {
        auto tmp = cube;
        setBrick(tmp, bricks[i], 0);

        for(auto brick : nb) {
            if(equalBricks(bricks[i], brick)) continue;

            int collision = 0;
            int dropped = brick[1];
            int height = brick[4] - brick[1] + 1;
            for(int y = brick[1] - 1; y >= 1; --y) {
                for(int x = brick[0]; x <= brick[3]; ++x) {
                    for(int z = brick[2]; z <= brick[5]; ++z) {
                        if(tmp[x][y][z]) {
                            collision = y;
                            goto stop2;
                        }
                    }
                }
            }

            stop2:
            setBrick(tmp, brick, 0);

            brick[1] = collision + 1;
            brick[4] = brick[1] + height - 1;

            if(dropped != brick[1]) ans++;

            setBrick(tmp, brick, 1);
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