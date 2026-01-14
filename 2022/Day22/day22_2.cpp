#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/22
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

// this solution ONLY WORKS FOR MY INPUT
// this will break for every input that isnt that same cube shape

int getFace(const int i, const int j) {
    if(0 <= i && i < 50) {
        if(50 <= j && j < 100) {
            return 0;
        } else {
            return 1;
        }
    } else if(50 <= i && i < 100) {
        return 2;
    } else if(100 <= i && i < 150) {
        if(50 <= j && j < 100) {
            return 3;
        } else {
            return 4;
        }
    }


    return 5;
}


void wrapFace0Left (
    int& di,
    int& dj,
    int& d
) {
    di = 49 - di + 100;
    dj = 0;
    d = 0;
}

void wrapFace0Up (
    int& di,
    int& dj,
    int& d
) {
    di = dj + 100;
    dj = 0;
    d = 0;
}

void wrapFace0 (
    int& di,
    int& dj,
    int& d
) {
    if(d == 2) wrapFace0Left(di, dj, d);
    if(d == 3) wrapFace0Up(di, dj, d);
}


void wrapFace1Right (
    int& di,
    int& dj,
    int& d
) {
    di = 49 - di + 100;
    dj = 99;
    d = 2;
}

void wrapFace1Down (
    int& di,
    int& dj,
    int& d
) {
    di = dj - 50;
    dj = 99;
    d = 2;
}

void wrapFace1Up (
    int& di,
    int& dj,
    int& d
) {
    di = 199;
    dj = dj - 100;
    d = 3;
}

void wrapFace1 (
    int& di,
    int& dj,
    int& d
) {
    if(d == 0) wrapFace1Right(di, dj, d);
    if(d == 1) wrapFace1Down(di, dj, d);
    if(d == 3) wrapFace1Up(di, dj, d);
}


void wrapFace2Right (
    int& di,
    int& dj,
    int& d
) {
    dj = di + 50;
    di = 49;
    d = 3;
}

void wrapFace2Left (
    int& di,
    int& dj,
    int& d
) {
    dj = di - 50;
    di = 100;
    d = 1;
}

void wrapFace2 (
    int& di,
    int& dj,
    int& d
) {
    if(d == 0) wrapFace2Right(di, dj, d);
    if(d == 2) wrapFace2Left(di, dj, d);
}


void wrapFace3Right (
    int& di,
    int& dj,
    int& d
) {
    di = 149 - di;
    dj = 149;
    d = 2;
}

void wrapFace3Down (
    int& di,
    int& dj,
    int& d
) {
    di = dj + 100;
    dj = 49;
    d = 2;
}

void wrapFace3 (
    int& di,
    int& dj,
    int& d
) {
    if(d == 0) wrapFace3Right(di, dj, d);
    if(d == 1) wrapFace3Down(di, dj, d);
}


void wrapFace4Left (
    int& di,
    int& dj,
    int& d
) {
    di = 149 - di;
    dj = 50;
    d = 0;
}

void wrapFace4Up (
    int& di,
    int& dj,
    int& d
) {
    di = dj + 50;
    dj = 50;
    d = 0;
}

void wrapFace4 (
    int& di,
    int& dj,
    int& d
) {
    if(d == 2) wrapFace4Left(di, dj, d);
    if(d == 3) wrapFace4Up(di, dj, d);
}


void wrapFace5Right (
    int& di,
    int& dj,
    int& d
) {
    dj = di - 100;
    di = 149;
    d = 3;
}

void wrapFace5Down (
    int& di,
    int& dj,
    int& d
) {
    di = 0;
    dj = dj + 100;
    d = 1;
}

void wrapFace5Left (
    int& di,
    int& dj,
    int& d
) {
    dj = di - 100;
    di = 0;
    d = 1;
}

void wrapFace5 (
    int& di,
    int& dj,
    int& d
) {
    if(d == 0) wrapFace5Right(di, dj, d);
    if(d == 1) wrapFace5Down(di, dj, d);
    if(d == 2) wrapFace5Left(di, dj, d);
}


void wrap(
    int& di,
    int& dj,
    int& d
) {
    int face = getFace(di, dj);

    switch(face) {
        case 0: wrapFace0(di, dj, d); break;
        case 1: wrapFace1(di, dj, d); break;
        case 2: wrapFace2(di, dj, d); break;
        case 3: wrapFace3(di, dj, d); break;
        case 4: wrapFace4(di, dj, d); break;
        case 5: wrapFace5(di, dj, d); break;
        default: break;
    }
}


void move(
    int& i,
    int& j,
    int moves, 
    std::vector<std::string>& grid,
    int& d,
    const int dx[],
    const int dy[]
) {
    const int n = grid.size();
    const int m = grid[0].length();

    for(int k = 0; k < moves; ++k) {
        int di = i + dy[d];
        int dj = j + dx[d];
        int dd = d;

        if(di < 0 || di >= n || dj < 0 || dj >= m || grid[di][dj] == ' ') {
            int ti = i, tj = j;
            wrap(ti, tj, dd);
            di = ti;
            dj = tj;
        }

        // if(di < 0 || di >= n || dj < 0 || dj >= m) {
        //     wrap(di, dj, d);
        // }
        
        if(grid[di][dj] == '#') {
            // stop here
            return;
        } else {
            // grid[di][dj] == '.'
            i = di;
            j = dj;
            d = dd;
        }
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;

    std::string s;
    std::string path;
    std::vector<std::string> grid;

    bool instr = false;

    int mx_j = 0;

    // transition from face i with direction d
    // with a cube of shape:
    //  01
    //  2
    // 43
    // 5
    //
    // 0: top
    // 1: right
    // 2: back
    // 3: bottom
    // 4: left
    // 5: front

    while(std::getline(std::cin, s)) {
        if(s.empty()) {
            instr = true;
            continue;
        }

        if(instr) {
            path = s;
        } else {
            grid.push_back(s);
            mx_j = std::max(mx_j, (int)s.length());
        }
    }

    int n = grid.size();
    int m = grid[0].size();

    for(int i = 0; i < n; ++i) {
        grid[i].resize(mx_j, ' ');
    }

    int moves = 0;

    int d = 0;
    int dx[4] = { 1, 0, -1, 0 };
    int dy[4] = { 0, 1, 0, -1 };

    // determine starting position
    int si = 0, sj = 0;
    sj = grid[0].find('.');

    for(int i = 0; i < path.length(); ++i) {
        if('0' <= path[i] && path[i] <= '9') {
            moves *= 10;
            moves += path[i] - '0';
        } else {
            // move
            debug(si, sj, d, moves);
            move(si, sj, moves, grid, d, dx, dy);
            moves = 0;
            
            // change direction
            if(path[i] == 'R') d = (d + 1 + 4) % 4;
            else d = (d - 1 + 4) % 4;
        }
    }
    
    move(si, sj, moves, grid, d, dx, dy);
    debug(si, sj, d, moves);

    int spaces = 0;
    for(int i = 0; i < n; ++i) {
        spaces += std::accumulate(grid[i].begin(), grid[i].end(), ' ');
    }
    debug(n, m, spaces, mx_j);

    debug(si, sj, d);
    ans = (si + 1) * 1000 + (sj + 1) * 4 + d;

    // for(int i = 0; i < n; ++i) {
    //     debug(grid[i]);
    // }


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}