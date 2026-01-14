#include <bits/stdc++.h>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/4

int main() {
    // -------------------------------------------
    auto start = std::chrono::steady_clock::now();
    // -------------------------------------------

    int tt = 198;
    int n = tt, m1 = 10, m2 = 25;
    int id = 1, ans = 0;

    std::queue<int> q;
    std::vector<int> cards(n + 1);

    while(tt--) {
        std::string dummy1, dummy2;
        std::cin >> dummy1 >> dummy2;

        std::set<int> win;
        for(int i = 0; i < m1; ++i) {
            int wi;
            std::cin >> wi;
            win.insert(wi);
        }
        std::cin >> dummy1;
        int cnt = 0;
        for(int i = 0; i < m2; ++i) {
            int oi;
            std::cin >> oi;
            if(win.find(oi) != win.end()) cnt++;
        }

        cards[id] = cnt;

        q.push(id);
        id++;
    }

    while(!q.empty()) {
        id = q.front();
        
        for(int i = 1; i <= cards[id]; ++i) {
            if(id + i > n) break;
            q.push(id + i);
        }

        ans++;
        q.pop();
    }

    
    std::cout << ans << '\n';

    // -------------------------------------------
    auto end = std::chrono::steady_clock::now();
    auto dur = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Duration: " << dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}