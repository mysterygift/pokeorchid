// Option A, "Into the wind": solver and layout search. clang++ -O2 -std=c++17 -o wind wind.cpp
// One wind for the whole hill (0 = blowing north, 1 east, 2 south, 3 west). A control box turns it a quarter clockwise.
//   .  grass    #  rock, hut or tree: blocks you and shelters the 3 cells downwind of it    B  control box (also shelters)
//   N E S W  turbine facing that way (shelters): it spins while the wind blows into its face, and while it spins its gate is open
//   1..4  gate of the 1st..4th turbine in reading order (a low gate: gives no shelter)
//   -  |  rail, with a sail cart on it: the wind rolls it to the end of its rail. You can cross the rail, not the cart. It shelters
//   o  low fence: blocks you, no shelter           s start    g goal
// In the open you are blown downwind until you reach shelter or something stops you.
//   wind solve <file>      wind search W H boxes turbines carts seed seconds lo hi
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <random>
#include <chrono>
#include <cmath>
using namespace std;
const int DX[4] = {0, 1, 0, -1}, DY[4] = {-1, 0, 1, 0}, SH = 3;
struct Cart { int c, d, n; };                             // first cell, step (1 or W), cells
struct Map {
    int W, H; string t; vector<int> turb; vector<int> face; vector<Cart> cart; int start, goal, w0 = 0;
    bool parse() {
        turb.clear(); face.clear(); cart.clear(); start = goal = -1;
        for (int i = 0; i < W * H; i++) { char c = t[i]; const char *p = strchr("NESW", c); if (c && p) turb.push_back(i), face.push_back(p - "NESW"); if (c == 's') start = i; if (c == 'g') goal = i;
            if (c == '-' && (i % W == 0 || t[i-1] != '-')) { int n = 0; while (i % W + n < W && t[i+n] == '-') n++; cart.push_back({i, 1, n}); }
            if (c == '|' && (i < W || t[i-W] != '|')) { int n = 0; while (i + n * W < W * H && t[i+n*W] == '|') n++; cart.push_back({i, W, n}); } }
        return start >= 0 && goal >= 0;
    }
};
struct Sim {
    const Map &m; int pos, w, cp[4];
    Sim(const Map &m) : m(m) {}
    bool spin(int k) const { return m.face[k] == ((w + 2) & 3); }
    bool cartAt(int c) const { for (int i = 0; i < (int)m.cart.size(); i++) if (m.cart[i].c + m.cart[i].d * cp[i] == c) return true; return false; }
    bool tall(int c) const { char t = m.t[c]; return t == '#' || t == 'B' || strchr("NESW", t) || cartAt(c); }
    bool block(int c) const { char t = m.t[c]; if (tall(c) || t == 'o') return true; if (t >= '1' && t <= '4') return t - '1' >= (int)m.turb.size() || !spin(t - '1'); return false; }
    int nb(int c, int d) const { int x = c % m.W + DX[d], y = c / m.W + DY[d]; return x < 0 || y < 0 || x >= m.W || y >= m.H ? -1 : y * m.W + x; }
    bool lee(int c, int w) const { int u = (w + 2) & 3; for (int k = 0; k < SH; k++) { c = nb(c, u); if (c < 0) return true; if (tall(c)) return true; } return false; }
    int blow() { int n = 0; while (!lee(pos, w)) { int q = nb(pos, w); if (q < 0 || block(q)) break; pos = q; n++; if (pos == m.goal) break; } return n; }
    void roll() { for (int i = 0; i < (int)m.cart.size(); i++) { bool v = m.cart[i].d != 1; int s = 0; if (v && w == 0) s = -1; if (v && w == 2) s = 1; if (!v && w == 1) s = 1; if (!v && w == 3) s = -1;
        while (s && cp[i] + s >= 0 && cp[i] + s < m.cart[i].n && m.cart[i].c + m.cart[i].d * (cp[i] + s) != pos) cp[i] += s; } }
    int key() const { int k = pos * 4 + w; for (int i = 0; i < (int)m.cart.size(); i++) k = k * 8 + cp[i]; return k; }
    void set(int k) { for (int i = (int)m.cart.size() - 1; i >= 0; i--) cp[i] = k % 8, k /= 8; w = k & 3; pos = k >> 2; }
    void init() { pos = m.start; w = m.w0; for (int i = 0; i < (int)m.cart.size(); i++) cp[i] = 0; roll(); }
};
struct Res { int press = -1, steps = 0, states = 0, trapped = 0, gusts = 0; vector<int> path; string acts; unsigned box = 0, gate = 0; };
// cheapest by presses, then steps (0-1 BFS over presses, BFS by steps inside)
Res solve(const Map &m, bool full) {
    Res r; unordered_map<int,int> id; vector<int> key, pr, st, par; vector<char> act; vector<vector<int>> back; Sim s(m); s.init(); if (s.lee(m.start, s.w) == false) return r;
    auto get = [&](int k) { auto f = id.find(k); if (f != id.end()) return f->second; int i = key.size(); id[k] = i; key.push_back(k); pr.push_back(1 << 20); st.push_back(1 << 20); par.push_back(-1); act.push_back(0); back.push_back({}); return i; };
    vector<vector<int>> bucket(1); int a = get(s.key()); pr[a] = st[a] = 0; bucket[0].push_back(a); int goal = -1; vector<char> done; vector<int> goals;
    for (size_t b = 0; b < bucket.size(); b++) for (size_t q = 0; q < bucket[b].size(); q++) { int i = bucket[b][q]; if (done.size() < key.size()) done.resize(key.size() * 2); if (done[i] || pr[i] != (int)b) continue; done[i] = 1;
        s.set(key[i]); if (s.pos == m.goal) { goals.push_back(i); if (goal < 0) goal = i; if (!full) goto out; continue; }
        for (int d = 0; d < 4; d++) { s.set(key[i]); int n = s.nb(s.pos, d); if (n < 0) continue; int press = 0;
            if (m.t[n] == 'B') { s.w = (s.w + 1) & 3; s.roll(); s.blow(); press = 1; } else { if (s.block(n)) continue; s.pos = n; if (n != m.goal) s.blow(); }
            int j = get(s.key()); back[j].push_back(i); int np = pr[i] + press, ns = st[i] + 1;
            if (np < pr[j] || (np == pr[j] && ns < st[j])) { if (done.size() > (size_t)j && done[j]) continue; pr[j] = np; st[j] = ns; par[j] = i; act[j] = press ? "^>v<"[d] : "NESW"[d]; if ((int)bucket.size() <= np) bucket.resize(np + 1); bucket[np].push_back(j); } } }
out: r.states = key.size(); if (goal < 0) return r;
    r.press = pr[goal]; r.steps = st[goal] - pr[goal];
    for (int i = goal; i >= 0; i = par[i]) { r.path.push_back(key[i]); if (act[i]) r.acts += act[i]; } reverse(r.path.begin(), r.path.end()); reverse(r.acts.begin(), r.acts.end());
    if (full) { vector<char> ok(key.size()); vector<int> q = goals; for (int x : q) ok[x] = 1; while (q.size()) { int x = q.back(); q.pop_back(); for (int y : back[x]) if (!ok[y]) ok[y] = 1, q.push_back(y); } r.trapped = count(ok.begin(), ok.end(), 0); }
    Sim p(m); p.set(r.path[0]); for (size_t k = 0; k < r.acts.size(); k++) { p.set(r.path[k]); int d = (int)(string("NESW^>v<").find(r.acts[k])); if (d >= 4) { int n = p.nb(p.pos, d - 4), ix = 0; for (int i = 0; i < n; i++) ix += m.t[i] == 'B'; r.box |= 1u << ix; }
        else { int c = p.nb(p.pos, d); Sim e(m); e.set(r.path[k+1]); int n = 0; while (1) { if (m.t[c] >= '1' && m.t[c] <= '4') r.gate |= 1u << (m.t[c] - '1'); if (c == e.pos || n > 40) break; c = p.nb(c, p.w); n++; if (c < 0) break; } r.gusts += n > 0; } }
    return r;
}
void show(const Map &m, const Res &r) { printf("== presses %d steps %d gusts %d states %d trapped %d\nsize %d %d wind %d\n", r.press, r.steps, r.gusts, r.states, r.trapped, m.W, m.H, m.w0);
    for (int y = 0; y < m.H; y++) printf("%s\n", m.t.substr(y * m.W, m.W).c_str()); printf("route %s\n", r.acts.c_str()); Sim s(m); printf("path"); for (int k : r.path) { s.set(k); printf(" %d,%d,%d", s.pos % m.W, s.pos / m.W, s.w); for (int i = 0; i < (int)m.cart.size(); i++) printf(",%d", s.cp[i]); } printf("\n"); fflush(stdout); }
int main(int c, char **v) {
    if (!strcmp(v[1], "solve")) { Map m; FILE *f = fopen(v[2], "r"); char b[200]; m.W = 0; while (fgets(b, 200, f)) { if (sscanf(b, "size %d %d wind %d", &m.W, &m.H, &m.w0) == 3) { for (int y = 0; y < m.H; y++) { if (!fgets(b, 200, f)) return 2; m.t += string(b, m.W); } } } m.parse(); Res r = solve(m, true); show(m, r); return r.press < 0 || r.trapped; }
    int W = atoi(v[2]), H = atoi(v[3]), nb = atoi(v[4]), nt = atoi(v[5]), nc = atoi(v[6]), seed = atoi(v[7]), secs = atoi(v[8]), lo = atoi(v[9]), hi = atoi(v[10]);
    mt19937 g(seed); auto rnd = [&](int n) { return (int)(g() % n); }; auto U = [&]() { return g() / 4294967296.0; }; auto t0 = chrono::steady_clock::now(); double best = -1e9;
    // tidiness: few things, fences in runs, rocks apart, gates set in a fence
    auto mess = [&](const Map &m) { double p = 0; auto at = [&](int x, int y) { return x < 0 || y < 0 || x >= W || y >= H ? '#' : m.t[y*W+x]; }; auto F = [&](char c) { return c == 'o' || (c >= '1' && c <= '4') || c == '#'; };
        for (int y = 1; y < H; y++) for (int x = 0; x < W; x++) { char c = at(x, y); int h = F(at(x-1, y)) + F(at(x+1, y)), v = F(at(x, y-1)) + F(at(x, y+1));
            if (c == 'o') { p += 1.1; if (h == 0 && v == 0) p += 6; else if (h < 2 && v < 2) p += 1.2; if (h && v) p += 1.0; }
            if (c == '#') { p += 1.6; if (at(x+1, y) == '#' && at(x+1, y+1) == '#' && at(x, y+1) == '#') p += 2; }
            if (c >= '1' && c <= '4' && h < 2 && v < 2) p += 12; if (strchr("BNESW", c) && (F(at(x-1, y)) + F(at(x+1, y)) + F(at(x, y-1)) > 1)) p += 3;
            if (c == '|' || c == '-') p += 0; }
        return p; };
    auto score = [&](Map &m, Res &r) { if (!m.parse() || (int)m.turb.size() != nt || (int)m.cart.size() != nc) return -1e9; for (auto &k : m.cart) if (k.n < 3 || k.n > 7) return -1e9;
        int sol = 0, gates = 0, bx = 0; for (char ch : m.t) sol += ch == '#', gates += ch >= '1' && ch <= '4', bx += ch == 'B'; if (bx != nb) return -1e9;
        for (int i = 0; i < W * H; i++) if (m.t[i] == 'B') { for (int d = 0; d < 4; d++) { int x = i % W + DX[d], y = i / W + DY[d]; if (x < 0 || y < 0 || x >= W || y >= H) continue; if (m.t[y*W+x] >= '1' && m.t[y*W+x] <= '4') return -1e9; } }
        r = solve(m, true); if (r.press < 0) return -5000.0 + r.states; double s = 12.0 * min(r.press, hi) + min(r.gusts, 12) * 2 + min(r.steps, 70) * .25 - 60.0 * (r.trapped > 0) - r.trapped * .05 - sol * .5 - max(0, r.press - hi) * 20;
        s -= mess(m); s += 10.0 * __builtin_popcount(r.box) + 12.0 * __builtin_popcount(r.gate); return s; };
    auto secsNow = [&]() { return chrono::duration<double>(chrono::steady_clock::now() - t0).count(); };
    while (secsNow() < secs) {
        Map m; m.W = W; m.H = H; m.w0 = rnd(4); m.t = string(W * H, '.'); m.t[(H - 1) * W + W / 2] = 's'; m.t[W / 2] = 'g'; for (int x = 0; x < W; x++) if (x != W / 2) m.t[x] = '#'; m.t[W + W / 2] = '1' + rnd(nt); // the last gate stands before the goal
        auto put = [&](char ch) { int i; do i = W + rnd(W * (H - 1)); while (m.t[i] != '.'); m.t[i] = ch; };
        for (int i = 0; i < nb; i++) put('B'); for (int i = 0; i < nt; i++) put("NESW"[rnd(4)]); for (int i = 0; i < W * H / 7; i++) put(rnd(5) ? '#' : 'o'); 
        // fence lines with gates split the hill
        for (int k = 0; k < nt; k++) { int y = 3 + k * (H - 4) / nt + rnd(2); for (int x = 0; x < W; x++) if (m.t[y*W+x] == '.') m.t[y*W+x] = 'o'; int x = rnd(W); if (strchr("o#", m.t[y*W+x])) m.t[y*W+x] = '1' + k; }
        for (int i = 0; i < nc; i++) { bool vert = rnd(2); int n = 3 + rnd(4), x = rnd(W - (vert ? 0 : n)), y = 2 + rnd(H - 3 - (vert ? n : 0)); if (y + (vert ? n : 1) >= H) continue; for (int k = 0; k < n; k++) { int q = (y + (vert ? k : 0)) * W + x + (vert ? 0 : k); if (m.t[q] != 's') m.t[q] = vert ? '|' : '-'; } }
        Res r; double cur = score(m, r); double T = 25; 
        for (int it = 0; it < 9000 && secsNow() < secs; it++, T *= .9994) { Map n = m; int kind = rnd(10); auto cell = [&]() { int i; do i = W + rnd(W * (H - 1)); while (n.t[i] == 's' || i == W + W / 2); return i; };
            if (kind < 4) { int a = cell(), b = cell(); swap(n.t[a], n.t[b]); } else if (kind < 8) { int a = cell(); if (strchr(".#o", n.t[a])) n.t[a] = ".#.o.#"[rnd(6)]; } else if (kind == 8) { for (char &ch : n.t) if (strchr("NESW", ch) && rnd(nt) == 0) ch = "NESW"[rnd(4)]; } else n.w0 = rnd(4);
            Res q; double s = score(n, q); if (s >= cur || U() < exp((s - cur) / T)) { m = n; cur = s; r = q;
                if (s > best && q.press >= lo && q.press <= hi && !q.trapped && __builtin_popcount(q.box) == nb && __builtin_popcount(q.gate) == nt) { best = s; show(n, q); } } }
    }
}
