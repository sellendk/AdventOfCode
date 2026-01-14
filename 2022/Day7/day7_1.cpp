#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/7
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

std::string makeStringPath(const std::vector<std::string>& path) {
    std::string ret = "";
    for(const auto& p : path) {
        ret += p;
        ret += "/";
    }
    return ret;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;
    
    std::string s;

    std::string current_dir = "";
    std::vector<std::string> path = { "/" };
    std::unordered_map<std::string, std::unordered_set<std::string>> available;
    std::unordered_map<std::string, std::unordered_set<std::string>> files;

    std::unordered_map<std::string, long long> dirs;
    
    while(std::getline(std::cin, s)) {
        //debug(s);
        if(s[0] == '$') {
            if(s.find("cd") == 2) {
                if(s.find("..") == 5) {
                    if(path.size() > 1) path.pop_back();
                    else debug("too far out");
                } else if(s[5] == '/') {
                    path = { "/" };
                } else {
                    std::string dir = s.substr(5, std::string::npos);
                    if(available[current_dir].find(dir) != available[current_dir].end()) {
                        path.push_back(dir);
                    } else {
                        debug("failed", dir, path);
                    }
                }
                current_dir = makeStringPath(path);
                //debug(path);
            } else {
                
            }
        } else {
            if(s[0] != 'd') {
                auto pos = s.find(' ');
                std::string filename = s.substr(pos + 1, std::string::npos);
                if(files[current_dir].find(filename) != files[current_dir].end()) {
                    debug("double");
                    continue;
                }

                //debug(current_dir, filename);

                files[current_dir].insert(filename);

                long long sz = std::stoll(s.substr(0, pos));

                std::string tmp = "";
                for(const auto& p : path) {
                    tmp += p;
                    tmp += "/";
                    dirs[tmp] += sz;
                }
            } else {
                available[current_dir].insert(s.substr(4, std::string::npos));
            }
        }
    }

    for(const auto& [d, sz] : dirs) {
        if(sz <= 100000) {
            debug(d, sz);
            ans += sz;
        }
    }

    for(const auto& [d, dd] : available) {
        //debug(d, dd);
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}