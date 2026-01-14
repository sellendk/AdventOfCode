#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2022/day/17
// g++ -std=c++23 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt


void printChamber(
    const std::vector<std::string>& chamber
) {
    for(int i = chamber.size() - 1; i >= 0; --i) {
        debug(chamber[i]);
    }
    debug("--------");
}


bool collision(
    int b,
    int l,
    const std::vector<std::string>& chamber,
    const std::vector<std::string>& rock
) {
    int n = rock.size();
    int m = rock[0].size();

    if(b < 0 || l < 0 || l + m - 1 > 6) return true;

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(rock[i][j] == '#') {
                if(chamber[b + i][l + j] == '#') return true;
            }
        }
    }


    return false;
}


void jetMovement(
    int i,
    int& j,
    char jet,
    const std::vector<std::string>& chamber,
    const std::vector<std::string>& rock
) {
    if(jet == '<') {
        if(!collision(i, j - 1, chamber, rock)) --j;
    } else {
        if(!collision(i, j + 1, chamber, rock)) ++j;
    }
}


bool fallingMovement(
    int& i,
    int j,
    const std::vector<std::string>& chamber,
    const std::vector<std::string>& rock
) {
    if(!collision(i - 1, j, chamber, rock)) {
        --i;
        return true;
    }

    return false;
}


bool movement(
    int& i,
    int& j,
    const std::vector<std::string>& chamber,
    const std::vector<std::string>& rock,
    char jet
) {
    jetMovement(i, j, jet, chamber, rock);
    return fallingMovement(i, j, chamber, rock);
}


void setRockIntoChamber(
    int b,
    int l,
    int& height,
    std::vector<std::string>& chamber,
    const std::vector<std::string>& rock
) {
    int n = rock.size();
    int m = rock[0].size();

    height = std::max(height, b + n - 1);

    for(int i = 0; i < n; ++i) {
        for(int j = 0; j < m; ++j) {
            if(rock[i][j] == '#') {
                if(chamber[b + i][l + j] == '#') {
                    debug("critical error encountered. collision test failed madly");
                }
                chamber[b + i][l + j] = '#';
            }
        }
    }
}


void rockFall(
    int& height,
    int& jet,
    std::vector<std::string>& chamber,
    const std::vector<std::string>& rock,
    const std::string& jets
) {
    int x = 2, y = height + 4;

    int num_jets = jets.length();

    if(chamber.size() < y + rock.size()) {
        chamber.resize(y + rock.size() + 1, std::string(7, '.'));
    }

    while(movement(y, x, chamber, rock, jets[jet])) {
        jet = (jet + 1) % num_jets;
    }

    // after final movement, the jet needs to be adjusted to the next one
    // since it wont do it in the while loop
    jet = (jet + 1) % num_jets;

    setRockIntoChamber(y, x, height, chamber, rock);
    //printChamber(chamber);
}


int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = 0LL;
    
    std::string jets;

    while(std::getline(std::cin, jets)) {
        break;
    }

    std::vector<std::vector<std::string>> rocks = {
        {
            "####"
        },
        {
            ".#.", 
            "###", 
            ".#."
        },
        {
            "###",
            "..#", 
            "..#" 
        },
        {
            "#", 
            "#", 
            "#", 
            "#"
        },
        {
            "##", 
            "##"
        }
    };

    std::vector<int> sizes = { 4, 5, 5, 4, 4 };
    int ttl = 0;

    std::vector<std::string> chamber;
    int height = -1;
    int jet = 0;

    std::unordered_map<std::string, std::pair<long long, long long>> memo;
    std::vector<int> heights;

    for(int i = 0; i < 2022; ++i) {
        if(i > 0 && (i % 5) == 0) {
            std::string hash = chamber[height] + std::to_string(jet);

            if(memo.find(hash) != memo.end()) {
                // cycle found after i iterations
                auto [start, h] = memo[hash];
                long long end = i - 1;
                long long num = end - start + 1;
                
                long long cycle_height = height - h;
                long long num_cycles = (1000000000000LL - start - 1LL) / num;
                long long rem = (1000000000000LL - start - 1LL) % num;
                
                long long ttl_height = 
                    num_cycles * cycle_height + 
                    heights[start + rem] + 
                    1LL;

                ans = ttl_height;

                break;
            }
            
            memo[hash] = {i, height};
        }
        
        ttl += sizes[i % 5];
        rockFall(height, jet, chamber, rocks[i % 5], jets);

        heights.push_back(height);
    }

    {
        // int chksm = 0;
        // for(auto line : chamber) {
        //     chksm += std::count(line.begin(), line.end(), '#');
        // }
        // debug(ttl, chksm);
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