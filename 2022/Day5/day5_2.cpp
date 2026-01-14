#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/5
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;

    std::vector<std::string> grid;
    std::vector<std::stack<char>> stacks(10);
    
    while(std::getline(std::cin, s)) {
        if(s.empty()) continue;

        if(s[0] == 'm') {
            int n = s.length();

            int cnt = s[5] - '0';
            if(s[6] != ' ') {
                cnt *= 10;
                cnt += s[6] - '0';
            }
            int from = s[n - 6] - '0';
            int to = s[n - 1] - '0';

            std::stack<char> tmp;
            for(int i = 0; i < cnt; ++i) {
                tmp.push(stacks[from].top());
                stacks[from].pop();
            }

            while(!tmp.empty()) {
                stacks[to].push(tmp.top());
                tmp.pop();
            }

            continue;
        }

        auto pos = s.find('[');

        if(pos == std::string::npos) {
            int n = grid.size();
            std::vector<int> js = { 1, 5, 9, 13, 17, 21, 25, 29, 33 };

            for(int i = n - 1; i >= 0; --i) {
                int sub = 0;
                for(auto j : js) {
                    if(grid[i][j] != ' ') {
                        stacks[j - sub].push(grid[i][j]);
                    }

                    sub += 3;
                }
            }
        } else {
            grid.push_back(s);
        }
    }

    std::string message = "";
    for(int i = 1; i <= 9; ++i) {
        message += stacks[i].top();
    }

    debug(message);


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}