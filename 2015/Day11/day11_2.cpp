#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2015/day/11
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

inline bool rule1(const std::string& pw) {
    for(int i = 2; i < 8; ++i) {
        if(pw[i - 2] + 1 == pw[i - 1] && pw[i - 1] + 1 == pw[i]) {
            return true;
        }
    }


    return false;
}


inline bool rule2(std::string& pw) {
    bool a = false;

    for(auto& c : pw) {
        if(a) {
            c = 'a';
        } else if(c == 'i' || c == 'l' || c == 'o') {
            a = true;
            ++c;
        }
    }


    return true;
}


inline bool rule3(const std::string& pw) {
    int cnt = 0;

    for(int i = 1; i < 8; ++i) {
        if(pw[i - 1] == pw[i]) {
            ++cnt;
            ++i;
        }
    }


    return cnt >= 2;
}


inline bool validPassword(std::string& pw) {
    return rule2(pw) && rule1(pw) && rule3(pw);
}


inline void incrementPasswort(std::string& pw) {
    for(int i = 7; i >= 0; --i) {
        if(pw[i] == 'z') {
            pw[i] = 'a';
        } else {
            ++pw[i];
            break;
        }
    }
}


inline void generateNextPasswort(std::string& pw) {
    while(!validPassword(pw)) {
        incrementPasswort(pw);
    }

    debug(pw);
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string pw;
    
    while(std::getline(std::cin, pw)) {
        break;
    }

    int n = 8;

    generateNextPasswort(pw);
    incrementPasswort(pw);
    generateNextPasswort(pw);


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}