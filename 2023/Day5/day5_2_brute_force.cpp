#include <bits/stdc++.h>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2023/day/5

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

int main() {
    // -------------------------------------------
    auto start = std::chrono::steady_clock::now();
    // -------------------------------------------

    long long ans = LLONG_MAX;

    int sn = 20, sts = 17, stf = 31, ftw = 39, wtl = 17, ltt = 19, tth = 30, htl = 38;
    //int sn = 4, sts = 2, stf = 3, ftw = 4, wtl = 2, ltt = 3, tth = 2, htl = 2;
    std::vector<long long> seeds(sn);
    std::vector<std::tuple<long long, long long, long long>> stsv(sts), stfv(stf), 
        ftwv(ftw), wtlv(wtl), lttv(ltt), tthv(tth), htlv(htl);

    std::string dummy1;
    std::cin >> dummy1;
    for(int i = 0; i < sn; ++i) std::cin >> seeds[i];

    readTuples(sts, stsv);
    readTuples(stf, stfv);
    readTuples(ftw, ftwv);
    readTuples(wtl, wtlv);
    readTuples(ltt, lttv);
    readTuples(tth, tthv);
    readTuples(htl, htlv);

    for(int i = 0; i < sn - 1; i += 2) {
        long long l = seeds[i], r = l + seeds[i + 1] - 1;

        for(long long s = l; s <= r; ++s) {
            long long loc = s;
        
            loc = isInRange(stsv, loc);
            loc = isInRange(stfv, loc);
            loc = isInRange(ftwv, loc);
            loc = isInRange(wtlv, loc);
            loc = isInRange(lttv, loc);
            loc = isInRange(tthv, loc);
            loc = isInRange(htlv, loc);

            ans = std::min(ans, loc);
        }
    }

    
    std::cout << ans << '\n';

    // -------------------------------------------
    auto end = std::chrono::steady_clock::now();
    auto dur = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "Duration: " << dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}