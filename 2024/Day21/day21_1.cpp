#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/21
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

//std::array<=std::string, 70> ways = {};
// ways['0'] = "<A>A";
// ways['1'] = "<^<A>v>A";
// ways['2'] = "<^Av>A";
// ways['3'] = "^AvA";
// ways['4'] = "<^^<A>vv>A";
// ways['5'] = "<^^Avv>A";
// ways['6'] = "^^AvvA";
// ways['7'] = "<^^^<A>vvv>A";
// ways['8'] = "<^^^Avvv>A";
// ways['9'] = "^^^AvvvA";
// ways['<'] = "v<<A>>^A";
// ways['v'] = "v<A>^A";
// ways['>'] = "vA^A";
// ways['^'] = "<A>A";

int dist(const std::pair<int, int>& p, const std::pair<int, int>& q) {
    return std::abs(p.first - q.first) + std::abs(p.second - q.second);
}

std::pair<int, int> diff(const std::pair<int, int>& p, const std::pair<int, int>& q) {
    return {p.first - q.first, p.second - q.second};
}

bool isValidPath(const std::string& path, bool numeric) {
    int i = numeric ? 3 : 0, j = 2;
    int y = numeric ? 3 : 0, x = 0;

    for(auto c : path) {
        if(c == '^') --i;
        else if(c == '>') ++j;
        else if(c == 'v') ++i;
        else if(c == '<') --j;

        if(i == y && j == x) return false;
    }

    return true;
}

std::pair<std::string, std::string> convert(const std::pair<int, int>& p) {
    auto [y, x] = p;

    std::pair<std::string, std::string> ret = {"", ""};

    std::string ltr = "", rtl = "";
    for(int i = 0; i < std::abs(y); ++i) {
        ltr += y < 0 ? 'v' : '^';
        //rtl += y < 0 ? '^' : 'v';
    }

    ret.first = ltr;
    ltr = "";
    
    for(int i = 0; i < std::abs(x); ++i) {
        ltr += x < 0 ? '>' : '<';
        //rtl += x < 0 ? '<' : '>';
    }

    ret.second = ltr;

    //ltr += 'A';
    //rtl += 'A';

    //if(y < 0) std::swap(ret.first, ret.second);

    return ret;
}

void dfs(
    int i, 
    std::string& path, 
    const std::vector<std::pair<std::string, std::string>>& paths,
    std::vector<std::string>& ret,
    bool numeric,
    int n 
) {
    if(i == n) {
        if(isValidPath(path, numeric)) ret.push_back(path);
        return;
    }

    int l = paths[i].first.length() + paths[i].second.length() + 1;

    bool fe = paths[i].first.empty();
    bool se = paths[i].second.empty();

    if(!fe) {
        path += paths[i].first + paths[i].second + 'A';
        dfs(i + 1, path, paths, ret, numeric, n);
        path.erase(path.length() - l, std::string::npos);
        //for(int j = 0; j < l; ++j) path.pop_back();
    }

    if(!se) {
        path += paths[i].second + paths[i].first + 'A';
        dfs(i + 1, path, paths, ret, numeric, n);
        path.erase(path.length() - l, std::string::npos);
        //for(int j = 0; j < l; ++j) path.pop_back();
    }

    if(fe && se) {
        path += 'A';
        dfs(i + 1, path, paths, ret, numeric, n);
        path.pop_back();
    }
}

std::vector<std::string> getPermutations( 
    const std::vector<std::pair<std::string, std::string>>& paths,
    bool numeric
) {
    std::vector<std::string> ret;

    int n = paths.size();
    std::string path;

    dfs(0, path, paths, ret, numeric, n);

    return ret;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------
    
    std::array<std::pair<int, int>, 120> numbers = {};
    numbers['7'] = {0, 0};
    numbers['8'] = {0, 1};
    numbers['9'] = {0, 2};
    numbers['4'] = {1, 0};
    numbers['5'] = {1, 1};
    numbers['6'] = {1, 2};
    numbers['1'] = {2, 0};
    numbers['2'] = {2, 1};
    numbers['3'] = {2, 2};
    numbers['0'] = {3, 1};
    numbers['A'] = {3, 2};

    std::array<std::pair<int, int>, 120> arrows = {};
    arrows['^'] = {0, 1};
    arrows['A'] = {0, 2};
    arrows['<'] = {1, 0};
    arrows['v'] = {1, 1};
    arrows['>'] = {1, 2};

    long long ans = 0LL;

    std::string s;
    std::vector<std::string> grid;
    std::vector<int> numeric;
    while(std::getline(std::cin, s)) {
        grid.push_back(s);
        numeric.push_back(std::stoi(s.substr(0, 3)));
    }

    int n = grid.size();

    for(int i = 0; i < n; ++i) {
        std::vector<std::pair<std::string, std::string>> paths;
        paths.push_back(convert(diff(numbers['A'], numbers[grid[i][0]])));
        for(int k = 1; k < grid[i].length(); ++k) {
            paths.push_back(convert(diff(numbers[grid[i][k - 1]], numbers[grid[i][k]])));
        }

        auto perms = getPermutations(paths, true);

        std::string sp = "";
        int mn = INT_MAX;

        for(const auto& path : perms) {

            paths.clear();
            paths.push_back(convert(diff(arrows['A'], arrows[path[0]])));
            for(int k = 1; k < path.length(); ++k) {
                paths.push_back(convert(diff(arrows[path[k - 1]], arrows[path[k]])));
            }

            auto perms2 = getPermutations(paths, false);
            if(i == 0) debugv(path, perms2[0]);

            for(const auto& path2 : perms2) {

                std::pair<std::string, std::string> cv = convert(diff(arrows['A'], arrows[path2[0]]));
                std::string tmp = cv.first + cv.second + 'A';
                for(int k = 1; k < path2.length(); ++k) {
                    cv = convert(diff(arrows[path2[k - 1]], arrows[path2[k]]));
                    tmp += cv.first + cv.second + 'A';
                }

                if(tmp.length() < mn) {
                    sp = tmp;
                    mn = tmp.length();
                }

            }

        }

        debug(grid[i], sp);
        debug(numeric[i], sp.length());
        ans += numeric[i] * sp.length();
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}