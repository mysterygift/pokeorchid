// The valve hall puzzle: layout search and solver. clang++ -O2 -std=c++17 -o valves valves.cpp
//   valves search SEED SECONDS LO HI      print better and better layouts (LO..HI turns of a wheel)
//   valves solve FILE                     walk every reachable state of one layout: the shortest way, and any state that can't be finished
//
// The hall is R+1 by C+1 walkways with open channels between them. Where channels meet stands a four-way valve with two positions:
//   0  joins north-east and south-west      1  joins north-west and south-east
// so the sea water coming in follows exactly one path, and every other channel is dry. Dry channels can be walked through at their steps.
// The boiler must be fed, and the water must have gone through the filters first (in at one end, out at the other).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <algorithm>
using namespace std;
const int R = 2, C = 3, NV = R * C, FR = R + 1, FC = C + 1, NF = FR * FC, NH = R * (C + 1), NE_ = NH + C * (R + 1);
enum { N, E, S, W };
enum { NONE, SEA, OUTFALL, FIN, FOUT, BOILER };
// edge ids: h(r, c) = the channel left of vertex c on line r (c = C: right end), v(r, c) = the one above vertex r in column c (r = R: bottom end)
int h(int r, int c) { return r * (C + 1) + c; }
int v(int r, int c) { return NH + r * C + c; }
int arm(int vx, int d) { int r = vx / C, c = vx % C; return d == N ? v(r, c) : d == S ? v(r + 1, c) : d == W ? h(r, c) : h(r, c + 1); }
struct L { int term[NE_]; unsigned has, step; vector<pair<int, int>> wheel; int bits, from, door; };   // has: channel exists; step: it can be crossed when dry
void ends(int e, int &a, int &da, int &b, int &db) {                      // the vertices at its two ends (-1 = the wall) and the side it arrives on
    a = b = -1; da = db = 0;
    if (e < NH) { int r = e / (C + 1), c = e % (C + 1); if (c > 0) a = r * C + c - 1, da = E; if (c < C) b = r * C + c, db = W; }
    else { int k = e - NH, r = k / C, c = k % C; if (r > 0) a = (r - 1) * C + c, da = S; if (r < R) b = r * C + c, db = N; }
}
void faces(int e, int &a, int &b) { if (e < NH) { int r = e / (C + 1), c = e % (C + 1); a = r * FC + c; b = a + FC; } else { int k = e - NH, r = k / C, c = k % C; a = r * FC + c; b = a + 1; } }
const int JOIN[2][4] = {{E, N, W, S}, {W, S, E, N}};
struct Flow { unsigned sea = 0, fresh = 0; int end = NONE; bool clean = false, capped = false; };
Flow flow(const L &l, int bits) {
    Flow f; int e = -1; for (int i = 0; i < NE_; i++) if (l.term[i] == SEA) e = i;
    int a, da, b, db; ends(e, a, da, b, db); int vx = a >= 0 ? a : b, d = a >= 0 ? da : db; f.sea |= 1u << e;
    for (int n = 0; n < 40; n++) {
        int out = JOIN[bits >> vx & 1][d], x = arm(vx, out);
        if (!(l.has >> x & 1)) { f.capped = true; return f; }
        (f.clean ? f.fresh : f.sea) |= 1u << x;
        ends(x, a, da, b, db); int nx = a == vx && b != vx ? b : a, nd = a == vx && b != vx ? db : da;
        if (nx < 0) {
            int t = l.term[x]; if (t == FIN && !f.clean) { f.clean = true; int y = -1; for (int i = 0; i < NE_; i++) if (l.term[i] == FOUT) y = i; f.fresh |= 1u << y; ends(y, a, da, b, db); vx = a >= 0 ? a : b; d = a >= 0 ? da : db; continue; }
            f.end = t; return f;
        }
        vx = nx; d = nd;
    }
    return f;
}
struct Res { int turns = -1, walks = 0, states = 0, trapped = 0, lost = 0, solved = 0, away = 0; unsigned used = 0, seen = 0; vector<string> how; int capped = 0; };
int corner(int vx, int q) { int r = vx / C, c = vx % C; return (r + (q >> 1)) * FC + c + (q & 1); }        // q: 0 NW, 1 NE, 2 SW, 3 SE
Res solve(const L &l) {
    static Flow fl[1 << NV]; for (int b = 0; b < 1 << NV; b++) fl[b] = flow(l, b);
    const int T = (1 << NV) * NF; static int d[T], p[T], w[T]; fill(d, d + T, 1 << 20); fill(p, p + T, -1);
    vector<vector<int>> bk(1); int s0 = l.bits * NF + l.from; d[s0] = 0; bk[0].push_back(s0); vector<int> all; vector<pair<int, int>> ed; Res R_; int goal = -1;
    auto good = [&](int b) { return fl[b].end == BOILER && fl[b].clean; };
    for (size_t k = 0; k < bk.size(); k++) for (size_t q = 0; q < bk[k].size(); q++) {
        int s = bk[k][q]; if (d[s] != (int)k) continue; if (find(all.begin(), all.end(), s) != all.end()) continue; all.push_back(s);
        int b = s / NF, f = s % NF; unsigned wet = fl[b].sea | fl[b].fresh; R_.seen |= 1u << f; if (fl[b].capped) R_.capped++;
        if (good(b)) { R_.solved++; if (f == l.door && goal < 0) goal = s; }
        auto go = [&](int n, int c, int how) { ed.push_back({s, n}); if (d[n] > (int)k + c) { d[n] = k + c; p[n] = s; w[n] = how; if (bk.size() <= k + c) bk.resize(k + c + 1); bk[k + c].push_back(n); } };
        for (int e = 0; e < NE_; e++) { int x, y; faces(e, x, y); if (x != f && y != f) continue; if ((l.has >> e & 1) && (!(l.step >> e & 1) || (wet >> e & 1))) continue; go(b * NF + (x == f ? y : x), 1, -1); }
        for (auto &u : l.wheel) if (corner(u.first, u.second) == f) go((b ^ 1 << u.first) * NF + f, 100, u.first);
    }
    R_.states = all.size(); if (goal < 0) return R_;
    static char ok[T], back[T]; memset(ok, 0, sizeof ok); memset(back, 0, sizeof back);
    for (int s : all) { if (good(s / NF) && s % NF == l.door) ok[s] = 1; if (s % NF == l.from) back[s] = 1; }
    for (bool ch = true; ch;) { ch = false; for (int i = ed.size() - 1; i >= 0; i--) { if (ok[ed[i].second] && !ok[ed[i].first]) ok[ed[i].first] = 1, ch = true; if (back[ed[i].second] && !back[ed[i].first]) back[ed[i].first] = 1, ch = true; } }
    for (int s : all) R_.trapped += !ok[s], R_.lost += !back[s];
    // solved, but the door can't be walked to without turning another wheel
    for (int s : all) if (good(s / NF)) { vector<int> st{s}; vector<char> sn(NF); sn[s % NF] = 1; while (!st.empty()) { int t = st.back(); st.pop_back(); for (auto &x : ed) if (x.first == t && x.second / NF == s / NF && !sn[x.second % NF]) sn[x.second % NF] = 1, st.push_back(x.second); } R_.away += !sn[l.door]; }
    vector<int> c; for (int s = goal; s >= 0; s = p[s]) c.push_back(s); reverse(c.begin(), c.end()); R_.turns = d[goal] / 100; R_.walks = d[goal] % 100;
    const char *t[] = {"stops at a cap", "", "the outfall", "the filters", "the filters' far end", "THE BOILER"};
    for (size_t i = 1; i < c.size(); i++) { char o[160]; int f = c[i] % NF; if (w[c[i]] < 0) snprintf(o, 160, "walk to %c%d", 'A' + f % FC, f / FC + 1); else { Flow &q = fl[c[i] / NF]; snprintf(o, 160, "TURN %d -> water: %s%s", w[c[i]] + 1, q.clean ? "filters, then " : "", t[q.end]); R_.used |= 1u << w[c[i]]; } R_.how.push_back(o); }
    return R_;
}
void show(const L &l, const Res &r) {
    printf("== turns %d walks %d states %d trapped %d cut-off %d solved %d solved-but-door-shut %d capped %d\n", r.turns, r.walks, r.states, r.trapped, r.lost, r.solved, r.away, r.capped);
    printf("start %d from %d door %d has %u step %u\nterm", l.bits, l.from, l.door, l.has, l.step); for (int i = 0; i < NE_; i++) printf(" %d", l.term[i]); printf("\nwheels %zu", l.wheel.size()); for (auto &w : l.wheel) printf("  %d %d", w.first, w.second); printf("\n");
    for (auto &s : r.how) printf("# %s\n", s.c_str()); fflush(stdout);
}
int main(int c, char **a) {
    if (!strcmp(a[1], "solve")) { L l{}; FILE *f = fopen(a[2], "r"); char b[400]; while (fgets(b, 400, f)) { if (sscanf(b, "start %d from %d door %d has %u step %u", &l.bits, &l.from, &l.door, &l.has, &l.step) == 5) continue; if (!strncmp(b, "term", 4)) { char *q = b + 4; for (int i = 0; i < NE_; i++) l.term[i] = strtol(q, &q, 10); } if (!strncmp(b, "wheels", 6)) { char *q = b + 6; int n = strtol(q, &q, 10); while (n--) { int x = strtol(q, &q, 10), y = strtol(q, &q, 10); l.wheel.push_back({x, y}); } } } Res r = solve(l); show(l, r); return r.turns < 0 || r.trapped || r.lost; }
    mt19937 g(atoi(a[2])); int secs = atoi(a[3]), lo = atoi(a[4]), hi = atoi(a[5]); auto rnd = [&](int n) { return (int)(g() % n); };
    auto t0 = chrono::steady_clock::now(); auto el = [&] { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); }; double best = -1e9;
    auto score = [&](const L &l, Res &r) { if (flow(l, l.bits).end != OUTFALL || flow(l, l.bits).clean) return -5000.0; r = solve(l); if (r.turns < 0) return -1000.0 + r.states * .1; double s = 12.0 * min(r.turns, hi) - 20.0 * max(0, r.turns - hi) + min(r.walks, 16); s -= r.trapped || r.lost ? 60 + .1 * (r.trapped + r.lost) : 0; s -= (r.away ? 25 : 0) + (r.capped ? 20 + r.capped * .02 : 0); s += 6 * __builtin_popcount(r.used) + 3 * __builtin_popcount(r.seen) - 3.0 * l.wheel.size(); return s; };
    while (el() < secs) {
        L l{}; l.has = (1u << NE_) - 1; l.step = l.has;
        // sea and outfall on the left or the bottom, boiler at the top, filters down the right wall
        int lb[] = {h(0, 0), h(1, 0), v(R, 0), v(R, 1), v(R, 2)}, i = rnd(5), j; do j = rnd(5); while (j == i); l.term[lb[i]] = SEA; l.term[lb[j]] = OUTFALL; int fr = rnd(2); l.term[h(fr, C)] = FIN; l.term[h(1 - fr, C)] = FOUT; int bc = rnd(C); l.term[v(0, bc)] = BOILER;
        for (int e = 0; e < NE_; e++) { int p, dp, q, dq; ends(e, p, dp, q, dq); if ((p < 0 || q < 0) && !l.term[e]) l.has &= ~(1u << e); }
        l.door = rnd(FC); l.from = 2 * FC + rnd(FC); l.bits = rnd(1 << NV);
        for (int x = 0; x < NV; x++) { l.wheel.push_back({x, rnd(4)}); if (rnd(2)) l.wheel.push_back({x, rnd(4)}); }
        Res r; double cur = score(l, r), T = 25;
        for (int it = 0; it < 6000 && el() < secs; it++, T *= .9988) {
            L n = l; int k = rnd(8);
            if (k == 0) n.bits ^= 1 << rnd(NV); else if (k == 1) n.door = rnd(FC); else if (k == 2) n.from = 2 * FC + rnd(FC);
            else if (k <= 4) { int e = rnd(NE_); if (!(n.has >> e & 1)) continue; n.step ^= 1u << e; }
            else if (k == 5) n.wheel[rnd(n.wheel.size())].second = rnd(4);
            else if (k == 6) { n.wheel.push_back({rnd(NV), rnd(4)}); } else { int z = rnd(n.wheel.size()), m = 0; for (auto &u : n.wheel) m += u.first == n.wheel[z].first; if (m < 2) continue; n.wheel.erase(n.wheel.begin() + z); }
            sort(n.wheel.begin(), n.wheel.end()); n.wheel.erase(unique(n.wheel.begin(), n.wheel.end()), n.wheel.end());
            Res q; double s = score(n, q); if (s >= cur || g() / 4294967296.0 < exp((s - cur) / T)) { l = n; cur = s; r = q; if (s > best && q.turns >= lo && q.turns <= hi && !q.trapped && !q.lost) best = s, show(l, q); }
        }
    }
}
