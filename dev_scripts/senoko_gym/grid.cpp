// Option C, "Lights across Tosa": solver and layout search. clang++ -O2 -std=c++17 -o grid grid.cpp
// 12 districts, 4 across and 3 down. Doors join neighbours and are open when both sides are lit. Each district draws 1 to 3 MW.
// A breaker in one district switches another on or off. Switching on is refused if the total would pass the supply. A district
// you are standing in can't be cut: no breaker for it is ever in it. Turbine switches add to the supply, once, for good.
//   grid search seed seconds lo hi      grid tosa seed seconds lo hi (doors only where the region has a link)      grid solve <file>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <cmath>
#include <algorithm>
using namespace std;
const char *NAME[12] = {"Timah", "Faber", "Pinestamp", "Senoko", "Telok", "Changu", "Bura", "Juran", "Tosa Port", "Moongrove", "Inka", "Corral"};
const int N = 12;
struct G { int dem[N]; unsigned door[N]; vector<int> br[N]; int tur[N]; int sup, start = 8, goal = 3; unsigned lit0; };
struct Res { int press = -1, moves = 0, states = 0, trapped = 0, refused = 0; vector<string> how; unsigned used = 0, visited = 0; int tu = 0; };
Res solve(const G &g) {
    // state: lit 12, room 4, turbines 2
    vector<int> tr; for (int i = 0; i < N; i++) if (g.tur[i]) tr.push_back(i); static vector<int> d, p; static vector<signed char> w; int T = 1 << tr.size(); d.assign(4096 * 12 * T, 1 << 20); p.assign(d.size(), -1); w.assign(d.size(), -1);
    auto K = [&](unsigned l, int r, int t) { return (int)((l * 12 + r) * T + t); }; auto load = [&](unsigned l) { int s = 0; for (int i = 0; i < N; i++) if (l >> i & 1) s += g.dem[i]; return s; };
    vector<vector<int>> bk(1); int s0 = K(g.lit0, g.start, 0); d[s0] = 0; bk[0].push_back(s0); Res R; int goal = -1; vector<int> all, goals; vector<pair<int,int>> ed;
    // cost: a press 100, a doorway 1
    for (size_t b = 0; b < bk.size(); b++) for (size_t q = 0; q < bk[b].size(); q++) { int k = bk[b][q]; if (d[k] != (int)b) continue; bool dup = false; for (size_t z = 0; z < q && !dup; z++) dup = bk[b][z] == k; if (dup) continue; all.push_back(k);
        int t = k % T, r = k / T % 12; unsigned l = k / T / 12; if (r == g.goal) { goals.push_back(k); if (goal < 0) goal = k; continue; }
        auto go = [&](int j, int c, int how) { ed.push_back({k, j}); if (d[j] > (int)b + c) { d[j] = b + c; p[j] = k; w[j] = how; if (bk.size() <= b + c) bk.resize(b + c + 1); bk[b + c].push_back(j); } };
        for (int m = 0; m < N; m++) if (g.door[r] >> m & 1 && l >> m & 1) go(K(l, m, t), 1, -1);
        int sup = g.sup; for (size_t i = 0; i < tr.size(); i++) if (t >> i & 1) sup += g.tur[tr[i]];
        for (int m : g.br[r]) { unsigned n = l ^ 1u << m; if (n >> m & 1 && load(n) > sup) continue; go(K(n, r, t), 100, m); }
        for (size_t i = 0; i < tr.size(); i++) if (tr[i] == r && !(t >> i & 1)) go(K(l, r, t | 1 << i), 100, 20 + i); }
    R.states = all.size(); if (goal < 0) return R; vector<int> c; for (int k = goal; k >= 0; k = p[k]) c.push_back(k); reverse(c.begin(), c.end());
    R.press = d[goal] / 100; R.moves = d[goal] % 100; for (int k : c) { int r = k / T % 12; unsigned l = k / T / 12; R.visited |= 1u << r; int h = w[k]; if (h >= 0 && h < 20) R.used |= 1u << h; if (h >= 20) R.tu |= 1 << (h - 20);
        char b[200]; sprintf(b, "%s%s%s  [%d MW:", h < 0 ? "at " : h >= 20 ? "turbine at " : (l >> h & 1) ? "light " : "cut ", h < 0 || h >= 20 ? NAME[r] : NAME[h], h >= 0 && h < 20 ? (string(" from ") + NAME[r]).c_str() : "", load(l)); string s = b; for (int i = 0; i < N; i++) if (l >> i & 1) s += string(" ") + NAME[i]; R.how.push_back(s + "]"); }
    vector<char> ok(d.size()); for (int k : goals) ok[k] = 1; bool ch = true; while (ch) { ch = false; for (int i = ed.size() - 1; i >= 0; i--) if (ok[ed[i].second] && !ok[ed[i].first]) ok[ed[i].first] = 1, ch = true; } for (int k : all) R.trapped += !ok[k];
    return R;
}
void show(const G &g, const Res &r) { printf("== presses %d doorways %d states %d trapped %d\nsupply %d lit %u\n", r.press, r.moves, r.states, r.trapped, g.sup, g.lit0); for (int i = 0; i < N; i++) { printf("room %d %d %u %d :", i, g.dem[i], g.door[i], g.tur[i]); for (int m : g.br[i]) printf(" %d", m); printf("   # %s %d MW -> ", NAME[i], g.dem[i]); for (int m : g.br[i]) printf("%s ", NAME[m]); printf("\n"); } for (auto &s : r.how) printf("# %s\n", s.c_str()); fflush(stdout); }
// the region's real links: routes, reserves, rail and the sea crossings
const int LINK[][2] = {{8, 4}, {8, 9}, {4, 0}, {4, 9}, {0, 1}, {1, 2}, {2, 5}, {1, 5}, {5, 6}, {6, 7}, {6, 3}, {5, 10}, {7, 10}, {7, 11}, {9, 10}};
int main(int c, char **v) {
    if (!strcmp(v[1], "solve")) { G g; FILE *f = fopen(v[2], "r"); char b[300]; while (fgets(b, 300, f)) { sscanf(b, "supply %d lit %u", &g.sup, &g.lit0); int i, d, t; unsigned dr; int at; if (sscanf(b, "room %d %d %u %d :%n", &i, &d, &dr, &t, &at) == 4) { g.dem[i] = d; g.door[i] = dr; g.tur[i] = t; char *q = b + at; int m, n; while (sscanf(q, " %d%n", &m, &n) == 1) g.br[i].push_back(m), q += n; } } Res r = solve(g); show(g, r); return r.press < 0 || r.trapped; }
    int seed = atoi(v[2]), secs = atoi(v[3]), lo = atoi(v[4]), hi = atoi(v[5]); mt19937 rg(seed); auto rnd = [&](int n) { return (int)(rg() % n); }; auto t0 = chrono::steady_clock::now(); auto el = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); }; double best = -1e9;
    auto sc = [&](const G &g, Res &r) { r = solve(g); if (r.press < 0) return -1000.0 + r.states * .01; double s = 10.0 * min(r.press, hi) - 15.0 * max(0, r.press - hi) + min(r.moves, 22) - (r.trapped ? 40 + r.trapped * .01 : 0) + 4 * __builtin_popcount(r.visited) + 15 * __builtin_popcount(r.tu); int nb = 0; for (int i = 0; i < N; i++) nb += g.br[i].size(); if (!strcmp(v[1], "tosa")) { int e = 0; for (int i = 0; i < N; i++) e += __builtin_popcount(g.door[i]); s += 2 * min(13, e / 2) - 8 * __builtin_popcount(~r.visited & 0xfff); } return s - 1.5 * nb; };
    const int L = sizeof LINK / sizeof *LINK; bool tosa = !strcmp(v[1], "tosa");
    auto flip = [&](G &g, int k) { g.door[LINK[k][0]] ^= 1u << LINK[k][1]; g.door[LINK[k][1]] ^= 1u << LINK[k][0]; };
    while (el() < secs) { G g; for (int i = 0; i < N; i++) g.dem[i] = 1 + rnd(3), g.door[i] = 0, g.tur[i] = 0; if (tosa) { for (int k = 0; k < L; k++) flip(g, k); } else for (int i = 0; i < N; i++) { if (i % 4 < 3 && rnd(5)) g.door[i] |= 1u << (i + 1), g.door[i + 1] |= 1u << i; if (i < 8 && rnd(5)) g.door[i] |= 1u << (i + 4), g.door[i + 4] |= 1u << i; }
        g.tur[rnd(N)] = 1; g.tur[rnd(N)] = 1; g.tur[g.start] = g.tur[g.goal] = 0; g.sup = 5 + rnd(2); g.lit0 = 1u << g.start; g.dem[g.start] = 1;
        for (int i = 0; i < N; i++) if (i != g.goal) { int n = 1 + rnd(2); while ((int)g.br[i].size() < n) { int m = rnd(N); if (m != i && find(g.br[i].begin(), g.br[i].end(), m) == g.br[i].end()) g.br[i].push_back(m); } }
        Res r; double cur = sc(g, r), T = 20; for (int it = 0; it < 4000 && el() < secs; it++, T *= .9985) { G n = g; int k = rnd(6), i = rnd(N); if (k < 4 && i != g.goal && n.br[i].size()) { int m = rnd(N), j = rnd(n.br[i].size()); if (m == i || find(n.br[i].begin(), n.br[i].end(), m) != n.br[i].end()) continue; n.br[i][j] = m; } else if (k == 4 && i != g.start) n.dem[i] = 1 + rnd(3); else if (k == 5 && tosa) { int j = rnd(L); if (rnd(3)) continue; flip(n, j); } else if (k == 5) { int j = i % 4 < 3 && rnd(2) ? i + 1 : i + 4; if (j >= N) continue; n.door[i] ^= 1u << j; n.door[j] ^= 1u << i; }
            Res q; double s = sc(n, q); if (s >= cur || rg() / 4294967296.0 < exp((s - cur) / T)) { g = n; cur = s; r = q; int td = 0; for (int i = 0; i < N; i++) td += g.tur[i]; if (s > best && q.press >= lo && q.press <= hi && !q.trapped && __builtin_popcount(q.tu) == td) { best = s; show(g, q); } } } }
}
