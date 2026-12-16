// Solver for the Inka City Gym: breadth-first over every machine position, using the rules in include/inka_yard.h.
//   yard solve <world.txt>        shortest solution, number of reachable states, dead ends
//   yard check <world.txt>        the same, without the route
//   yard safe <world.txt>         can you ever be trapped? Everything you can still do once the way out is open, coming back in through
//                                 the far door, and Trainers who have walked up to you (see safe())
// World file: see read(). Terrain: . floor  1 2 3 deck of that height  # wall  _ pit  v w coolant pools
// ~ ice floor  A-D belt lines  T platform track  M crane mast
#include "../../include/inka_yard.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <array>
#include <unordered_map>
#include <algorithm>
using namespace std;

struct World : YWorld { YState init; int fw; int tx, ty; int face[8], sight[8]; };            // fw: width of one floor of a tower, used by the search

static bool readWorld(const char *path, World &w)
{
    FILE *f = fopen(path, "r");
    if (!f) return false;
    memset((void *)&w, 0, sizeof w);
    for (int &q : w.sight) q = 4;
    char key[16], buf[80];
    while (fscanf(f, "%15s", key) == 1) {
        string k = key; int a, b, c, d, e, g;
        if (k == "size") { if (fscanf(f, "%d %d", &w.w, &w.d) != 2) return false;
            for (int y = 0; y < w.d; y++) { if (fscanf(f, "%79s", buf) != 1) return false; memcpy(w.t[y], buf, w.w); } }
        else if (k == "lad") { if (fscanf(f, "%d %d %d", &a, &b, &c) != 3) return false; auto &l = w.lad[w.nLad++]; l.x = a; l.y = b; l.h = c; }
        else if (k == "cr") { if (fscanf(f, "%d %d %d %d", &a, &b, &c, &d) != 4) return false; auto &l = w.cr[w.nCr]; l.x = a; l.y = b; l.kind = c; l.n = d;   // mast x y, container kind, positions
            for (int q = 0; q < l.n; q++) { if (fscanf(f, "%d %d %d %d", &a, &b, &c, &d) != 4) return false; l.p[q] = {(u8y)a, (u8y)b, (u8y)c, (u8y)d}; }
            if (fscanf(f, "%d", &a) != 1) return false; w.init.pose[w.nCr++] = a; }                                // ... x y level direction, each; first position
        else if (k == "face") { if (fscanf(f, "%d %d", &a, &b) != 2) return false; w.face[a] = b; }
        else if (k == "link") { auto &l = w.li[w.nLi++]; if (fscanf(f, "%d %d %d %d %d %d", &a, &b, &c, &d, &e, &g) != 6) return false; l.x = a; l.y = b; l.h = c; l.tx = d; l.ty = e; l.th = g; }
        else if (k == "loose") { if (fscanf(f, "%d %d %d %d", &a, &b, &c, &d) != 4) return false; w.looseKind[w.nLo] = a; auto &l = w.init.loose[w.nLo++]; l.x = b; l.y = c; l.o = d; }
        else if (k == "pl") { if (fscanf(f, "%d %d %d %d %d", &a, &b, &c, &d, &e) != 5) return false; w.pl[w.nPl].h = a; w.pl[w.nPl].step = b; auto &l = w.init.pl[w.nPl++]; l.x = c; l.y = d; l.dir = e; }
        else if (k == "con") { if (fscanf(f, "%d %d %d %d %d", &a, &b, &c, &d, &e) != 5) return false; auto &l = w.con[w.nCon++]; l.x = a; l.y = b; l.h = c; l.kind = d; l.arg = e; }
        else if (k == "npc") { if (fscanf(f, "%d %d %d", &a, &b, &c) != 3) return false; auto &l = w.npc[w.nNpc++]; l.x = a; l.y = b; l.h = c; }
        else if (k == "sight") { if (fscanf(f, "%d %d", &a, &b) != 2) return false; w.sight[a] = b; }                     // how far a Trainer sees
        else if (k == "term") { if (fscanf(f, "%d %d", &a, &b) != 2) return false; auto &l = w.npc[w.nNpc++]; l.x = w.tx = a; l.y = w.ty = b; l.h = 0; }   // the terminal by the way in; last, after the people
        else if (k == "belt") { if (fscanf(f, "%d %d", &a, &b) != 2) return false; w.beltDir[a] = b; }
        else if (k == "start") { if (fscanf(f, "%d %d %d", &a, &b, &c) != 3) return false; w.sx = a; w.sy = b; w.sh = c; }
        else if (k == "goal") { if (fscanf(f, "%d %d %d", &a, &b, &c) != 3) return false; w.gx = a; w.gy = b; w.gh = c; }
        (void)g;
    }
    fclose(f);
    return true;
}

struct Key { YState s; YNode n; bool operator==(const Key &o) const { return !memcmp(this, &o, sizeof *this); } };
struct KeyHash { size_t operator()(const Key &k) const { const u8y *p = (const u8y *)&k; size_t h = 1469598103934665603ull; for (size_t i = 0; i < sizeof k; i++) h = (h ^ p[i]) * 1099511628211ull; return h; } };

struct Flood {                                              // everywhere the player can walk without touching a machine
    u8y seen[YLV][YMY][YMX]; vector<YNode> order; vector<int> from; vector<char> dir; vector<array<int,2>> board; vector<YNode> boardAt; bool trap;
    void run(const YWorld &w, const YState &s, const YGrid &g, YNode n)
    {
        memset(seen, 0, sizeof seen); order.clear(); from.clear(); dir.clear(); board.clear(); boardAt.clear(); trap = false;
        order.push_back(n); from.push_back(-1); dir.push_back(0); seen[n.h][n.y][n.x] = 1;
        for (size_t i = 0; i < order.size(); i++)
            for (int d = 0; d < 4; d++) {
                YNode m = order[i]; int r = YStep(&w, &s, &g, &m, d);
                if (r < 0) { trap = true; continue; }
                if (!r) continue;
                if (r == 2) {                               // onto a platform: it sets off if its way is clear
                    int p = YSurface(&w, &s, &g, m.x, m.y, m.h) - 4;
                    YState t = s; YPlatRun(&w, &t, p);
                    if (memcmp(&t, &s, sizeof t)) { board.push_back({(int)i, d}); boardAt.push_back(m); continue; }
                }
                if (!seen[m.h][m.y][m.x]) { seen[m.h][m.y][m.x] = 1; order.push_back(m); from.push_back(i); dir.push_back(d); }
            }
    }
    int depth(int i) { int n = 0; while (from[i] >= 0) { n++; i = from[i]; } return n; }
    string cells(int i) { string p; while (i >= 0) { p = to_string(order[i].x) + "," + to_string(order[i].y) + "," + to_string(order[i].h) + " " + p; i = from[i]; } return "|" + p; }
    string path(int i) { string p; while (from[i] >= 0) { p += "NESW"[(int)dir[i]]; i = from[i]; } reverse(p.begin(), p.end()); return p; }
};

struct Result { int states = 0, ops = -1, presses = 0, stuck = 0, rides = 0, belts = 0, kinds = 0, used = 0, visits = 0, near = 199, seen = 0, walk = 0, treks = 0, heights = 0; bool trap = false, capped = false; vector<string> route; vector<YNode> cells; vector<Key> snaps; };

static Result solve(const World &w0, int cap, bool dead, bool route)
{
    World w = w0; YGrid fixed; w.fixed = 0; YFixed(&w, &fixed); w.fixed = &fixed;
    Result R; unordered_map<Key, int, KeyHash> id; vector<Key> st; vector<int> prev, dist; vector<string> how; vector<short> act; vector<int> len; vector<vector<int>> rev; vector<char> goal;
    static thread_local Flood F; YGrid g; u8y all[YLV][YMY][YMX] = {};
    auto add = [&](const YState &s, YNode n, int from, const string &h, int a, int l = 0) {
        Key k; memset((void *)&k, 0, sizeof k); k.s = s; k.n = n;
        auto it = id.find(k);
        if (it == id.end()) { int i = st.size(); id.emplace(k, i); st.push_back(k); prev.push_back(from); dist.push_back(from < 0 ? 0 : dist[from] + 1); if (route) how.push_back(h); act.push_back(a); len.push_back(l); rev.push_back({}); goal.push_back(0); if (from >= 0) rev[i].push_back(from); return; }
        if (from >= 0) rev[it->second].push_back(from);
    };
    add(w.init, YNode{w.sx, w.sy, w.sh}, -1, "", -1);
    int end = -1;
    for (size_t i = 0; i < st.size(); i++) {
        if ((int)st.size() > cap) { R.capped = true; break; }
        Key k = st[i];
        YBuild(&w, &k.s, &g); F.run(w, k.s, g, k.n);
        if (F.trap) R.trap = true;
        for (auto &o : F.order) {
            int q = abs(o.x - w.gx) + abs(o.y - w.gy) + 6 * abs(o.h - w.gh);
            if (w.fw && o.x / w.fw != w.gx / w.fw) {        // still below: how far to a door that leads up
                q = 30; for (int j = 0; j < w.nLi; j++) if (w.li[j].tx > w.li[j].x && w.li[j].x / w.fw == o.x / w.fw) q = min(q, abs(o.x - w.li[j].x) + abs(o.y - w.li[j].y) + 6 * abs(o.h - w.li[j].h));
                q += 40 * (w.gx / w.fw - o.x / w.fw);
            }
            if (q < R.near) R.near = q; if (!all[o.h][o.y][o.x]) { all[o.h][o.y][o.x] = 1; R.seen++; } }
        vector<YNode> order = F.order; vector<YNode> bat = F.boardAt; auto bo = F.board;
        if (F.seen[w.gh][w.gy][w.gx]) { goal[i] = 1; if (end < 0) { end = i; if (route) { for (size_t q = 0; q < order.size(); q++) if (order[q].x == w.gx && order[q].y == w.gy && order[q].h == w.gh) R.route.push_back("walk " + F.path(q) + " -> out" + F.cells(q)); } } if (!dead) break; continue; }
        for (size_t b = 0; b < bat.size(); b++) {
            int p = YSurface(&w, &k.s, &g, bat[b].x, bat[b].y, bat[b].h) - 4; YState t = k.s; YPlatRun(&w, &t, p);
            YNode n = {t.pl[p].x, t.pl[p].y, w.pl[p].h};
            add(t, n, i, route ? "walk " + F.path(bo[b][0]) + "NESW"[bo[b][1]] + ", ride platform " + to_string(p + 1) + F.cells(bo[b][0]) + to_string(bat[b].x) + "," + to_string(bat[b].y) + "," + to_string(bat[b].h) : "", 1000 + p, F.depth(bo[b][0]) + 1);
        }
        for (int c = 0; c < w.nCon; c++) {
            YNode n = {w.con[c].x, (u8y)(w.con[c].y + 1), w.con[c].h};
            if (!F.seen[n.h][n.y][n.x]) continue;
            YState t = k.s; if (!YPress(&w, &t, c, n)) continue;
            YNode m = n; int p = YSurface(&w, &t, &g, n.x, n.y, n.h) - 4;
            if (p >= 0) { YPlatRun(&w, &t, p); m.x = t.pl[p].x; m.y = t.pl[p].y; }
            string h; if (route) { int q = 0; while (!(order[q].x == n.x && order[q].y == n.y && order[q].h == n.h)) q++; string pp = F.path(q); h = (pp.empty() ? "" : "walk " + pp + ", ") + "press " + to_string(c + 1) + F.cells(q); }
            int at = 0; while (!(order[at].x == n.x && order[at].y == n.y && order[at].h == n.h)) at++;
            add(t, m, i, h, c, F.depth(at));
        }
    }
    R.states = st.size();
    if (route) for (u8y h = 0; h < YLV; h++) for (u8y y = 0; y < w.d; y++) for (u8y x = 0; x < w.w; x++) if (all[h][y][x]) R.cells.push_back({x, y, h});
    if (end >= 0) {
        R.ops = dist[end]; vector<string> r; vector<Key> sn; int cons = 0, last = -1, gap = 0;
        for (int i = end; i >= 0; i = prev[i]) {
            if (prev[i] >= 0 && route) r.push_back(how[i]);
            sn.push_back(st[i]); R.walk += len[i];
            if (act[i] >= 1000) { R.rides++; R.kinds |= 4; } else if (act[i] >= 0) { cons |= 1 << act[i]; R.kinds |= w.con[act[i]].kind == CON_BELT ? 1 : w.con[act[i]].kind == CON_CRANE ? 2 : 8; R.belts += w.con[act[i]].kind == CON_BELT; R.presses++; }
            if (act[i] >= 0) { if (act[i] != last) R.visits++; if (last >= 0 && act[i] != last && gap >= 5) R.treks++; last = act[i]; gap = len[i]; if (act[i] < 1000) R.heights |= 1 << w.con[act[i]].h; }
        }
        for (int c = 0; c < w.nCon; c++) R.used += cons >> c & 1;
        reverse(r.begin(), r.end()); reverse(sn.begin(), sn.end());
        for (auto &x : R.route) r.push_back(x);
        R.route = r; R.snaps = sn;
        if (dead && !R.capped) {
            vector<int> q; vector<char> ok(st.size(), 0);
            for (size_t i = 0; i < st.size(); i++) if (goal[i]) { ok[i] = 1; q.push_back(i); }
            for (size_t i = 0; i < q.size(); i++) for (int p : rev[q[i]]) if (!ok[p]) { ok[p] = 1; q.push_back(p); }
            R.stuck = st.size() - q.size();
        }
    }
    return R;
}

// ---------------------------------------------------------------- can the player ever be trapped?
// Follows every press from the seeds, also after the way out is open. A place is good if the far door or the terminal can be reached from it.
struct Tally { int worlds = 0, states = 0, noGoal = 0, trapped = 0; };
static void walkAll(const World &w0, const vector<Key> &seeds, int moved, Tally &T)
{
    World w = w0; YGrid fixed; w.fixed = 0; YFixed(&w, &fixed); w.fixed = &fixed;
    unordered_map<Key, int, KeyHash> id; vector<Key> st; vector<vector<int>> rev; vector<char> goal, term; YGrid g; Flood F;
    auto add = [&](const YState &s, YNode n, int from) {
        Key k; memset((void *)&k, 0, sizeof k); k.s = s; k.n = n;
        auto it = id.emplace(k, (int)st.size());
        if (it.second) { st.push_back(k); rev.push_back({}); goal.push_back(0); term.push_back(0); }
        if (from >= 0) rev[it.first->second].push_back(from);
    };
    for (auto &k : seeds) add(k.s, k.n, -1);
    // what each Trainer still at their post would see, and where that leaves them standing
    vector<array<int,3>> sight; vector<vector<Key>> caught;
    for (int i = 0; i + 1 < w.nNpc; i++) {
        if (moved >> i & 1 || (w.npc[i].x == w.gx && w.npc[i].y + 1 == w.gy && w.npc[i].h == w.gh)) continue;         // the Leader waits
        for (int k = 1; k <= w.sight[i]; k++) {
            int x = w.npc[i].x + YDX[w.face[i]] * k, y = w.npc[i].y + YDY[w.face[i]] * k;
            if (w.t[y][x] != w.t[w.npc[i].y][w.npc[i].x] || fixed.v[w.npc[i].h][y][x]) break;
            sight.push_back({i, k, 0}); caught.push_back({});
        }
    }
    for (size_t i = 0; i < st.size(); i++) {
        Key k = st[i]; YBuild(&w, &k.s, &g); F.run(w, k.s, g, k.n);
        goal[i] = F.seen[w.gh][w.gy][w.gx]; term[i] = F.seen[0][w.ty + 1][w.tx];
        for (size_t q = 0; q < sight.size(); q++) {
            auto &p = w.npc[sight[q][0]]; int d = w.face[sight[q][0]];
            YNode n = {(u8y)(p.x + YDX[d] * sight[q][1]), (u8y)(p.y + YDY[d] * sight[q][1]), p.h};
            if (F.seen[n.h][n.y][n.x]) { Key c; memset((void *)&c, 0, sizeof c); c.s = k.s; c.n = n; caught[q].push_back(c); }
        }
        auto bat = F.boardAt;
        for (auto &b : bat) { int p = YSurface(&w, &k.s, &g, b.x, b.y, b.h) - 4; YState t = k.s; YPlatRun(&w, &t, p); add(t, YNode{t.pl[p].x, t.pl[p].y, w.pl[p].h}, i); }
        for (int c = 0; c < w.nCon; c++) {
            YNode n = {w.con[c].x, (u8y)(w.con[c].y + 1), w.con[c].h};
            if (!F.seen[n.h][n.y][n.x]) continue;
            YState t = k.s; if (!YPress(&w, &t, c, n)) continue;
            YNode m = n; int p = YSurface(&w, &t, &g, n.x, n.y, n.h) - 4;
            if (p >= 0) { YPlatRun(&w, &t, p); m.x = t.pl[p].x; m.y = t.pl[p].y; }
            add(t, m, i);
        }
    }
    auto lost = [&](bool withTerm) {
        vector<int> q; vector<char> ok(st.size(), 0);
        for (size_t i = 0; i < st.size(); i++) if (goal[i] || (withTerm && term[i])) { ok[i] = 1; q.push_back(i); }
        for (size_t i = 0; i < q.size(); i++) for (int p : rev[q[i]]) if (!ok[p]) { ok[p] = 1; q.push_back(p); }
        return (int)(st.size() - q.size());
    };
    T.worlds++; T.states += st.size(); T.noGoal += lost(false); T.trapped += lost(true);
    for (size_t q = 0; q < sight.size(); q++) if (caught[q].size()) {
        World v = w0; int i = sight[q][0], d = w.face[i], k = sight[q][1] - 1;
        v.npc[i].x += YDX[d] * k; v.npc[i].y += YDY[d] * k;
        walkAll(v, caught[q], moved | 1 << i, T);
    }
}

static void safe(const World &w)
{
    Key a, b; memset((void *)&a, 0, sizeof a); a.s = w.init; a.n = {w.sx, w.sy, w.sh}; b = a; b.n = {w.gx, w.gy, w.gh};
    Tally T, B, C; walkAll(w, {a}, 255, T); walkAll(w, {b}, 255, B); walkAll(w, {a, b}, 0, C);
    printf("from the way in:     %6d positions, %d can't reach the far door, %d trapped\n", T.states, T.noGoal, T.trapped);
    printf("from the far door:   %6d positions, %d can't reach the far door, %d trapped\n", B.states, B.noGoal, B.trapped);
    printf("Trainers who walked: %6d positions over %d arrangements, %d can't reach the far door, %d trapped\n", C.states, C.worlds, C.noGoal, C.trapped);
}

#ifndef YARD_NO_MAIN
int main(int argc, char **argv)
{
    World w;
    if (argc < 3 || !readWorld(argv[2], w)) { puts("usage: yard solve|check|safe|json world.txt"); return 1; }
    if (string(argv[1]) == "safe") { safe(w); return 0; }
    Result r = solve(w, argc > 3 ? atoi(argv[3]) : 6000000, true, true);
    if (string(argv[1]) == "json") {                        // every step with the machines' positions, for the renderer
        printf("{\"presses\":%d,\"walks\":%d,\"walk\":%d,\"used\":%d,\"rides\":%d,\"ops\":%d,\"states\":%d,\"stuck\":%d,\"capped\":%d,\"steps\":[", r.presses, r.treks, r.walk, r.used, r.rides, r.ops, r.states, r.stuck, r.capped);
        for (size_t i = 0; i < r.snaps.size(); i++) {
            auto &k = r.snaps[i]; printf("%s{\"how\":\"%s\",\"at\":[%d,%d,%d],\"belts\":%d,\"pose\":[", i ? "," : "", i ? r.route[i - 1].c_str() : "", k.n.x, k.n.y, k.n.h, k.s.belts);
            for (int c = 0; c < w.nCr; c++) printf("%s%d", c ? "," : "", k.s.pose[c]);
            printf("],\"loose\":["); for (int c = 0; c < w.nLo; c++) printf("%s[%d,%d,%d]", c ? "," : "", k.s.loose[c].x, k.s.loose[c].y, k.s.loose[c].o);
            printf("],\"pl\":["); for (int c = 0; c < w.nPl; c++) printf("%s[%d,%d,%d]", c ? "," : "", k.s.pl[c].x, k.s.pl[c].y, k.s.pl[c].dir);
            printf("]}");
        }
        printf("],\"cells\":["); for (size_t i = 0; i < r.cells.size(); i++) printf("%s[%d,%d,%d]", i ? "," : "", r.cells[i].x, r.cells[i].y, r.cells[i].h);
        printf("],\"end\":\"%s\"}\n", r.route.empty() ? "" : r.route.back().c_str());
        return 0;
    }
    printf("presses %d at %d of %d controls in %d visits (%d real walks), platform rides %d, walk %d; states %d%s, dead ends %d%s\n", r.presses, r.used, w.nCon, r.visits - r.rides, r.treks, r.rides, r.walk, r.states, r.capped ? " (stopped early)" : "", r.stuck, r.trap ? ", BELT LOOP" : "");
    if (string(argv[1]) == "solve") for (auto &s : r.route) puts(("  " + s.substr(0, s.find('|'))).c_str());
}
#endif
