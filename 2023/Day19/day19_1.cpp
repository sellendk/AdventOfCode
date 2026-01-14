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

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0;

    bool empty = false;
    std::string s;
    std::map<std::string, std::vector<std::string>> workflows;
    std::map<char, int> mr = {{'x', 0}, {'m', 1}, {'a', 2}, {'s', 3}};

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
        } else {
            s.erase(0, 3);
            s.pop_back();

            std::vector<int> ratings;

            while(!s.empty()) {
                auto pos = s.find(',');
                if(pos != std::string::npos) {
                    ratings.push_back(std::stoi(s.substr(0, pos)));
                }
                else {
                    ratings.push_back(std::stoi(s));
                    break;
                }
                s.erase(0, pos + 3);
            }

            std::string wf = "in";
            bool finished = false;
            std::vector<std::string> course;
            while(!finished) {
                course.push_back(wf);
                for(auto rule : workflows[wf]) {
                    if(rule.length() > 0 && (rule[1] == '<' || rule[1] == '>')) {
                        int id = mr[rule[0]];
                        char sign = rule[1];
                        rule.erase(0, 2);

                        auto pos = rule.find(":");
                        int num = std::stoi(rule.substr(0, pos));
                        rule.erase(0, pos + 1);

                        if(sign == '<') {
                            if(ratings[id] < num) {
                                wf = rule;
                                break;
                            }
                        } else {
                            if(ratings[id] > num) {
                                wf = rule;
                                break;
                            }
                        }
                    } else {
                        wf = rule;
                        break;
                    }
                }

                if(wf == "A") {
                    ans += ratings[0] + ratings[1] + ratings[2] + ratings[3];
                    finished = true;
                    debug(course);
                }
                if(wf == "R") {
                    finished = true;
                    debug(course);
                }
            }
        }
    }


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}