#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/5

int sn = 10, sts = 17, stf = 31, ftw = 39, wtl = 17, ltt = 19, tth = 30, htl = 38;
//int sn = 4, sts = 2, stf = 3, ftw = 4, wtl = 2, ltt = 3, tth = 2, htl = 2;
std::vector<std::pair<long long, long long>> seeds(sn);
std::vector<std::tuple<long long, long long, long long>> stsv(sts), stfv(stf), 
    ftwv(ftw), wtlv(wtl), lttv(ltt), tthv(tth), htlv(htl);
std::vector<long long> results(sn);

void readTuples(int n, std::vector<std::tuple<long long, long long, long long>>& tv) {
    std::string dummy1, dummy2;
    std::cin >> dummy1 >> dummy2;

    long long d, s, r;
    for(int i = 0; i < n; ++i) {
        std::cin >> d >> s >> r;
        tv[i] = {d, s, r};
    }
}

long long isInRange(const std::vector<std::tuple<long long, long long, long long>>& tv, long long pos) {
    for(const auto& t : tv) {
        long long l = std::get<1>(t);
        long long r = l + std::get<2>(t) - 1;

        if(l <= pos && pos <= r) {
            long long dist = pos - l;
            pos = std::get<0>(t) + dist;
            break;
        }
    }

    return pos;
}

void checkSeed(const std::pair<long long, long long>& seed, int id) {
    // -------------------------------------------
    auto start = std::chrono::steady_clock::now();
    // -------------------------------------------
    
    long long res = LLONG_MAX;
    long long l = seed.first, r = l + seed.second - 1;

    for(long long s = l; s <= r; ++s) {
        long long loc = s;
    
        loc = isInRange(stsv, loc);
        loc = isInRange(stfv, loc);
        loc = isInRange(ftwv, loc);
        loc = isInRange(wtlv, loc);
        loc = isInRange(lttv, loc);
        loc = isInRange(tthv, loc);
        loc = isInRange(htlv, loc);

        res = std::min(res, loc);
    }

    results[id] = res;
    
    // -------------------------------------------
    auto end = std::chrono::steady_clock::now();
    auto dur = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    // -------------------------------------------
    std::cout << "Thread " << id << " with location " << res 
        << " finished in " << dur.count() << "ms for " << seed.second << " seeds.\n";
}

int main() {
    // -------------------------------------------
    auto start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = LLONG_MAX;

    std::string dummy1;
    std::cin >> dummy1;
    for(int i = 0; i < sn; ++i) {
        std::cin >> seeds[i].first >> seeds[i].second;
    }

    readTuples(sts, stsv);
    readTuples(stf, stfv);
    readTuples(ftw, ftwv);
    readTuples(wtl, wtlv);
    readTuples(ltt, lttv);
    readTuples(tth, tthv);
    readTuples(htl, htlv);

    std::vector<std::thread> threads(sn);

    for(int i = 0; i < sn; ++i) {
        threads[i] = std::thread(checkSeed, seeds[i], i);
    }

    for(int i = 0; i < sn; ++i) {
        threads[i].join();
    }

    ans = *std::min_element(results.begin(), results.end());
    std::cout << ans << '\n';

    // -------------------------------------------
    auto end = std::chrono::steady_clock::now();
    auto dur = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Duration: " << dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}