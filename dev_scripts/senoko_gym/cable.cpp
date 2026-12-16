// Option B, "Laying the line": solver and layout search. clang++ -O2 -std=c++17 -o cable cable.cpp
// The walkways are a lattice: nodes two cells apart, joined by edges one cell long. A hall is:
//   reels    a turbine's cable starts at a node, and is `len` cells long
//   sockets  floor hatches on nodes
//   gates    on edges: open while every socket in `need` is live, or while a cable lies through them
// You carry one plug. Every cell you leave is covered by cable, you can't step on a cable, and walking back reels it in.
// A socket node stays walkable with a cable plugged into it, but no other cable can go over it.
//   cable solve <file>            shortest solution (fewest plug-ins, then fewest steps), states, trapped states
//   cable search W H reels sockets seed seconds minPlugs     prints layouts, best last
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <algorithm>
#include <random>
#include <chrono>
#include <functional>
using namespace std;
typedef unsigned long long u64;
typedef unsigned char u8;
struct Edge { int a, b; unsigned need; };                 // need: socket mask, 0 = always open
struct Hall {
    int W, H, start, goal;
    vector<Edge> e; vector<vector<pair<int,int>>> adj;    // node -> (node, edge)
    vector<int> reel, len, sock;
    void index() { adj.assign(W * H, {}); for (int i = 0; i < (int)e.size(); i++) { adj[e[i].a].push_back({e[i].b, i}); adj[e[i].b].push_back({e[i].a, i}); } }
};
struct State {                                            // per reel: node path (empty = reeled in), always ending on a socket
    vector<string> p; u8 at;                              // at: the player's region, as its lowest node
    string key() const { string s(1, (char)at); for (auto &q : p) { s += (char)(q.size() + 100); s += q; } return s; }
};
struct Solver {
    const Hall &h; size_t cap; vector<State> st; vector<int> dep, par; vector<string> how; unordered_map<string,int> id; vector<vector<int>> back; vector<int> goals;
    size_t overflow = 0;
    Solver(const Hall &h, size_t cap) : h(h), cap(cap) {}
    u64 nodes, edges; unsigned live;
    void occ(const State &s, int skip) {
        nodes = edges = 0; live = 0;
        for (int r = 0; r < (int)s.p.size(); r++) if (r != skip && s.p[r].size()) {
            auto &q = s.p[r];
            for (size_t i = 0; i < q.size(); i++) { nodes |= 1ull << q[i]; if (i) edges |= 1ull << eid(q[i-1], q[i]); }
            for (int k = 0; k < (int)h.sock.size(); k++) if (h.sock[k] == q.back()) live |= 1u << k;
        }
    }
    int eid(int a, int b) { for (auto &x : h.adj[a]) if (x.first == b) return x.second; return -1; }
    bool open(int i) { return (h.e[i].need & ~live) == 0; }
    u64 region(int from) {                                // where you can walk with empty hands
        u64 seen = 1ull << from; vector<int> q{from};
        while (q.size()) { int n = q.back(); q.pop_back();
            for (auto &x : h.adj[n]) { int m = x.first;
                if (seen >> m & 1 || edges >> x.second & 1 || !open(x.second)) continue;
                if (nodes >> m & 1) { bool end = false; for (int k = 0; k < (int)h.sock.size(); k++) if (h.sock[k] == m && live >> k & 1) end = true; if (!end) continue; }
                seen |= 1ull << m; q.push_back(m); } }
        return seen;
    }
    void add(const State &s, int from, const string &w) {
        auto k = s.key(); auto f = id.find(k); int i;
        if (f == id.end()) { i = st.size(); if (st.size() >= cap) { overflow++; return; } id[k] = i; st.push_back(s); dep.push_back(from < 0 ? 0 : dep[from] + 1); par.push_back(from); how.push_back(w); back.push_back({}); } else i = f->second;
        if (from >= 0) back[i].push_back(from);
    }
    // everything you can do with reel r's plug in hand, starting from its present path
    void carry(const State &s, int i, int r) {
        State t = s; string cur = s.p[r]; occ(s, r); u64 on = nodes, oe = edges; unsigned lv = live;
        if (cur.empty()) cur = string(1, (char)h.reel[r]);
        auto land = [&](const string &path) {             // plug in here if it is a free socket
            for (int k = 0; k < (int)h.sock.size(); k++) if (h.sock[k] == path.back() && path.size() > 1) {
                t.p[r] = path; occ(t, -1); u64 g = region(path.back()); t.at = __builtin_ctzll(g); add(t, i, string("plug ") + char('0'+r) + char('A'+k)); nodes = on; edges = oe; live = lv; } };
        int maxn = h.len[r] / 2;
        function<void(string&, u64, const string*)> grow = [&](string &p, u64 mine, const string *skip) {
            if ((int)p.size() - 1 >= maxn) return;
            for (auto &x : h.adj[p.back()]) { int m = x.first;
                if ((mine | on) >> m & 1 || oe >> x.second & 1 || !(open(x.second))) continue;
                if (skip && p.size() < skip->size() && (*skip)[p.size()] == m) continue;       // that is where we reeled in from
                p.push_back((char)m); land(p); grow(p, mine | 1ull << m, nullptr); p.pop_back(); } };
        for (int n = cur.size(); n >= 1; n--) { string p = cur.substr(0, n); u64 mine = 0; for (char c : p) mine |= 1ull << c;
            if (n < (int)cur.size()) land(p); grow(p, mine, n < (int)cur.size() ? &cur : nullptr); }
        if (s.p[r].size()) { t.p[r].clear(); occ(t, -1); u64 g = region(h.reel[r]); t.at = __builtin_ctzll(g); add(t, i, string("reel in ") + char('0'+r)); }
    }
    int best = -1; size_t trapped = 0;
    void run(bool stopAtGoal) {
        State s; s.p.resize(h.reel.size()); occ(s, -1); s.at = __builtin_ctzll(region(h.start)); add(s, -1, "");
        for (int i = 0; i < (int)st.size(); i++) { State c = st[i]; occ(c, -1); u64 g = region(c.at); unsigned lv = live; u64 on = nodes;
            if (g >> h.goal & 1) { if (best < 0) best = i; goals.push_back(i); if (stopAtGoal) return; }
            for (int r = 0; r < (int)h.reel.size(); r++) {
                if (c.p[r].empty()) { if (g >> h.reel[r] & 1 && !(on >> h.reel[r] & 1)) carry(c, i, r); }
                else if (g >> (int)c.p[r].back() & 1) carry(c, i, r); }
            (void)lv; }
        if (stopAtGoal || overflow) return;
        vector<char> ok(st.size()); vector<int> q = goals; for (int x : q) ok[x] = 1;
        while (q.size()) { int x = q.back(); q.pop_back(); for (int y : back[x]) if (!ok[y]) ok[y] = 1, q.push_back(y); }
        trapped = count(ok.begin(), ok.end(), 0);
    }
};
void dump(const Hall &h, FILE *f) {
    fprintf(f, "size %d %d start %d goal %d\n", h.W, h.H, h.start, h.goal);
    for (size_t i = 0; i < h.reel.size(); i++) fprintf(f, "reel %d %d\n", h.reel[i], h.len[i]);
    for (int s : h.sock) fprintf(f, "sock %d\n", s);
    for (auto &e : h.e) fprintf(f, "edge %d %d %u\n", e.a, e.b, e.need);
}
Hall load(const char *fn) {
    Hall h; FILE *f = fopen(fn, "r"); char b[200]; 
    while (fgets(b, 200, f)) { int x, y; unsigned n;
        sscanf(b, "size %d %d start %d goal %d", &h.W, &h.H, &h.start, &h.goal);
        if (sscanf(b, "reel %d %d", &x, &y) == 2) h.reel.push_back(x), h.len.push_back(y);
        if (sscanf(b, "sock %d", &x) == 1) h.sock.push_back(x);
        if (sscanf(b, "edge %d %d %u", &x, &y, &n) == 3) h.e.push_back({x, y, n}); }
    fclose(f); h.index(); return h;
}
void report(const Hall &h, Solver &s, FILE *f) {
    vector<int> seq; for (int i = s.best; i >= 0; i = s.par[i]) seq.push_back(i); reverse(seq.begin(), seq.end());
    for (int i : seq) { fprintf(f, "# %s:", s.how[i].c_str()); for (auto &p : s.st[i].p) { fprintf(f, " ["); for (char c : p) fprintf(f, "%d ", c); fprintf(f, "]"); } fprintf(f, "\n"); }
}
int main(int c, char **v) {
    if (c > 2 && !strcmp(v[1], "solve")) { Hall h = load(v[2]); Solver s(h, 20000000); s.run(false);
        if (s.best < 0) { printf("no solution, %zu states\n", s.st.size()); return 1; }
        printf("moves %d states %zu trapped %zu overflow %zu goals %zu\n", s.dep[s.best], s.st.size(), s.trapped, s.overflow, s.goals.size()); report(h, s, stdout); return 0; }
    // search W H reels sockets seed seconds lo hi final: row 0 holds only the goal, behind a blast door that needs `final` sockets.
    // Turbines stand in the sea beside the first and last columns, so reels are there.
    int W = atoi(v[2]), H = atoi(v[3]), R = atoi(v[4]), K = atoi(v[5]), seed = atoi(v[6]), secs = atoi(v[7]), lo = atoi(v[8]), hi = atoi(v[9]), fin = atoi(v[10]);
    mt19937 g(seed); auto rnd = [&](int n) { return (int)(g() % n); }; auto t0 = chrono::steady_clock::now(); double best = 0;
    while (chrono::duration<double>(chrono::steady_clock::now() - t0).count() < secs) {
        Hall h; h.W = W; h.H = H; int N = W * H; h.start = (H - 1) * W + W / 2; h.goal = W / 2;
        vector<Edge> all; for (int y = 1; y < H; y++) for (int x = 0; x < W; x++) { if (x + 1 < W) all.push_back({y*W+x, y*W+x+1, 0}); if (y + 1 < H) all.push_back({y*W+x, y*W+x+W, 0}); }
        shuffle(all.begin(), all.end(), g); vector<int> root(N); for (int i = 0; i < N; i++) root[i] = i; function<int(int)> fd = [&](int a) { return root[a] == a ? a : root[a] = fd(root[a]); };
        vector<Edge> rest; for (auto &e : all) if (fd(e.a) != fd(e.b)) root[fd(e.a)] = fd(e.b), h.e.push_back(e); else rest.push_back(e);
        int extra = 2 + rnd(R > 2 ? 4 : max(1, (int)rest.size() - 2)); for (int i = 0; i < extra && i < (int)rest.size(); i++) h.e.push_back(rest[i]);
        vector<char> used(N); used[h.start] = used[h.goal] = used[h.goal + W] = 1; bool bad = false;
        for (int i = 0; i < R; i++) { int t, n = 0; do t = (1 + rnd(H - 1)) * W + (rnd(2) ? W - 1 : 0); while ((used[t] || (t >= W && used[t - W] && t - W != h.goal) || (t + W < N && used[t + W] && t + W != h.start)) && ++n < 60); if (n >= 60) bad = true; used[t] = 1; h.reel.push_back(t); h.len.push_back(2 * (3 + rnd(W + H - 4))); }
        if (bad) continue;
        for (int i = 0; i < K; i++) { int t; do t = W + rnd(N - W); while (used[t]); used[t] = 1; h.sock.push_back(t); }
        shuffle(h.e.begin(), h.e.end(), g);
        unsigned need = 1u << (K - 1); for (int i = 1; i < fin; i++) need |= 1u << (K - 1 - i);
        for (int k = 0; k < K; k++) if (fin < K ? k < K - fin : k < K - 1) h.e[k].need = 1u << k;                  // a gate for every other socket
        for (int i = K; i < (int)h.e.size(); i++) if (!h.e[i].need && rnd(12) == 0) h.e[i].need = 1u << rnd(K);   // and a few with two
        h.e.push_back({h.goal, h.goal + W, need}); h.index();
        Solver s(h, R > 2 ? 40000 : 60000); s.run(false); if (s.best < 0 || s.overflow || s.trapped) continue; int d = s.dep[s.best]; if (d < lo || d > hi) continue;
        unsigned us = 0, ur = 0; int held = 0;
        for (int i = s.best; i > 0; i = s.par[i]) { if (s.how[i][0] == 'p') us |= 1u << (s.how[i][6] - 'A'), ur |= 1u << (s.how[i][5] - '0');
            s.occ(s.st[i], -1); for (int e = 0; e < (int)h.e.size(); e++) if ((s.edges >> e & 1) && !s.open(e)) held++; }   // gates propped open by a cable
        if (us != (1u << K) - 1 || ur != (1u << R) - 1) continue;
        double sc = d * 10 + min(held, 3) * 6 + min(20.0, s.st.size() / 100.0) - 0.4 * (double)h.e.size();
        if (sc <= best) continue; best = sc;
        printf("== moves %d propped %d states %zu trapped 0\n", d, held, s.st.size()); dump(h, stdout); report(h, s, stdout); fflush(stdout);
    }
}
