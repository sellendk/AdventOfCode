#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2025/day/9
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

// make rectangles like manu said:
//
// look for direction of line (i.e. left to right or top to bottom)
// depending on direction, look for next higher/lower line
// that directly interferes with your line
// (not only just intersect on the edge!)
// 
// e.g.
// #-------#
//     #-----#
// is good, but
// #------#
//        #-----#
// is not
//
// this is somewhat of a scanline algoithm:
//
// look for the closest interesction line and take that as boundary
// for the rectangle
// then go through all corners and put them in a list for this rectangle
// 
// continue as long as the initial interval of your line is not invalid
// i.e. the rectangle will get thinner and thinner the more you
// progress through the other lines
// if the interval is r <= l, stop.
//
// this will yield all possible (valid) rectangles in the concave polygon
//
// then, first, for each rectangle, look which tiles are in it and 
// store it for each rectangle. lastly, iterate over all tile-pairs 
// for each rectangle and calculate its area. all tile-pairs will form
// valid rectangles at this point
//
// done.

// TODO: idea to improve for huge inputs
// evaluate rectangles instantly and stop when
// maximum rectangle is below current maximum area
// --> no need to store rectangles at all


bool evaluateRectangle(
    long long& ans,
    const std::vector<long long>& rect
) {
    return true;
}


void horizontalScan(
    long long l,
    long long r,
    long long y,
    long long j,
    const int inc,
    const int h,
    const std::vector<std::vector<long long>>& hor,
    std::vector<std::vector<long long>>& rects
) {
    if(r <= l) return;
    
    for(int i = j; 0 <= i && i < h; i += inc) {
        long long li = hor[i][0];
        long long ri = hor[i][1];
        long long yi = hor[i][2];

        //if(y == yi) continue;

        if(ri <= l || r <= li) continue;

        if( (l <= li && ri <= r) || (li <= l && r <= ri) ) {
            rects.push_back({l, r, y, yi, 0});
            horizontalScan(l, li, y, i + inc, inc, h, hor, rects);
            horizontalScan(ri, r, y, i + inc, inc, h, hor, rects);
            r = l;
        } else {
            rects.push_back({l, r, y, yi, 0});
            if(li < l) l = ri;
            else r = li;
        }

        if(r <= l) break;
    }
}


void verticalScan(
    long long t,
    long long b,
    long long x,
    long long j,
    const int inc,
    const int v,
    const std::vector<std::vector<long long>>& ver,
    std::vector<std::vector<long long>>& rects
) {
    if(b <= t) return;
    
    for(int i = j; 0 <= i && i < v; i += inc) {
        long long ti = ver[i][0];
        long long bi = ver[i][1];
        long long xi = ver[i][2];

        //if(x == xi) continue;

        if(bi <= t || b <= ti) continue;

        if( (t <= ti && bi <= b) || (ti <= t && b <= bi) ) {
            rects.push_back({x, xi, t, b, 1});
            verticalScan(t, ti, x, i + inc, inc, v, ver, rects);
            verticalScan(bi, b, x, i + inc, inc, v, ver, rects);
            t = b;
        } else {
            rects.push_back({x, xi, t, b, 1});
            if(ti < t) t = bi;
            else b = ti;
        }

        if(b <= t) break;
    }
}


long long getArea(
    long long x1, 
    long long y1,
    long long x2,
    long long y2
) {
    return (std::abs(x1 - x2) + 1LL) * (std::abs(y1 - y2) + 1LL);
}


long long getArea(
    std::pair<long long, long long> t1, 
    std::pair<long long, long long> t2
) {
    auto [x1, y1] = t1;
    auto [x2, y2] = t2;
    return (std::abs(x1 - x2) + 1LL) * (std::abs(y1 - y2) + 1LL);
}


bool isTopToBottom(
    const std::vector<long long>& line,
    const std::vector<std::pair<long long, long long>>& tiles
) {
    return tiles[line[3]].second < tiles[line[4]].second;
}


bool isLeftToRight(
    const std::vector<long long>& line,
    const std::vector<std::pair<long long, long long>>& tiles
) {
    return tiles[line[3]].first < tiles[line[4]].first;
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::pair<long long, long long>> tiles;

    long long mn_x = 0, mn_y = 0;
    long long mx_x = 0, mx_y = 0;

    while(std::getline(std::cin, s)) {
        auto pos = s.find(',');
        tiles.push_back({
            std::stoll(s.substr(0, pos)), 
            std::stoll(s.substr(pos + 1, std::string::npos))
        });

        mx_x = std::max(mx_x, tiles.back().first);
        mx_y = std::max(mx_y, tiles.back().second);
    }

    debug(mx_x, mx_y);

    int n = tiles.size();

    // {mn_x, mx_x, y}
    std::vector<std::vector<long long>> horizontal;

    // {mn_y, mx_y, x}
    std::vector<std::vector<long long>> vertical;

    for(int i = 0; i < n; ++i) {
        auto [x1, y1] = tiles[i];
        auto [x2, y2] = tiles[(i + 1) % n];

        if(x1 == x2) {
            vertical.push_back({
                std::min(y1, y2), 
                std::max(y1, y2), 
                x1, 
                i, 
                (i + 1) % n
            });
        }

        if(y1 == y2) {
            horizontal.push_back({
                std::min(x1, x2), 
                std::max(x1, x2), 
                y1,
                i, 
                (i + 1) % n
            });
        }
    }

    std::sort(horizontal.begin(), horizontal.end(), 
        [](const auto& t1, const auto& t2) {
            return t1[2] < t2[2];
        }
    );

    std::sort(vertical.begin(), vertical.end(), 
        [](const auto& t1, const auto& t2) {
            return t1[2] < t2[2];
        }
    );

    std::vector<std::vector<long long>> rects;

    int h = horizontal.size();
    int v = vertical.size();

    debug(h, v);
    //debugv(horizontal, vertical);

    for(int i = 0; i < h; ++i) {
        long long li = horizontal[i][0];
        long long ri = horizontal[i][1];
        long long yi = horizontal[i][2];
        
        if(isLeftToRight(horizontal[i], tiles)) {
            // look down
            horizontalScan(li, ri, yi, i + 1,  1, h, horizontal, rects);
        } else {
            // look up
            horizontalScan(li, ri, yi, i - 1, -1, h, horizontal, rects);
        }
    }
    
    debug("horizontal finished");
    
    for(int i = 0; i < v; ++i) {
        long long ti = vertical[i][0];
        long long bi = vertical[i][1];
        long long xi = vertical[i][2];
        
        if(!isTopToBottom(vertical[i], tiles)) {
            // look right
            verticalScan(ti, bi, xi, i + 1,  1, v, vertical, rects);
        } else {
            // look left
            verticalScan(ti, bi, xi, i - 1, -1, v, vertical, rects);
        }
    }
    
    debug("vertical finished");

    int sz = rects.size();
    debug(sz);
    
    for(int i = 0; i < sz; ++i) {
        std::vector<long long> points;

        long long l = std::min(rects[i][0], rects[i][1]);
        long long r = std::max(rects[i][0], rects[i][1]);
        long long t = std::min(rects[i][2], rects[i][3]);
        long long b = std::max(rects[i][2], rects[i][3]);
        
        for(int j = 0; j < n; ++j) {
            auto [x, y] = tiles[j];
            if(l <= x && x <= r && t <= y && y <= b) {
                points.push_back(j);
            }
        }

        int m = points.size();
        for(int j = 0; j < m; ++j) {
            for(int k = j; k < m; ++k) {
                long long area = getArea(tiles[points[j]], tiles[points[k]]);
                ans = std::max(ans, area);
            }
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