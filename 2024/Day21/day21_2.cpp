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

std::array<std::pair<int, int>, 120> numbers = {};
std::array<std::array<std::string, 120>, 120> numbers_paths = {};
std::unordered_map<char, int> id;
std::array<std::pair<int, int>, 5> arrows_positions = {};
std::vector<std::vector<std::string>> arrows_paths(5, std::vector<std::string>(5));

std::pair<int, int> diff(const std::pair<int, int>& p, const std::pair<int, int>& q) {
    return {p.first - q.first, p.second - q.second};
}

std::pair<std::string, std::string> convert(const std::pair<int, int>& p) {
    auto [y, x] = p;

    std::pair<std::string, std::string> ret = {"", ""};

    std::string ltr = "";
    for(int i = 0; i < std::abs(y); ++i) {
        ltr += y < 0 ? 'v' : '^';
    }

    ret.first = ltr;
    ltr = "";
    
    for(int i = 0; i < std::abs(x); ++i) {
        ltr += x < 0 ? '>' : '<';
    }

    ret.second = ltr;

    if(y < 0 && x < 0) ret = {ret.second, ret.first};
    if(y > 0 && x < 0) ret = {ret.first, ret.second};

    return ret;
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

bool isValidPath(const std::pair<int, int>& pos, const std::string& path, bool numeric) {
    auto [i, j] = pos;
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

void permute(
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
        permute(i + 1, path, paths, ret, numeric, n);
        path.erase(path.length() - l, std::string::npos);
        //for(int j = 0; j < l; ++j) path.pop_back();
    }

    if(!se) {
        path += paths[i].second + paths[i].first + 'A';
        permute(i + 1, path, paths, ret, numeric, n);
        path.erase(path.length() - l, std::string::npos);
        //for(int j = 0; j < l; ++j) path.pop_back();
    }

    if(fe && se) {
        path += 'A';
        permute(i + 1, path, paths, ret, numeric, n);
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

    permute(0, path, paths, ret, numeric, n);

    return ret;
}

long long dfs(
    char i,
    char dst,
    std::vector<char>& state,
    std::unordered_map<int, long long>& memo,
    int n
) {
    if(i == n) {
        long long ret = arrows_paths[id[state[i]]][id[dst]].length();
        state[i] = dst;
        return ret;
    }

    int hash = (i << 16) | (state[i] << 8) | dst;
    if(memo.find(hash) != memo.end()) {
        state[i] = dst;
        return memo[hash];
    }

    auto path = arrows_paths[id[state[i]]][id[dst]];

    long long ret = 0;
    for(auto c : path) {
        ret += dfs(i + 1, c, state, memo, n);
    }

    state[i] = dst;

    memo[hash] = ret;
    return ret;
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------
    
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

    id['<'] = 0;
    id['^'] = 1;
    id['v'] = 2;
    id['>'] = 3;
    id['A'] = 4;

    for(int i = 0; i < 120; ++i) {
        for(int j = 0; j < 120; ++j) {
            auto dff = diff(numbers[i], numbers[j]);
            auto cv = convert(dff);

            std::string tmp = cv.first + cv.second + 'A';

            numbers_paths[i][j] = tmp;
        }
    }
    
    arrows_positions[id['^']] = {0, 1};
    arrows_positions[id['A']] = {0, 2};
    arrows_positions[id['<']] = {1, 0};
    arrows_positions[id['v']] = {1, 1};
    arrows_positions[id['>']] = {1, 2};

    for(int i = 0; i < 5; ++i) {
        for(int j = 0; j < 5; ++j) {
            auto dff = diff(arrows_positions[i], arrows_positions[j]);
            auto cv = convert(dff);

            // sort by this heuristic < ^ v >
            std::string tmp = cv.first + cv.second + 'A';
            std::sort(tmp.begin(), tmp.end(), [&](const auto& l, const auto& r) {
                return id[l] < id[r];
            });

            if(!isValidPath(arrows_positions[i], tmp, false)) {
                std::string tmp2 = cv.first + cv.second + 'A';
                if(tmp == tmp2) tmp = cv.second + cv.first + 'A';
                else tmp = tmp2;
            }

            arrows_paths[i][j] = tmp;
        }
    }


    long long ans = 0LL;

    std::string s;
    std::vector<std::string> grid;
    std::vector<int> numeric;
    while(std::getline(std::cin, s)) {
        grid.push_back(s);
        numeric.push_back(std::stoi(s.substr(0, 3)));
    }

    int n = grid.size();

    std::vector<char> state(26, 'A');
    std::unordered_map<int, long long> memo;
    
    for(int i = 0; i < n; ++i) {
        std::vector<std::pair<std::string, std::string>> paths;
        paths.push_back(convert(diff(numbers['A'], numbers[grid[i][0]])));
        for(int k = 1; k < grid[i].length(); ++k) {
            paths.push_back(convert(diff(numbers[grid[i][k - 1]], numbers[grid[i][k]])));
        }

        auto perms = getPermutations(paths, true);

        long long mn = LLONG_MAX;
        debug(grid[i], perms);
        
        for(const auto& sp : perms) {
            
            long long sl = 0;
            for(auto c : sp) {
                sl += dfs(0, c, state, memo, 24);
            }

            mn = std::min(mn, sl);

        }

        debug(i, numeric[i], mn);
        ans += numeric[i] * mn;
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}