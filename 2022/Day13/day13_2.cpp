#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/13
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt


void getObjectBounds(
    size_t l,
    size_t& r,
    const std::string& s
) {
    size_t n = s.length();
    int open = 0;

    for(size_t i = l; i < n; ++i) {
        if(s[i] == '[') ++open;
        else if(s[i] == ']') --open;

        if(open == 0) {
            r = i;
            //debug("ObjectBounds", l, r, s);
            return;
        }
    }
}


int getItem(
    size_t l,
    size_t& pos,
    const std::string& s
) {
    pos = s.find(',', l);
    //debug("getItem", l, pos, s);
    return std::stoi(s.substr(l, pos - l));
}


int parseIntInt(
    int l,
    int r
) {
    int cmp = l < r ? 1 : l == r ? 2 : 0;
    //debug("IntInt", l, r, cmp);
    return cmp;
}


int parseListInt(
    const std::string& l,
    int r
) {
    if(l.empty()) return 1;
    
    //debug("ListInt", l, r);
    size_t pos = 0;

    if(l[0] == '[') {
        getObjectBounds(0, pos, l);
        return parseListInt(l.substr(1, pos - 1), r);
    }

    int cmp = parseIntInt(getItem(0, pos, l), r);
    //debug("ListInt", l, pos, cmp);
    if(cmp != 2) return cmp;
    
    
    return pos == std::string::npos ? cmp : 0;
}


int parseIntList(
    int l,
    const std::string& r
) {
    if(r.empty()) return 0;

    //debug("IntList", l, r);
    size_t pos = 0;

    if(r[0] == '[') {
        getObjectBounds(0, pos, r);
        return parseIntList(l, r.substr(1, pos - 1));
    }

    int cmp = parseIntInt(l, getItem(0, pos, r));
    //debug("IntList", l, r, cmp);
    if(cmp != 2) return cmp;
    
    
    return pos == std::string::npos ? cmp : 1;
}


int parseListList(
    const std::string& l,
    const std::string& r
) {
    //debugv("ListList", l, r);
    size_t n = l.length();
    size_t m = r.length();

    size_t ll = 0, lr = 0;
    size_t rl = 0, rr = 0;

    while(ll < n && rl < m) {
        lr = rr = 0;

        if(l[ll] == '[') getObjectBounds(ll, lr, l);
        if(r[rl] == '[') getObjectBounds(rl, rr, r);

        int cmp = -1;

        if(lr && rr) {
            // two lists found
            cmp = parseListList(
                l.substr(ll + 1, lr - ll - 1), 
                r.substr(rl + 1, rr - rl - 1)
            );

            ++lr;
            ++rr;
        }
        
        else if(lr) {
            // find next item in r
            cmp = parseListInt(
                l.substr(ll + 1, lr - ll - 1),
                getItem(rl, rr, r)
            );

            ++lr;
        }

        else if(rr) {
            // find next item in l
            cmp = parseIntList(
                getItem(ll, lr, l),
                r.substr(rl + 1, rr - rl - 1)
            );

            ++rr;
        }

        else {
            cmp = parseIntInt(
                getItem(ll, lr, l),
                getItem(rl, rr, r)
            );
        }

        if(cmp != 2) return cmp;


        ll = lr == std::string::npos ? n : lr + 1;
        rl = rr == std::string::npos ? m : rr + 1;
    }


    return ll >= n && rl >= m ? 2 : ll >= n ? 1 : 0;
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string s;
    std::vector<std::string> packets = {
        "[[2]]",
        "[[6]]"
    };

    long long pair = 1;

    while(std::getline(std::cin, s)) {
        if(s.empty()) continue;
        packets.push_back(s);
    }

    std::sort(packets.begin(), packets.end(), [](const auto& l, const auto& r) {
        return parseListList(l, r);
    });

    int n = packets.size();

    ans = 1LL;

    for(int i = 0; i < n; ++i) {
        if(packets[i] == "[[2]]") ans *= i + 1LL;
        if(packets[i] == "[[6]]") ans *= i + 1LL;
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