#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2025/day/10
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

std::vector<int> bits = { 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024 };
void flip(int& n, int b) { n ^= bits[b]; }

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;
    std::vector<int> lights;
    std::vector<bool> running;

    std::vector<std::vector<std::vector<int>>> buttons;
    std::vector<std::vector<int>> joltages;

    while(std::getline(std::cin, s)) {
        int n = s.length();

        auto pos = s.find(']');
        std::string lt = s.substr(1, pos - 1);
        int bs = 0;
        for(int i = 0; i < lt.length(); ++i) {
            if(lt[i] == '#') flip(bs, i);
        }
        lights.push_back(bs);
        running.push_back(false);

        buttons.push_back({});
        joltages.push_back({});

        s.erase(0, pos);
        n = s.length();

        pos = s.find('{');
        int req = 0;

        for(int i = pos + 1; i < n; ++i) {
            if(s[i] == ',') {
                joltages.back().push_back(req);
                req = 0;
            } else if(s[i] == '}') {
                joltages.back().push_back(req);
                break;
            } else {
                req *= 10;
                req += s[i] - '0';
            }
        }

        s.erase(pos, std::string::npos);
        n = s.length();

        std::vector<int> button;

        for(int i = 0; i < n; ++i) {
            if(s[i] == ')') {
                buttons.back().push_back(button);
                button.clear();
            } else if('0' <= s[i] && s[i] <= '9') {
                button.push_back(s[i] - '0');
            }
        }
    }

    using t3 = std::tuple<int, int, int>;
    std::priority_queue<t3, std::vector<t3>, std::greater<t3>> pq;

    int n = lights.size();
    for(int i = 0; i < n; ++i) pq.push({0, i, 0});

    while(!pq.empty()) {
        auto [c, m, s] = pq.top();
        pq.pop();

        if(running[m]) continue;

        if(s == lights[m]) {
            running[m] = true;
            ans += c;
            continue;
        }

        for(const auto& button : buttons[m]) {
            int ns = s;
            
            for(auto b : button) {
                flip(ns, b);
            }

            pq.push({c + 1, m, ns});
        }
    }

    //debugv(lights, buttons, joltages);


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}