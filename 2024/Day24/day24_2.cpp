#include <bits/stdc++.h>
#include <thread>
#ifdef LOCAL
#include <cpinc/debug.h>
#else
#define debug(...)
#define debugv(...)
#endif

// https://adventofcode.com/2024/day/24
// g++ -std=c++17 -O3 -DLOCAL sol.cpp -o sol.exe && sol.exe < input.txt

int main() {
    // -------------------------------------------
    auto clock_start = std::chrono::steady_clock::now();
    // -------------------------------------------
    
    long long ans = 0LL;

    // a whole fucking lot of manual search
    //
    // well, first i took the soution of part 1 and checked which bits
    // where wrong in the outcome of the system compared to the addition of x and y
    // this gave me some "seeeds" to look for
    // 
    // then i knew that if this is an addition, the procedure for each bit has to be the
    // same in terms of what bitoperations with which previous calculated bits have to
    // be done
    //
    // then i just simulated a few of the bits; i.e. wrote down the first few recursions
    // then i got the pattern how it had to look, and then i looked at my seeds and if
    // there were differences. if so, look for what

    // z00 = y00 XOR x00

    // z01 = thc XOR brj
    //     = (y01 XOR x01) XOR (x00 AND y00)

    // z02 = wsw XOR bmc
    //     = (x02 XOR y02) XOR (ngv OR hhp)
    //     = (x02 XOR y02) XOR ((x01 AND y01) OR (brj AND thc))
    //     = (x02 XOR y02) XOR (((x00 AND y00) AND (y01 XOR x01)) OR (x01 AND y01))

    // z03 = wps XOR kmn
    //     = (x03 XOR y03) XOR (qfb OR snk)
    //     = (x03 XOR y03) XOR ((y02 AND x02) OR (bmc AND wsw))

    // z04 = shk XOR rkw
    //     = (x04 XOR y04) XOR (btc OR pvw)
    //     = (x04 XOR y04) XOR ((y03 AND x03) OR (wps AND kmn))

    // z05 = tmr XOR pnf
    //     = (x05 XOR y05) XOR (pbq OR dpv)
    //     = (x05 XOR y05) XOR ((x04 AND y04) OR (rkw AND shk))

    // z06 = qgc XOR kfh
    //     = (x06 XOR y06) XOR (djt OR sbf)
    //     = (x06 XOR y06) XOR ((x05 AND y05) OR (pnf AND tmr))

    // z07 = kpv XOR rvc
    //     = (x07 XOR y07) XOR (mwg OR cfw)
    //     = (x07 XOR y07) XOR ((x06 AND y06) OR (qgc AND kfh))

    // z07 = x07 AND y07 !!!

    // z08 = bcp XOR rgc !!!
    //     = (x08 XOR y08) XOR (swt OR ghb)
    //     = (x08 XOR y08) XOR ((kpv XOR rvc) OR (rvc AND kpv))

    // swap(z07, swt)

    // z09 = vpv XOR ddq
    //     = (y09 XOR x09) XOR (pbh OR htn)
    //     = (x08 XOR y08) XOR ((x08 AND y08) OR (bcp AND rgc))

    // z10 = ggd XOR dfm
    //     = (x10 XOR y10) XOR (nnh OR bjr)
    //     = (x10 XOR y10) XOR ((x09 AND y09) OR (vpv AND ddq))

    // z11 = cft XOR gsf
    //     = (y11 XOR x11) XOR (pgp OR skw)
    //     = (y11 XOR x11) XOR ((x10 AND y10) OR (dfm AND ggd))

    // z12 = mnh XOR bqw
    //     = (x12 XOR y12) XOR (wmn OR nhd)
    //     = (x12 XOR y12) XOR ((y11 AND x11) OR (cft AND gsf))

    // pqc = (dwq XOR pgq)
    //     = (y13 XOR x13) XOR (dsw OR pmr)
    //     = (y13 XOR x13) XOR ((x12 AND y12) OR (bqw AND mnh))

    // z13 = skt OR wpp !!!
    //     = (y13 AND x13) OR (pgq AND dwq)
    //     = (y13 AND x13) OR ((y13 XOR x13) AND (dsw OR pmr))

    // z14 = fcr XOR z13
    //     = (y14 XOR x14) XOR (skt OR wpp)
    //     = (y14 XOR x14) XOR ((y13 AND x13) OR (pgq AND dwq))

    // z14 = fcr XOR pqc !!!
    //     = (y14 XOR x14) XOR (dwq XOR pgq)
    //     = (y14 XOR x14) XOR ((y13 XOR x13) XOR (dsw OR pmr))

    // swap(pqc, z13)

    // z15 = wph XOR phn
    //     = (wph XOR phn) XOR (bsd OR cpf)
    //     = (wph XOR phn) XOR ((x14 AND y14) OR (pqc AND fcr))

    // z23 = pgt XOR hbv

    // z24 = ktp XOR rjm !!!
    //     = (x24 AND y24) XOR (cms OR qdw)
    //     = (x24 AND y24) XOR ((y23 AND x23) OR (pgt AND hbv))

    // z25 = gvs XOR hnw !!!
    //     = (x25 XOR y25) XOR (wsv OR pwn)
    //     = (x25 XOR y25) XOR ((y24 XOR x24) OR (rjm AND ktp))

    // swap(rjm, wsv)

    // z26 = pmm XOR vgm
    //     = (y26 XOR x26) XOR (vdr OR dkd)
    //     = (y26 XOR x26) XOR ((x25 AND y25) OR (hnw AND gvs))

    // z27 = cdb XOR rtm
    //     = (x27 XOR y27) XOR (dmw OR sbq)
    //     = (x27 XOR y27) XOR ((x26 AND y26) OR (vgm AND pmm))

    // z30 = msm XOR fdm

    // z31 = kqk AND djr !!!
    //     = (x31 XOR y31) AND (hcg OR cwb) 
    //     = (x31 XOR y31) AND ((x30 AND y30) OR (msm AND fdm))

    // z32 = vdd XOR dgk !!!
    //     = (x32 XOR y32) XOR (bgs OR dvp)
    //     = (x32 XOR y32) XOR ((x31 AND y31) OR (djr XOR kqk))

    // swap(z31, bgs)

    // z33 = chd XOR mrp
    //     = (y33 XOR x33) XOR (wdr OR htq)
    //     = (y33 XOR x33) XOR ((x32 AND y32) OR (vdd AND dgk))

    // z34 = rgh XOR nng
    //     = (y34 XOR x34) XOR (cwg OR vjs)
    //     = (y34 XOR x34) XOR ((x33 AND y33) OR (chd AND mrp))

    // z41 = dns XOR qbf

    // z42 = qsm XOR bqd
    //     = (x42 XOR y42) XOR (bwr OR vqn)
    //     = (x42 XOR y42) XOR ((y41 AND x41) OR (dns AND qbf))

    // z43 = kmm XOR jfh
    //     = (x43 XOR y43) XOR (skc OR bnc)
    //     = (x43 XOR y43) XOR ((x42 AND y42) OR (bqd AND qsm))

    // z44 = wvr XOR gpq
    //     = (y44 XOR x44) XOR (htd OR scm)
    //     = (y44 XOR x44) XOR ((x43 AND y43) OR (jfh AND kmm))

    // z45 = sng OR hsd
    //     = (y44 AND x44) OR (wvr AND gpq)
    //     = (y44 AND x44) OR ((y44 XOR x44) AND (htd OR scm))
    //     = (y44 AND x44) OR ((y44 XOR x44) AND (htd OR scm))


    // swap(z07, swt)
    // swap(pqc, z13)
    // swap(rjm, wsv)
    // swap(z31, bgs)

    std::set<std::string> ord;
    ord.insert("z07"); ord.insert("swt");
    ord.insert("pqc"); ord.insert("z13");
    ord.insert("rjm"); ord.insert("wsv");
    ord.insert("z31"); ord.insert("bgs");

    debug(ord);
    


    std::cout << ans << '\n';

    // -------------------------------------------
    auto clock_end = std::chrono::steady_clock::now();
    auto clock_dur = std::chrono::duration_cast<std::chrono::milliseconds>(clock_end - clock_start);
    std::cout << "Duration: " << clock_dur.count() << "ms\n";
    // -------------------------------------------

    return 0;
}