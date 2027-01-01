// plane2.cpp -- TWO-STEP search for symmetric projective-plane colourings (v4, clean rewrite).
// Per Claude's instructions [m:5]. Replaces v3 draft bugs (broken Gosper dead code, dead loop in
// dfsFamilies, dumpF opened too late, planesED never populated).
//
// STEP 1: enumerate ALL single-colour symmetric planes: N x N 0/1 tables B with
//   - exactly k ones in every row and every column,
//   - any two distinct rows share EXACTLY ONE common one-column,
//   - symmetry: B[s(i)][s(j)] = B[i][j] for all i,j (s given by a cycle list; lengths prime or 1).
// Report (a) count with no diagonal condition, (b) count restricted to empty main diagonal.
//
// STRUCTURE (derived; proof in NOTES.md):
//   Cycles of s: C_0..C_{m-1}, base_C = position 0. For row i = s^a(base_I):
//       B[i][j] = v_I[ s^{-a}(j) ],  where v_I := B[base_I][.] is the FULL N-wide row vector.
//   Conversely any tuple (v_C) of N-bit vectors defines a symmetric table by that formula,
//   and the map table <-> tuple is a bijection. So we enumerate one full vector per cycle.
//
// Plane conditions in terms of the v_C:
//   R1 rows:        |v_C| = k (shifts preserve weight).
//   R2 same cycle:  popcount(v_I & rotFwd(v_I, t)) == 1 for t = 1..L_I-1, where
//                   rotFwd(w,t)[u] = w[s^t(u)].  (Depends on v_I alone -> candidate filter.)
//   R3 diff cycles: popcount(v_I & rotFwd(v_J, t)) == 1 for every t in T(I,J) :=
//                   { (a-b) mod ord(s) : a < L_I, b < L_J } (computed exactly; join check).
//   Column sums + all pair conditions re-verified FROM SCRATCH at each leaf.
//
// STEP 2: from the empty-diagonal list, find ALL sets of `fam` pairwise disjoint planes
// (no cell in two planes; symmetry NOT used for this count). Increasing-index combination DFS
// with orbit-disjointness pruning; records max disjoint size met; writes families at once.
//
// Build: g++ -O2 -march=native -Wall -Wextra -o plane2 plane2.cpp
// Run:   ./plane2 NAME n k fam c1,c2,... [--dump FILE]

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>
#include <chrono>
#include <functional>

using namespace std;
using ll = long long;
using u64 = uint64_t;

static double now() {
    return chrono::duration<double>(chrono::steady_clock::now().time_since_epoch()).count();
}
static double tStart;
static void logline(const string& s) {
    printf("[t=%7.1fs] %s\n", now() - tStart, s.c_str());
    fflush(stdout);
}

// ---------------------------------------------------------------- config ----------
struct Config {
    string name;
    int n = 0, k = 0, fam = 0;
    vector<int> cycles;          // cycle lengths (prime or 1); sum must equal n
};
static Config cfg;
static int N;
static vector<int> perm;                       // s(i)
static vector<vector<int>> cycOf;              // cycle id -> row indices by position
static int ordS = 1;                           // order of s = lcm(cycle lengths)

static void buildPerm() {
    N = 0; for (int L : cfg.cycles) N += L;
    if (cfg.cycles.empty() || N != cfg.n) { fprintf(stderr, "bad cycles\n"); exit(2); }
    ordS = 1;
    for (int L : cfg.cycles) ordS = ordS / std::__gcd(ordS, L) * L;
    perm.assign(N, -1);
    cycOf.resize(cfg.cycles.size());
    int idx = 0;
    for (size_t c = 0; c < cfg.cycles.size(); c++) {
        cycOf[c].resize(cfg.cycles[c]);
        for (int a = 0; a < cfg.cycles[c]; a++) cycOf[c][a] = idx++;
    }
    for (size_t c = 0; c < cfg.cycles.size(); c++)
        for (int a = 0; a < cfg.cycles[c]; a++)
            perm[cycOf[c][a]] = cycOf[c][(a + 1) % cfg.cycles[c]];
}

// powP[t][i] = s^t(i), t = 0..ordS-1
static vector<vector<int>> powP;
static void buildPow() {
    powP.assign(ordS, vector<int>(N));
    for (int i = 0; i < N; i++) powP[0][i] = i;
    for (int t = 1; t < ordS; t++)
        for (int i = 0; i < N; i++) powP[t][i] = perm[powP[t - 1][i]];
}

// rotFwd(w,t)[j] = w[ s^t(j) ]   (pullback of the set w along s^t)
static u64 rotFwd(u64 w, int t) {
    t %= ordS; if (t < 0) t += ordS;
    u64 r = 0;
    for (int j = 0; j < N; j++) if ((w >> powP[t][j]) & 1ULL) r |= 1ULL << j;
    return r;
}

// ---------------------------------------------------------------- table + verify ----
static vector<u64> baseVec;   // per cycle: chosen v_C (set during join at leaves)

static void buildTable(vector<vector<char>>& B) {
    B.assign(N, vector<char>(N, 0));
    for (size_t I = 0; I < cycOf.size(); I++) {
        int L = cfg.cycles[I];
        for (int a = 0; a < L; a++) {
            int r = cycOf[I][a];
            int ia = (ordS - a % ordS) % ordS;      // s^{-a}
            for (int j = 0; j < N; j++)
                B[r][j] = ((baseVec[I] >> powP[ia][j]) & 1ULL) ? 1 : 0;
        }
    }
}

// from-scratch plane verification: row sums, col sums, every distinct row pair exactly one.
static bool verifyPlane(const vector<vector<char>>& B) {
    for (int i = 0; i < N; i++) {
        int s = 0; for (int j = 0; j < N; j++) s += B[i][j];
        if (s != cfg.k) return false;
    }
    for (int j = 0; j < N; j++) {
        int s = 0; for (int i = 0; i < N; i++) s += B[i][j];
        if (s != cfg.k) return false;
    }
    for (int i = 0; i < N; i++)
        for (int j = i + 1; j < N; j++) {
            int c = 0; for (int t = 0; t < N; t++) c += B[i][t] & B[j][t];
            if (c != 1) return false;
        }
    return true;
}

static bool emptyDiag(const vector<vector<char>>& B) {
    for (int i = 0; i < N; i++) if (B[i][i]) return false;
    return true;
}

// ---------------------------------------------------------------- step 1: candidates -
struct CycInfo {
    int L;
    u64 ownMask = 0;          // bits of own-cycle columns
};
static vector<CycInfo> cyc;
static vector<vector<u64>> cands;   // per cycle: valid full-row vectors

// occurring shifts T(I,J) as boolean mask over t = 0..ordS-1 (t=0 removed for I==J).
static vector<vector<char>> occT;

static void buildOcc() {
    int m = cfg.cycles.size();
    occT.assign(m, vector<char>(m * ordS, 0));
    for (int I = 0; I < m; I++)
        for (int J = 0; J < m; J++) {
            char* row = occT[I].data() + (size_t)J * ordS;
            for (int a = 0; a < cfg.cycles[I]; a++)
                for (int b = 0; b < cfg.cycles[J]; b++)
                    row[((a - b) % ordS + ordS) % ordS] = 1;
            if (I == J) row[0] = 0;   // distinct rows only
        }
}

// enumerate all N-bit vectors with popcount k recursively (no Gosper hack)
static void enumComb(int start, int left, u64 cur, function<void(u64)> fn) {
    if (left == 0) { fn(cur); return; }
    for (int i = start; i <= N - left; i++)
        enumComb(i + 1, left - 1, cur | (1ULL << i), fn);
}

static void genCands() {
    int m = cfg.cycles.size();
    cands.assign(m, {});
    for (int cid = 0; cid < m; cid++) {
        const CycInfo& C = cyc[cid];
        int L = C.L;
        vector<u64>& out = cands[cid];
        if (L == 1) {
            // fixed-point row: v constant on each column orbit of s. Enumerate unions of orbits
            // with total weight k. (Same-cycle pair condition vacuous.)
            vector<vector<int>> orbs;
            vector<char> seen(N, 0);
            for (int i = 0; i < N; i++) {
                if (seen[i]) continue;
                vector<int> o; int x = i;
                while (!seen[x]) { seen[x] = 1; o.push_back(x); x = perm[x]; }
                orbs.push_back(o);
            }
            function<void(int, u64, int)> dfs = [&](int oi, u64 v, int w) {
                if (w > cfg.k) return;
                if (oi == (int)orbs.size()) { if (w == cfg.k) out.push_back(v); return; }
                dfs(oi + 1, v, w);                                   // orbit off
                u64 om = 0; for (int x : orbs[oi]) om |= 1ULL << x;
                if (w + (int)orbs[oi].size() <= cfg.k)               // orbit on
                    dfs(oi + 1, v | om, w + (int)orbs[oi].size());
            };
            dfs(0, 0, 0);
            continue;
        }
        // L = p: enumerate weight-k vectors; keep those with popcount(v & rotFwd(v,t)) == 1
        // for t=1..L-1 (exact same-cycle condition; depends on v alone).
        enumComb(0, cfg.k, 0ULL, [&](u64 v) {
            bool ok = true;
            for (int d = 1; d < L && ok; d++) {
                u64 r = rotFwd(v, d);
                if (__builtin_popcountll(v & r) != 1) ok = false;
            }
            if (ok) out.push_back(v);
        });
    }
}

// ---------------------------------------------------------------- step 1: join ------
static ll nodes = 0, leavesChecked = 0, planesAll = 0, planesEmptyDiag = 0;
static vector<int> choice;
static vector<vector<char>> Bwork;
static string dumpFile;
static FILE* dumpF = nullptr;
static ll dumpPlanesWritten = 0;   // for periodic flush: a killed run must not lose the dump

// step-2 inputs: empty-diagonal plane tables + their orbit coverage bits
struct PlaneRec { vector<u64> rowMasks; };   // per row i: bitmask of one-columns (for orbits)
static vector<PlaneRec> planesED;

static void recordPlane() {
    // build + verify from scratch (ground truth)
    buildTable(Bwork);
    if (!verifyPlane(Bwork)) return;          // should never happen; safety net
    planesAll++;
    bool ed = emptyDiag(Bwork);
    if (ed) {
        planesEmptyDiag++;
        PlaneRec rec;
        for (int i = 0; i < N; i++) {
            u64 m = 0;
            for (int j = 0; j < N; j++) if (Bwork[i][j]) m |= 1ULL << j;
            rec.rowMasks.push_back(m);
        }
        planesED.push_back(rec);
        if (dumpF) {
            fprintf(dumpF, "PLANE\n");
            for (int i = 0; i < N; i++) {
                for (int j = 0; j < N; j++) fputc("01"[(unsigned char)Bwork[i][j]], dumpF);
                fputc('\n', dumpF);
            }
            if ((++dumpPlanesWritten & 8191) == 0) fflush(dumpF);  // keep dump on disk within ~4 MB of truth
        }
    }
}

static bool joinCheck(int cid) {
    // check all pairs (prev cycle pi < cid): for every occurring shift t: popcount == 1
    u64 vj = cands[cid][choice[cid]];
    for (int pi = 0; pi < cid; pi++) {
        u64 vi = cands[pi][choice[pi]];
        const char* row = occT[pi].data() + (size_t)cid * ordS;
        for (int t = 0; t < ordS; t++) {
            if (!row[t]) continue;
            u64 r = rotFwd(vj, t);
            if (__builtin_popcountll(vi & r) != 1) return false;
        }
    }
    return true;
}

static void dfsJoin(int cid) {
    nodes++;
    if ((nodes & 0xFFFFF) == 0) {
        char buf[256];
        snprintf(buf, sizeof buf, "join depth %d/%d nodes=%lld planesAll=%lld planesEmptyDiag=%lld",
                 cid, (int)cyc.size(), nodes, planesAll, planesEmptyDiag);
        logline(buf);
    }
    if (cid == (int)cyc.size()) {
        leavesChecked++;
        // materialize chosen per-cycle row vectors, then full from-scratch check; N <= 21 so it is cheap.
        baseVec.assign(cyc.size(), 0);
        for (size_t I = 0; I < cyc.size(); I++) baseVec[I] = cands[I][choice[I]];
        recordPlane();
        return;
    }
    for (size_t ci = 0; ci < cands[cid].size(); ci++) {
        choice[cid] = (int)ci;
        if (!joinCheck(cid)) continue;
        dfsJoin(cid + 1);
    }
}

// ---------------------------------------------------------------- step 2: families --
// cell orbits over ALL cells (i,j), flattened i*N+j. Orbits of s acting on pairs.
static vector<vector<int>> cellOrbits;
static int nCellOrbs = 0;

static void buildCellOrbits() {
    vector<char> seen(N * N, 0);
    cellOrbits.clear();
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            if (seen[i * N + j]) continue;
            vector<int> orb; int x = i, y = j;
            while (!seen[x * N + y]) { seen[x * N + y] = 1; orb.push_back(x * N + y); x = perm[x]; y = perm[y]; }
            cellOrbits.push_back(move(orb));
        }
    nCellOrbs = cellOrbits.size();
}

// per plane: set of orbits it covers (orbit covered iff any of its cells is a one)
static vector<vector<char>> planeCovers;   // [plane][orbit] 0/1
static int maxDisjointMet = 0;

struct Family { vector<int> planes; };
static vector<Family> families;
static ll famNodes = 0, famLeaves = 0;
static double tLastFamLog = 0;

// Enumerate ALL sets of size `fam` that are pairwise disjoint (no shared cell).
// Increasing-index combination DFS with orbit-disjointness pruning. Complete: every
// combination is considered in increasing index order, so no set is missed or repeated.
static const size_t FAMILY_STORE_CAP = 20000000; // memory guard: count stays exact via famLeaves
static void dfsFamilies(int startIdx, vector<int>& cur, vector<char>& usedOrb) {
    famNodes++;
    double nowT = now();
    if (nowT - tLastFamLog > 120.0) {
        tLastFamLog = nowT;
        logline("STEP2 progress nodes=" + to_string(famNodes) +
                " leaves=" + to_string(famLeaves) +
                " curDepth=" + to_string(cur.size()));
    }
    if ((int)cur.size() == cfg.fam) {
        famLeaves++;
        if (families.size() < FAMILY_STORE_CAP) families.push_back(Family{cur});
        else if (families.size() == FAMILY_STORE_CAP)
            logline("STEP2 WARNING family store capped at " + to_string(FAMILY_STORE_CAP) +
                    "; counting continues via famLeaves");
        char buf[160];
        snprintf(buf, sizeof buf, "FAMILY FOUND size %d (nodes=%lld)", cfg.fam, famNodes);
        logline(buf);
        if (dumpF) {
            fprintf(dumpF, "FAMILY");
            for (int p : cur) fprintf(dumpF, " %d", p);
            fprintf(dumpF, "\n");
            fflush(dumpF);
        }
        return;
    }
    // prune: not enough planes left to fill the set
    if ((int)planesED.size() - startIdx < cfg.fam - (int)cur.size()) return;
    for (int pi = startIdx; pi < (int)planesED.size(); pi++) {
        const vector<char>& cov = planeCovers[pi];
        bool ok = true;
        for (int o = 0; o < nCellOrbs; o++) if (cov[o] && usedOrb[o]) { ok = false; break; }
        if (!ok) continue;
        for (int o = 0; o < nCellOrbs; o++) if (cov[o]) usedOrb[o] = 1;
        cur.push_back(pi);
        maxDisjointMet = max(maxDisjointMet, (int)cur.size());
        dfsFamilies(pi + 1, cur, usedOrb);
        cur.pop_back();
        for (int o = 0; o < nCellOrbs; o++) if (cov[o]) usedOrb[o] = 0;
    }
}

// ---------------------------------------------------------------- main ---------------
static void parseArgs(int argc, char** argv) {
    if (argc < 6) { fprintf(stderr, "usage: plane2 NAME n k fam c1,c2,... [--dump FILE]\n"); exit(2); }
    cfg.name = argv[1];
    cfg.n = atoi(argv[2]);
    cfg.k = atoi(argv[3]);
    cfg.fam = atoi(argv[4]);
    {
        string s(argv[5]);
        size_t pos = 0;
        while (pos < s.size()) {
            size_t comma = s.find(',', pos);
            if (comma == string::npos) comma = s.size();
            cfg.cycles.push_back(atoi(s.substr(pos, comma - pos).c_str()));
            pos = comma + 1;
        }
    }
    for (int i = 6; i < argc; i++) {
        if (!strcmp(argv[i], "--dump") && i + 1 < argc) dumpFile = argv[++i];
    }
}

int main(int argc, char** argv) {
    tStart = now();
    parseArgs(argc, argv);
    buildPerm();
    buildPow();
    buildOcc();

    // cycle info
    cyc.resize(cfg.cycles.size());
    for (size_t c = 0; c < cfg.cycles.size(); c++) {
        cyc[c].L = cfg.cycles[c];
        cyc[c].ownMask = 0;
        for (int x : cycOf[c]) cyc[c].ownMask |= 1ULL << x;
    }

    logline("cfg " + cfg.name + " N=" + to_string(N) + " k=" + to_string(cfg.k) +
            " fam=" + to_string(cfg.fam) + " ordS=" + to_string(ordS));

    // open dump file BEFORE step 1 so PLANE records are written as found
    if (!dumpFile.empty()) {
        dumpF = fopen(dumpFile.c_str(), "w");
        if (!dumpF) { perror("fopen"); exit(2); }
    }

    genCands();
    {
        string s = "candidates per cycle:";
        for (auto& v : cands) s += " " + to_string(v.size());
        logline(s);
    }

    choice.assign(cyc.size(), 0);
    dfsJoin(0);

    logline("STEP1 FINISHED planesAll=" + to_string(planesAll) +
            " planesEmptyDiag=" + to_string(planesEmptyDiag) +
            " leavesChecked=" + to_string(leavesChecked) + " nodes=" + to_string(nodes));
    if (dumpF) fflush(dumpF);   // dump fully on disk before slow step 2 begins

    // ---------------- STEP 2: pairwise-disjoint sets from the empty-diagonal list --------
    buildCellOrbits();
    planeCovers.assign(planesED.size(), vector<char>(nCellOrbs, 0));
    for (size_t p = 0; p < planesED.size(); p++) {
        // orbit o is covered by plane p iff any cell of the orbit is a one in that plane.
        // Equivalent cell-level test: some (i,j) in orbit has B[i][j]=1. We have row masks,
        // so check directly per cell of the orbit.
        for (int o = 0; o < nCellOrbs; o++) {
            bool cov = false;
            for (int cell : cellOrbits[o]) {
                int i = cell / N, j = cell % N;
                if ((planesED[p].rowMasks[i] >> j) & 1ULL) { cov = true; break; }
            }
            planeCovers[p][o] = cov ? 1 : 0;
        }
    }
    logline("STEP2 orbit covers built: planes=" + to_string(planesED.size()) +
            " cellOrbits=" + to_string(nCellOrbs));

    {
        vector<int> cur;
        vector<char> usedOrb(nCellOrbs, 0);
        dfsFamilies(0, cur, usedOrb);
    }

    logline("STEP2 FINISHED families=" + to_string(families.size()) +
            " maxDisjointMet=" + to_string(maxDisjointMet) +
            " famNodes=" + to_string(famNodes));

    printf("FINISHED %s (a)_planesAll=%lld (b)_planesEmptyDiag=%lld (c)_families%d=%lld MAX_DISJOINT_MET=%d famNodes=%lld\n",
           cfg.name.c_str(), planesAll, planesEmptyDiag, cfg.fam, (ll)famLeaves, maxDisjointMet, (ll)famNodes);
    if (dumpF) fclose(dumpF);
    return 0;
}
