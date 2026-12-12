#include <bits/stdc++.h>
#include <thread>
// #ifdef LOCAL
// #include <cpinc/debug.h>
// #else
// #define debug(...)
// #define debugv(...)
// #endif

// https://adventofcode.com/2026/day/5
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


std::vector<std::string> split(const std::string& str, char delimiter) {
    std::vector<std::string> result;
    std::stringstream ss(str);
    std::string token;

    while (std::getline(ss, token, delimiter)) {
        token.pop_back();
        token.erase(token.begin());
        result.push_back(token);
    }

    return result;
}

std::string oct(const std::string& str) {
    long long n = std::stoll(str);
    std::ostringstream ss;
    ss << std::oct << n;
    return ss.str();
}

std::vector<int> pos(int n) {
    std::vector<int> ret;

    for(int i = 0; i < 32; ++i) {
        if(n & (1 << i)) {
            ret.push_back(i);
        }
    }

    return ret;
}

void applyStep(std::string& res, const std::string& stp) {
    std::string init = "0";

    if('0' <= stp[0] && stp[0] <= '9') {
        if(stp.length() > 1) {
            // A->B
            for(auto& c : res) {
                if(c == stp[0]) c = stp.back();
            }
        } else {
            // A
            if(res == init) res = stp;
            else res.push_back(stp[0]);
        }
    }

    if(stp[0] == '*') {
        // *A
        long long n = std::stoll(res) * (long long)(stp[1] - '0');
        res = std::to_string(n);
    }

    if(stp[0] == '/') {
        // /A
        long long n = std::stoll(res) / (long long)(stp[1] - '0');
        res = std::to_string(n);
    }

    if(stp[0] == 'o') {
        res = oct(res);
    }

    if(stp[0] == 'b') {
        res.pop_back();
        if(res.empty()) res.push_back('0');
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    std::vector<long long> ans;
    
    std::string s;

    std::vector<std::vector<std::vector<int>>> prm = {
        {
            { -1 }
        },
        {
            { 0 },
        },
        {
            { 0, 1 },
            { 1, 0 },
        },
        {
            { 0, 1, 2 },
            { 0, 2, 1 },
            { 1, 0, 2 },
            { 1, 2, 0 },
            { 2, 0, 1 },
            { 2, 1, 0 },
        }
    };
    
    while(std::getline(std::cin, s));
    
    std::vector<std::string> btt = split(s, ' ');
    int n = btt.size();

    for(int i = 0; i < n; ++i) {
        btt.push_back(btt[i]);
        btt.push_back(btt[i]);
    }

    n = btt.size();

    int mx = 1LL << n;
    
    for(int i = 1; i < mx; ++i) {
        int cnt = std::popcount((unsigned long long)i);
        if(cnt <= 3) {
            auto positions = pos(i);

            for(auto pi : prm[cnt]) {
                std::string res = "0";

                for(auto p : pi) {
                    //std::cout << positions.size() << ' ' << p << ' ' << positions[p] << ' ' << btt[positions[p]] << '\n';
                    //std::cout << res << '\n';
                    applyStep(res, btt[positions[p]]);
                    //std::cout << res << '\n';
                }

                //std::cout << "----------------\n";
                ans.push_back(std::stoll(res));
            }

        }
    }

    
    std::sort(ans.begin(), ans.end());
    ans.erase(std::unique(ans.begin(), ans.end()), ans.end());

    for(auto a : ans) {
        std::cout << a << '\n';
    }

    std::cout << std::accumulate(ans.begin(), ans.end(), 0LL) << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}