#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2025/day/8
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int find(int x, const std::vector<int>& link) {
    while(x != link[x]) x = link[x];
    return x;
}

bool same(int a, int b, const std::vector<int>& link) {
    return find(a, link) == find(b, link);
}

void unite(
    int a,
    int b,
    std::vector<int>& link,
    std::vector<int>& size
) {
    a = find(a, link);
    b = find(b, link);
    if(a == b) return;

    if(size[a] < size[b]) std::swap(a, b);
    size[a] += size[b];
    size[b] = 0;

    link[b] = a;
}

long long getEuclideanSquared(
    const std::vector<int>& box1,
    const std::vector<int>& box2
) {
    long long x = box1[0] - box2[0];
    long long y = box1[1] - box2[1];
    long long z = box1[2] - box2[2];

    return x * x + y * y + z * z;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 1;
    
    std::string s;
    std::vector<std::vector<int>> jbs;
    
    while(std::getline(std::cin, s)) {
        auto pos = s.find(',', 0);
        auto pos2 = s.find(',', pos + 1);

        int x = std::stoi(s.substr(0, pos));
        int y = std::stoi(s.substr(pos + 1, pos2));
        int z = std::stoi(s.substr(pos2 + 1, std::string::npos));

        jbs.push_back({x, y, z});
    }

    int n = jbs.size();

    std::vector<std::vector<long long>> dist;

    for(int i = 0; i < n; ++i) {
        for(int j = i + 1; j < n; ++j) {
            dist.push_back({getEuclideanSquared(jbs[i], jbs[j]), i, j});
        }
    }

    std::sort(dist.begin(), dist.end(), [](const auto& l, const auto& r) {
        return l[0] < r[0];
    });

    std::vector<int> link(n), size(n, 1);
    std::iota(link.begin(), link.end(), 0);

    n = dist.size();
    int num_boxes = jbs.size();

    for(int i = 0; i < n; ++i) {
        unite(dist[i][1], dist[i][2], link, size);

        if(size[find(dist[i][1], link)] == num_boxes) {
            debugv(dist[i][1], dist[i][2], jbs[dist[i][1]], jbs[dist[i][2]], i, n);
            ans = (long long)jbs[dist[i][1]][0] * (long long)jbs[dist[i][2]][0];
            break;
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