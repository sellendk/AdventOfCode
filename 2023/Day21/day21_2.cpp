#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/21
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int n, m, steps;
std::vector<std::vector<bool>> vis;
std::map<std::pair<int, int>, int> points;
std::vector<std::string> input;

void bfs(std::vector<std::pair<int, int>> starts, long long& init, long long& alter, long long steps, long long start_dist) {
    vis.clear(); vis.resize(n, std::vector<bool>(m));
    points.clear();
    init = 0;
    alter = 0;
    
    std::queue<std::tuple<int, int, int>> bfs;
    for(auto [si, sj] : starts) {
        bfs.push({si, sj, 0});
    }

    while(!bfs.empty()) {
        auto [i, j, dist] = bfs.front();
        bfs.pop();

        if(i < 0 || i >= n || j < 0 || j >= m
        || (dist > steps) || (input[i][j] == '#') || vis[i][j]) continue;

        vis[i][j] = true;
        points[{i, j}] = dist;

        bfs.push({i + 1, j, dist + 1});
        bfs.push({i - 1, j, dist + 1});
        bfs.push({i, j - 1, dist + 1});
        bfs.push({i, j + 1, dist + 1});
    }

    for(auto [id, dist] : points) {
        int i = id.first;
        int j = id.second;
        if(dist <= steps) {
            if((dist + start_dist) % 2 == 1) {
                input[i][j] = 'O';
                init++;
            } else {
                alter++;
            }
        }
    }
}

long long triOdd(long long n, long long& diag) {
    long long num_odd = (n + 1) / 2;
    diag = num_odd;
    long long res = num_odd * num_odd;
    return res;
}

long long tri(long long n) {
    return (n * (n + 1LL)) / 2LL;
}

// CORRECT 621289922886149

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0, init = 0, alter = 0;
    std::string s;
    while(std::getline(std::cin, s)) {
        input.push_back(s);
    }

    n = input.size();
    m = input[0].size();

    long long ti = n / 2, tj = m / 2;

    steps = 26501365LL;
    bfs({{ti, tj}}, init, alter, steps, 0);
    debug(init, alter);


    long long ig = (steps - ti) / n - 1;
    long long jg = (steps - ti) / m - 1;
    long long mx = 2 * ig + 1;
    long long num_diag = 0;
    long long total_complete_grids = 2 * triOdd(mx, num_diag) - mx;
    long long num_two_sided = num_diag - 1;
    long long num_init = 2 * tri(mx / 2LL) - mx / 2;
    long long num_alter = total_complete_grids - num_init;
    bool init_outer = true;
    if((mx - 1) % 4 == 0) {
        init_outer = false;
        std::swap(num_init, num_alter);
    }

    ans = num_init * init + num_alter * alter;
    debug(num_diag, num_init, num_alter, total_complete_grids);

    // d = diagonal entry
    // s = single orthogonal entry
    // t = two sided orthogonal entry
    // i/a = init/alter

    //      dsd
    //     dtitd
    //    dtiaitd
    //   dtiaiaitd
    //  dtiaiaiaitd
    //  siaiaiaiais
    //  dtiaiaiaitd
    //   dtiaiaitd
    //    dtiaitd
    //     dtitd
    //      dsd

    long long step_hor = n - 1;
    long long step_diag = n / 2;
    long long offset = init_outer ? 1LL : 0LL;
    std::vector<std::tuple<int, int, int>> starts = {
        {0, 0, step_diag}, {0, tj, step_hor}, {0, m - 1, step_diag},            // top
        {ti, 0, step_hor}, {ti, m - 1, step_hor},                               // center
        {n - 1, 0, step_diag}, {n - 1, tj, step_hor}, {n - 1, m - 1, step_diag} // bottom
    };

    std::vector<long long> scores;
    for(auto [si, sj, num_steps] : starts) {
        bfs({{si, sj}}, init, alter, num_steps, offset);
        scores.push_back(init_outer ? init : alter);
    }

    bfs({{0, tj}, {ti, 0}}, init, alter, step_hor, offset);
    scores.push_back(init_outer ? init : alter);
    bfs({{0, tj}, {ti, m - 1}}, init, alter, step_hor, offset);
    scores.push_back(init_outer ? init : alter);
    bfs({{n - 1, tj}, {ti, 0}}, init, alter, step_hor, offset);
    scores.push_back(init_outer ? init : alter);
    bfs({{n - 1, tj}, {ti, m - 1}}, init, alter, step_hor, offset);
    scores.push_back(init_outer ? init : alter);

    // add diagonals
    ans += num_diag * (scores[0] + scores[2] + scores[5] + scores[7]);

    // add singles (horizontal and vertical)
    ans += scores[1] + scores[3] + scores[4] + scores[6];

    // add two sided entry
    ans += num_two_sided * (scores[8] + scores[9] + scores[10] + scores[11]);


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}