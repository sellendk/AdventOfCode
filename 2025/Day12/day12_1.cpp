#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2025/day/12
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt


void rotateShape90ToLeft(std::vector<std::string>& shape) {
    auto tmp = shape;
    
    shape[0][0] = tmp[0][2];
    shape[0][1] = tmp[1][2];
    shape[0][2] = tmp[2][2];
    
    shape[1][0] = tmp[0][1];
    shape[1][1] = tmp[1][1];
    shape[1][2] = tmp[2][1];

    shape[2][0] = tmp[0][0];
    shape[2][1] = tmp[1][0];
    shape[2][2] = tmp[2][0];
}


void flipShape(std::vector<std::string>& shape) {
    std::swap(shape[0][0], shape[0][2]);
    std::swap(shape[1][0], shape[1][2]);
    std::swap(shape[2][0], shape[2][2]);
}


void createShapeRotationFlipList(
    const std::vector<std::vector<std::string>>& shapes,
    std::vector<std::vector<std::vector<std::string>>>& rotations
) {
    for(int i = 0; i < 6; ++i) {
        std::vector<std::vector<std::string>> rots;
        auto s = shapes[i];
        
        for(int j = 0; j < 4; ++j) {
            rotateShape90ToLeft(s);
            rots.push_back(s);
        }

        flipShape(s);

        for(int j = 0; j < 4; ++j) {
            rotateShape90ToLeft(s);
            rots.push_back(s);
        }

        rotations.push_back(rots);
    }
}


bool presentsGreaterSpace(
    const std::vector<int>& region,
    const std::vector<int>& presents,
    const std::vector<int>& volumes
) {
    int t = region[0] * region[1];
    int p = 0;

    for(int i = 0; i < 6; ++i) {
        p += presents[i] * volumes[i];
    }

    
    return p > t;
}


bool easyFit(
    const std::vector<int>& region,
    const std::vector<int>& presents
) {
    int n = region[0] / 3;
    int m = region[1] / 3;

    int cnt = 0;
    for(auto p : presents) cnt += p;


    return n * m >= cnt;
}


int getShapeVolume(const std::vector<std::string>& shape) {
    int ret = 0;

    for(const auto& r : shape) {
        ret += std::count(r.begin(), r.end(), '#');
    }


    return ret;
}


bool allPresentsFit(const std::vector<int>& presents) {
    for(auto p : presents) {
        if(p != 0) return false;
    }


    return true;
}


bool setShape(
    int i,
    int j,
    std::vector<std::string>& grid,
    const std::vector<std::string>& shape
) {
    for(int ii = 0; ii < 3; ++ii) {
        for(int jj = 0; jj < 3; ++jj) {
            if(shape[ii][jj] == '#' && grid[i + ii][j + jj] != '.') {
                return false;
            }
        }
    }

    for(int ii = 0; ii < 3; ++ii) {
        for(int jj = 0; jj < 3; ++jj) {
            if(shape[ii][jj] == '#') {
                grid[i + ii][j + jj] = '#';
            }
        }
    }


    return true;
}


void unsetShape(
    int i,
    int j,
    std::vector<std::string>& grid,
    const std::vector<std::string>& shape
) {
    for(int ii = 0; ii < 3; ++ii) {
        for(int jj = 0; jj < 3; ++jj) {
            if(shape[ii][jj] == '#') {
                grid[i + ii][j + jj] = '.';
            }
        }
    }
}


bool dfs(
    std::vector<std::string>& grid, 
    std::vector<int>& presents, 
    const std::vector<std::vector<std::string>>& rotations, 
    int n, 
    int m
) {
    if(allPresentsFit(presents)) return true;

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(grid[i][j] != '.') continue;

            for(int k = 0; k < 6; ++k) {
                if(presents[k]) {

                    for(const auto& shape : rotations) {
                        if(i + 2 < n && j + 2 < m && setShape(i, j, grid, shape)) {
                            --presents[k];

                            if(dfs(grid, presents, rotations, n, m)) return true;

                            ++presents[k];
                            unsetShape(i, j, grid, shape);
                        }
                    }

                }
            }
        }
    }


    return false;
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::vector<std::string>> shapes;
    std::vector<std::string> shape;
    std::vector<int> shape_volumes;
    std::vector<std::vector<int>> regions;
    std::vector<std::vector<int>> presents;

    while(std::getline(std::cin, s)) {
        if(s[1] == ':') {
            continue;
        } else if(s.empty()) {
            shapes.push_back(shape);
            shape_volumes.push_back(getShapeVolume(shape));
            shape.clear();
            continue;
        } else if(s[0] == '.' || s[0] == '#') {
            shape.push_back(s);
        } else {
            regions.push_back({
                std::stoi(s.substr(0, 2)), 
                std::stoi(s.substr(3, 2))
            });

            presents.push_back({
                std::stoi(s.substr(7, 2)), 
                std::stoi(s.substr(10, 2)), 
                std::stoi(s.substr(13, 2)), 
                std::stoi(s.substr(16, 2)), 
                std::stoi(s.substr(19, 2)), 
                std::stoi(s.substr(22, 2))
            });
        }
    }

    // create all rotations, flip of the shapes
    std::vector<std::vector<std::vector<std::string>>> rotations;
    createShapeRotationFlipList(shapes, rotations);

    int n = regions.size();

    for(int i = 0; i < n; ++i) {
        if(easyFit(regions[i], presents[i])) {
            ++ans;
        } else if(presentsGreaterSpace(regions[i], presents[i], shape_volumes)) {
            continue;
        } else {
            // completely unnessecary, since it never comes in here
            std::vector<std::string> grid(regions[i][0], std::string(regions[i][1], '.'));
            ans += dfs(grid, presents[i], rotations[i], regions[i][0], regions[i][1]);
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