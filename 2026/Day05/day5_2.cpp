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

long long applyStep(long long res, const std::string& stp) {
    std::string init = "0";
    std::string ret = std::to_string(res);

    if('0' <= stp[0] && stp[0] <= '9') {
        if(stp.length() > 1) {
            // A->B
            for(auto& c : ret) {
                if(c == stp[0]) c = stp.back();
            }
        } else {
            // A
            if(ret == init) ret = stp;
            else ret.push_back(stp[0]);
        }
    }

    if(stp[0] == '*') {
        // *A
        long long n = std::stoll(ret) * (long long)(stp[1] - '0');
        ret = std::to_string(n);
    }

    if(stp[0] == '/') {
        // /A
        long long n = std::stoll(ret) / (long long)(stp[1] - '0');
        ret = std::to_string(n);
    }

    if(stp[0] == 'o') {
        ret = oct(ret);
    }

    if(stp[0] == 'b') {
        ret.pop_back();
        if(ret.empty()) ret.push_back('0');
    }

    if(ret.length() <= 4) return std::stoll(ret);
    return res;
}

void dfs(
    long long crr,
    std::unordered_set<long long>& vis, 
    const std::vector<std::string>& btt
) {
    if(vis.find(crr) != vis.end()) return;
    vis.insert(crr);

    for(int i = 0; i < btt.size(); ++i) {
        auto tmp = applyStep(crr, btt[i]);
        dfs(tmp, vis, btt);
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    std::unordered_set<long long> vis;
    std::string s;
    
    while(std::getline(std::cin, s));
    
    std::vector<std::string> btt = split(s, ' ');
    
    dfs(0, vis, btt);

    ans = std::accumulate(vis.begin(), vis.end(), 0LL);

    std::cout << ans << '\n';

    // -------------------------------------------
    using namespace std::chrono;
    auto clock_end = steady_clock::now();
    auto clock_dur = duration_cast<milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}