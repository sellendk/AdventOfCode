#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#include <cpinc/eigen/Eigen/Geometry>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/23
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

void getSub(std::string& input, std::vector<long long>& coord, char del, int id) {
    auto pos = input.find(del, 0); 
    coord[id] = std::stoll(input.substr(0, pos)); 
    input.erase(0, pos + 2);
}

bool isParallel(std::vector<long long> mn, std::vector<long long> mx) {
    if(std::abs(mn[3]) > std::abs(mx[3])) {
        std::swap(mn, mx);
    }

    if(std::abs(mx[3]) % std::abs(mn[3]) == 0) {
        long long t = mx[3] / mn[3];
        if(mn[4] * t == mx[4]) return true;
    }

    return false;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    long long mn = 200000000000000LL;
    long long mx = 400000000000000LL;

    std::string s;
    std::vector<std::vector<long long>> hails;
    while(std::getline(std::cin, s)) {
        std::vector<long long> coord(6);
        getSub(s, coord, ',', 0);
        getSub(s, coord, ',', 1);
        getSub(s, coord, '@', 2);
        getSub(s, coord, ',', 3);
        getSub(s, coord, ',', 4);
        coord[5] = std::stoll(s);
        hails.push_back(coord);
    }

    int n = hails.size();

    using Line2 = Eigen::Hyperplane<double, 2>;
    using Vec2 = Eigen::Vector2d;

    for(int i = 0; i < n - 1; ++i) {
        Vec2 vi1(hails[i][0], hails[i][1]);
        Vec2 vi2(hails[i][0] + hails[i][3], hails[i][1] + hails[i][4]);

        for(int j = i + 1; j < n; ++j) {
            if(isParallel(hails[i], hails[j])) continue;
            //debugv(hails[i], hails[j]);

            Vec2 vj1(hails[j][0], hails[j][1]);
            Vec2 vj2(hails[j][0] + hails[j][3], hails[j][1] + hails[j][4]);

            Line2 hi = Line2::Through(vi1, vi2);
            Line2 hj = Line2::Through(vj1, vj2);

            Vec2 ip = hi.intersection(hj);
            //debug(ip[0], ip[1]);

            std::vector<double> di = {ip[0] - hails[i][0], ip[1] - hails[i][1]};
            std::vector<double> dj = {ip[0] - hails[j][0], ip[1] - hails[j][1]};

            if( (di[0] < 0.0 && hails[i][3] >= 0.0) || 
                (di[0] >= 0.0 && hails[i][3] < 0.0) ||
                (di[1] < 0.0 && hails[i][4] >= 0.0) ||
                (di[1] >= 0.0 && hails[i][4] < 0.0) ||
                (dj[0] < 0.0 && hails[j][3] >= 0.0) ||
                (dj[0] >= 0.0 && hails[j][3] < 0.0) ||
                (dj[1] < 0.0 && hails[j][4] >= 0.0) ||
                (dj[1] >= 0.0 && hails[j][4] < 0.0) ) continue;

            if(mn <= ip[0] && ip[0] <= mx && 
                mn <= ip[1] && ip[1] <= mx) ans++;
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