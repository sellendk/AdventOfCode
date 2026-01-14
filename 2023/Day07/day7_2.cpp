#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/7

int main() {
    // -------------------------------------------
    auto start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long tt = 1000;
    long long ans = 0;

    std::map<char, int> mc = {{'H', 0}, {'D', 1}, {'C', 2}, {'S', 3}};
    std::map<char, int> md = {
        {'0', 0},  {'1', 1},  {'2', 2},  {'3', 3},  {'4', 4},
        {'5', 5},  {'6', 6},  {'7', 7},  {'8', 8},  {'9', 9},
        {'T', 10}, {'J', 1}, {'Q', 12}, {'K', 13}, {'A', 14}};

    std::vector<std::vector<std::pair<std::string, long long>>> hands(8);
    
    while(tt--) {
        std::string hand; long long bid;
        std::cin >> hand >> bid;

        std::vector<int> dig1(15);
        for(auto p : hand) dig1[md[p]]++;
        int jokers = dig1[1];

        if(jokers == 5) {
            hands[7].push_back({hand, bid});
            continue;
        }

        int high1 = 0;
        std::pair<int, int> two1 = {0, 0};
        int three1 = 0;
        int quad1 = 0;
        int five1 = 0;
        for(int i = 2; i < 15; ++i) {
            if(dig1[i] == 2) {
                if(two1.first == 0) two1.first = i;
                else two1.second = i;
            }

            if(dig1[i]) high1 = i;
            if(dig1[i] == 3) three1 = i;
            if(dig1[i] == 4) quad1 = i;
            if(dig1[i] == 5) five1 = i;

        }
        
        std::pair<int, int> full_house1 = {two1.first, three1};

        int vals1[8] = {};
        vals1[0] = high1;
        vals1[1] = two1.first;
        vals1[2] = two1.second;
        vals1[3] = three1;
        vals1[4] = full_house1.first;
        vals1[5] = full_house1.second;
        vals1[6] = quad1;
        vals1[7] = five1;

        if(vals1[2]) {
            int v1 = std::min(vals1[1], vals1[2]);
            int v2 = std::max(vals1[1], vals1[2]);
            vals1[1] = v1;
            vals1[2] = v2;
        }

        int highest1 = 0;
        for(int i = 0; i <= 7; ++i) {
            if(i == 4) {
                if(vals1[4] && vals1[5]) highest1 = 5;
                i++;
                continue;
            }
            if(vals1[i]) highest1 = i;
        }

        if(jokers) {
            if(highest1 == 0) {
                if(jokers == 1) highest1 = 1;
                if(jokers == 2) highest1 = 3;
                if(jokers == 3) highest1 = 6;
                if(jokers == 4) highest1 = 7;
            }
            else if(highest1 == 1) {
                if(jokers == 1) highest1 = 3;
                if(jokers == 2) highest1 = 6;
                if(jokers == 3) highest1 = 7;
            }
            else if(highest1 == 2) highest1 = 5;
            else if(highest1 == 3) {
                if(jokers == 1) highest1 = 6;
                if(jokers == 2) highest1 = 7;
            }
            else if(highest1 == 6) highest1 = 7;
        }

        hands[highest1].push_back({hand, bid});
        //debug(highest1, hand, bid);
    }

    for(auto& v : hands) {
        std::sort(v.begin(), v.end(), [&](auto lhs, auto rhs) {
            for(int i = 0; i < 5; ++i) {
                if(md[lhs.first[i]] < md[rhs.first[i]]) return true;
                if(md[lhs.first[i]] > md[rhs.first[i]]) return false;
            }

            return lhs.second < rhs.second;
        });
    }

    long long id = 1;
    for(auto& v : hands) {
        for(auto& h : v) {
            ans += h.second * id++;
            //debug(h);
        }
    }
    
    
    std::cout << ans << '\n';

    // -------------------------------------------
    auto end = std::chrono::steady_clock::now();
    auto dur = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Duration: " << dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}