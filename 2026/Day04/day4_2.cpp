#include <bits/stdc++.h>
#include <thread>
// #ifdef LOCAL
// #include <cpinc/debug.h>
// #else
// #define debug(...)
// #define debugv(...)
// #endif

// https://adventofcode.com/2026/day/4
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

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

std::vector<int> div(int n) {
    int sr = std::sqrt(n);
    std::vector<int> div;

    for(int i = 1; i <= sr; ++i) {
        if(n % i == 0) {
            div.push_back(i);
            div.push_back(n / i);
        }
    }

    if(sr * sr == n) div.pop_back();
    std::sort(div.begin(), div.end());

    return div;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<std::string> grid;
    grid.push_back(std::string(0, 'a'));
    
    while(std::getline(std::cin, s)) {
        grid[0] += s;
    }

    int n = grid.size();

    for(int i = 0; i < n; ++i) {
        int m = grid[i].size();

        
        for(int d = 1; d <= m; ++d) {
            std::string ref(m, '?');
            bool hit = true;

            for(int j = 0; j < m; ++j) {
                if(grid[i][j] == '?') continue;
                int p = j % d;

                if(ref[p] != '?' && ref[p] != grid[i][j]) {
                    hit = false;
                    break;
                }

                ref[p] = grid[i][j];
            }

            if(hit) {
                ans += d;
                //std::cout << grid[i] << ' ' << d << '\n';
                break;
            }
        }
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