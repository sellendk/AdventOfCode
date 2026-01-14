#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/19
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

std::map<std::string, std::vector<std::string>> workflows;
std::map<char, int> mr = {{'x', 0}, {'m', 1}, {'a', 2}, {'s', 3}};
std::set<std::vector<std::string>> courses, conditions;

void dfs(
    std::string wf,
    std::vector<std::string> cnd, 
    std::vector<std::string> crs) 
{
    if(wf == "A") {
        crs.push_back(wf);
        courses.insert(crs);
        conditions.insert(cnd);
        return;
    }
    if(wf == "R") return;

    crs.push_back(wf);

    std::vector<std::string> prv_cnds;
    for(auto rule : workflows[wf]) {
        std::string cond = "";
        if(rule.length() > 0 && (rule[1] == '<' || rule[1] == '>')) {
            auto pos = rule.find(":");
            cond = rule.substr(0, pos);

            int id = mr[rule[0]];
            char sign = rule[1];
            rule.erase(0, 2);

            pos = rule.find(":");
            long long num = std::stoll(rule.substr(0, pos));
            rule.erase(0, pos + 1);

            wf = rule;
        } else {
            wf = rule;
            cond = "\"\"";
        }

        auto tmp = cnd;
        for(auto c : prv_cnds) tmp.push_back(c);
        tmp.push_back(cond);

        if(cond == "\"\"") prv_cnds.push_back(cond);
        else {
            if(cond[1] == '<') cond[1] = '>';
            else cond[1] = '<';

            cond.insert(2, "=");
            prv_cnds.push_back(cond);
        }

        dfs(wf, tmp, crs);
    }
}

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;

    bool empty = false;
    std::string s;
    while(std::getline(std::cin, s)) {
        if(s == "") {
            empty = true;
            continue;
        }

        if(!empty) {
            std::string name;
            std::vector<std::string> rules;

            auto pos = s.find('{');
            name = s.substr(0, pos);
            s.erase(0, pos + 1);
            s.pop_back();

            while(!s.empty()) {
                pos = s.find(',');
                if(pos != std::string::npos) rules.push_back(s.substr(0, pos));
                else {
                    rules.push_back(s);
                    break;
                }
                s.erase(0, pos + 1);
            }

            workflows[name] = rules;
        }
    }

    dfs("in", {}, {});

    std::vector<std::vector<long long>> intervals;
    for(auto cnd : conditions) {
        //   x      m      a      s
        // mn mx  mn mx  mn mx  mn mx
        std::vector<long long> itvl = {
            1, 4000, 1, 4000, 1, 4000, 1, 4000
        };

        for(auto c : cnd) {
            if(c == "\"\"") continue;

            int id = 2 * mr[c[0]]; c.erase(0, 1);
            char sign = c[0];      c.erase(0, 1);
            bool equ = false;
            if(c[0] == '=') {
                equ = true;
                c.erase(0, 1);
            }

            long long num = std::stoll(c);
            if(sign == '<') {
                long long mn = num + (equ ? 0 : -1);
                itvl[id + 1] = std::min(itvl[id + 1], mn);
            } else {
                long long mx = num + (equ ? 0 : 1);
                itvl[id] = std::max(itvl[id], mx);
            }
        }

        //debug(cnd);
        intervals.push_back(itvl);
    }

    for(auto it : intervals) {
        long long tmp = 1;

        for(int i = 0; i <= 3; ++i) {
            long long diff = it[2 * i + 1] - it[2 * i] + 1;
            tmp *= diff;
        }

        ans += tmp;
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}