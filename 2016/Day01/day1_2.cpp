#include <bits/stdc++.h>
#include <thread>
// #ifdef LOCAL
// #include <cpinc/debug.h>
// #else
// #define debug(...)
// #define debugv(...)
// #endif

// https://adventofcode.com/2016/day/1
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


std::vector<std::string> stripAndSplit(const std::string& str, char delimiter) {
    std::string cleaned = str;

    // Remove all whitespace before splitting
    cleaned.erase(
        std::remove_if(cleaned.begin(), cleaned.end(),
            [](unsigned char c) { return std::isspace(c); }),
        cleaned.end()
    );

    std::vector<std::string> result;
    std::stringstream ss(cleaned);
    std::string token;

    while (std::getline(ss, token, delimiter))
        result.push_back(token);

    return result;
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    std::string s;

    int dy[4] = { 1, 0, -1, 0 };
    int dx[4] = { 0, 1, 0, -1 };
    int d = 0;

    int x = 0, y = 0;

    std::unordered_map<int, std::unordered_set<int>> vis;
    vis[0].insert(0);
    
    while(std::getline(std::cin, s)) {
        auto cmd = stripAndSplit(s, ',');
        
        for(auto c : cmd) {
            int k = c[0] == 'R' ? 1 : -1;
            d = (d + k + 4) % 4;

            int stp = std::stoi(c.substr(1, c.length()));

            bool exit = false;

            for(int i = 1; i <= stp; ++i) {
                x += dx[d];
                y += dy[d];

                if(vis[x].find(y) != vis[x].end()) {
                    exit = true;
                    break;
                }

                vis[x].insert(y);
            }

            if(exit) break;
        }
    }

    std::cout << x << ' ' << y << '\n';


    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}