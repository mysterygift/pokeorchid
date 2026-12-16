// Layout search for Inka Gym halls: hill-climbs over yards of 3x3 bays with 1-cell seams, scored by yard.cpp's solver.
//   search <preset> <seconds> <seed> <outfile> [roughness weight]
#define YARD_NO_MAIN
#include <array>
#include "yard.cpp"
#include <random>
#include <thread>
#include <mutex>
#include <chrono>
#include <cmath>
typedef mt19937 Rng;
static int ri(Rng &r, int a, int b) { return a + r() % (b - a + 1); }

enum { BX = 13, BY = 6 };
struct Gen {
    int nx, ny, nf;                                         // bays per floor, floors (side by side)
    char bay[BX][BY], vs[BX + 1][BY], hs[BX][BY + 1];       // vs[i][j]: seam left of bay i; hs[i][j]: seam above bay j
    struct C { int i, j, kind, n, at; struct { int f, hd, l, o; } p[YPO]; } cr[YCR]; int nCr;
    struct L { int x, y; } la[14]; int nLa;
    struct K { int x, y, kind, arg; } co[YCO]; int nCo;
    struct Be { int i, j, hor, dir, load, end; } be[2]; int nBe;
    struct P { int i, j, n, hor, cross, h, dir, at; } pl[YPL]; int nPl;
    struct D { int f, a, b; } dr[4]; int nDr;               // doors: bay a of floor f to bay b of floor f + 1
    int sx, gx, gh;
};
static double ROUGH = 0.25;
struct Preset { int nx, ny, nf, nCr, kinds[6], nBe, nPl, gh, cap, dr, want; };
static const Preset PRE[] = {
    {3, 4, 1, 2, {BOX_LONG, BOX_REEFER}, 1, 0, 1, 20000, 0, 6},                                    // 0: hall 1, belt, ice and two cranes
    {4, 4, 1, 2, {BOX_LONG, BOX_STEP}, 0, 2, 2, 40000, 0, 9},                                      // 1: hall 2, platforms
    {4, 4, 1, 3, {BOX_LONG, BOX_STEP, BOX_REEFER}, 0, 0, 3, 60000, 0, 10},                // 2: hall 3, three cranes
    {4, 5, 1, 4, {BOX_LONG, BOX_STEP, BOX_REEFER, BOX_LONG}, 1, 1, 3, 60000, 0, 16},               // 3: the yard
    {3, 4, 3, 4, {BOX_LONG, BOX_STEP, BOX_REEFER, BOX_LONG}, 1, 1, 2, 60000, 2, 20},               // 4: the cold shaft, three floors
};

static int hOf(char c) { return c >= '1' && c <= '3' ? c - '0' : 0; }
static char rndBay(Rng &r) { return ".....___v11122233"[ri(r, 0, 16)]; }
static char rndSeam(Rng &r) { return "...__11112222333#"[ri(r, 0, 15)]; }

static void build(const Gen &g, World &w)
{
    int X = g.nx * g.nf;
    memset((void *)&w, 0, sizeof w); w.w = 4 * X + 1; w.d = 4 * g.ny + 1; w.fw = g.nf > 1 ? 4 * g.nx : 0;
    for (int y = 0; y < w.d; y++) for (int x = 0; x < w.w; x++) {
        char c; bool vx = x % 4 == 0, hy = y % 4 == 0;
        if (y == w.d - 1) c = '=';
        else if (y == 0 || x % (4 * g.nx) == 0) c = '#';
        else if (vx && hy) {
            char n[4] = {g.vs[x / 4][y / 4 - 1], g.vs[x / 4][y / 4], g.hs[x / 4 - 1][y / 4], g.hs[x / 4][y / 4]}; c = '_';
            for (char a : "123") if (a) { int k = 0; for (char b : n) k += a == b; if (k >= 2) c = a; }
            { int k = 0; for (char b : n) k += b == '#'; if (k >= 2) c = '#'; }
            { int k = 0; for (char b : n) k += b == '.'; if (k >= 3) c = '.'; }
        } else if (vx) c = g.vs[x / 4][y / 4]; else if (hy) c = g.hs[x / 4][y / 4]; else c = g.bay[x / 4][y / 4];
        w.t[y][x] = c;
    }
    for (int i = 0; i < g.nCr; i++) {
        auto &c = w.cr[w.nCr]; auto &q = g.cr[i]; c.x = 4 * q.i + 2; c.y = 4 * q.j + 2; c.n = q.n; c.kind = q.kind;
        for (int k = 0; k < q.n; k++) c.p[k] = {(u8y)(4 * (q.i + YDX[q.p[k].hd] + q.p[k].f * g.nx) + 2), (u8y)(4 * (q.j + YDY[q.p[k].hd]) + 2), (u8y)q.p[k].l, (u8y)q.p[k].o};
        for (int f = 0; f < g.nf; f++) w.t[c.y][c.x + 4 * g.nx * f] = 'M';
        w.init.pose[w.nCr++] = q.at % q.n;
    }
    for (int i = 0; i < g.nBe; i++) {
        auto &b = g.be[i]; w.beltDir[i] = b.dir;
        for (int k = 1; k <= 7; k++) w.t[4 * b.j + (b.hor ? 2 : k)][4 * b.i + (b.hor ? k : 2)] = 'A' + i;
        if (b.load >= 0) { int e = b.end ? 6 : 2; w.looseKind[w.nLo] = b.load; w.init.loose[w.nLo++] = {(u8y)(4 * b.i + (b.hor ? e : 2)), (u8y)(4 * b.j + (b.hor ? 2 : e)), (u8y)!b.hor}; }
    }
    for (int i = 0; i < g.nPl; i++) {
        auto &p = g.pl[i]; w.pl[i].h = p.h; w.pl[i].step = p.cross ? 1 : 2; int n = 4 * p.n - 1;
        for (int k = 1; k <= n; k++) w.t[4 * p.j + (p.hor ? 2 : k)][4 * p.i + (p.hor ? k : 2)] = 'T';
        if (p.cross) for (int k = 1; k <= 3; k++) w.t[4 * p.j + (p.hor ? k : 2)][4 * p.i + (p.hor ? 2 : k)] = 'T';
        int k = p.at ? n : 1; w.init.pl[i].x = 4 * p.i + (p.hor ? k : 2); w.init.pl[i].y = 4 * p.j + (p.hor ? 2 : k); w.init.pl[i].dir = p.dir; w.nPl++;
    }
    for (int i = 0; i < g.nLa; i++) { int x = g.la[i].x, y = g.la[i].y; int a = YBase(w.t[y][x]), b = YBase(w.t[y + 1][x]); if (a == b + 1 && a <= 3 && w.t[y][x] != 'M' && (w.t[y + 1][x] == '.' || hOf(w.t[y + 1][x]))) w.lad[w.nLad++] = {(u8y)x, (u8y)y, (u8y)b}; }
    for (int i = 0; i < g.nCo; i++) { int x = g.co[i].x, y = g.co[i].y; w.con[w.nCon++] = {(u8y)x, (u8y)y, (u8y)YBase(w.t[y][x]), (u8y)g.co[i].kind, (u8y)g.co[i].arg}; }
    for (int i = 0; i < g.nDr; i++) {
        auto &d = g.dr[i]; int a = 4 * (d.a + d.f * g.nx) + 2, b = 4 * (d.b + (d.f + 1) * g.nx) + 2, ha = YBase(w.t[1][a]), hb = YBase(w.t[1][b]);
        w.li[w.nLi++] = {(u8y)a, 1, (u8y)ha, (u8y)b, 1, (u8y)hb}; w.li[w.nLi++] = {(u8y)b, 1, (u8y)hb, (u8y)a, 1, (u8y)ha};
    }
    w.sx = 4 * g.sx + 2; w.sy = w.d - 2; w.sh = 0; for (int k = -1; k <= 1; k++) w.t[w.d - 2][w.sx + k] = '.';
    w.gx = 4 * g.gx + 2; w.gy = 1; w.gh = g.gh;
}

static bool spot(const Gen &g, const World &w, int i, int k, bool deep)     // does position k of crane i fit the building?
{
    auto &q = g.cr[i]; auto &p = q.p[k]; int bi = q.i + YDX[p.hd], bj = q.j + YDY[p.hd];
    if (bi < 0 || bj < 0 || bi >= g.nx || bj >= g.ny) return false;
    auto &c = w.cr[i].p[k];
    for (int z = -1; z <= 1; z++) { char t = w.t[c.y + (c.o ? z : 0)][c.x + (c.o ? 0 : z)]; if (YBase(t) > c.l || t == 'M' || t == 'T' || (t >= 'A' && t <= 'D')) return false; }
    for (int z = 0; z < k; z++) if (!memcmp(&w.cr[i].p[z], &c, sizeof c)) return false;
    if (deep && g.nf > 1) {                                 // to change floor the load goes down an open shaft at one end of the swing
        auto &n = q.p[(k + 1) % q.n]; int lo = min(p.f, n.f), hi = max(p.f, n.f); bool ok = lo == hi;
        for (int e = 0; e < 2 && !ok; e++) { int h = e ? n.hd : p.hd, x = q.i + YDX[h], y = q.j + YDY[h]; ok = true; for (int f = lo + 1; f <= hi; f++) if (x < 0 || y < 0 || x >= g.nx || y >= g.ny || g.bay[x + f * g.nx][y] != '_') ok = false; }
        if (!ok) return false;
    }
    return true;
}

static void rndPose(const Gen &g, Gen::C &q, int k, Rng &r) { q.p[k] = {g.nf > 1 ? ri(r, 0, g.nf - 1) : 0, ri(r, 0, 3), ri(r, 0, 2), ri(r, 0, 1)}; }

static thread_local int BAD;                                // how many rules the last layout broke, to steer towards a valid one
static bool repair(Gen &g, World &w, Rng &r)
{
    g.bay[g.gx][0] = '0' + g.gh; if (g.hs[g.gx][1] == '#') g.hs[g.gx][1] = '.';
    if (g.nf > 1) for (int i = 0; i < g.nCr; i++) for (int k = 0; k < g.cr[i].n; k++) {                                  // open the shaft where a load changes floor
        auto &q = g.cr[i]; auto &a = q.p[k], &b = q.p[(k + 1) % q.n]; if (a.f == b.f) continue;
        int x = q.i + YDX[a.hd], y = q.j + YDY[a.hd]; if (x < 0 || y < 0 || x >= g.nx || y >= g.ny) continue;
        for (int f = min(a.f, b.f) + 1; f <= max(a.f, b.f); f++) g.bay[x + f * g.nx][y] = '_';
    }
    build(g, w);
    for (int i = 0; i < g.nCr; i++) for (int k = 0; k < g.cr[i].n; k++) for (int t = 0; t < 60 && !spot(g, w, i, k, true); t++) { rndPose(g, g.cr[i], k, r); build(g, w); }
    BAD = 0; for (int i = 0; i < g.nCr; i++) for (int k = 0; k < g.cr[i].n; k++) if (!spot(g, w, i, k, true)) BAD += 5;      // out of the building
    if (BAD) { BAD += 100; return false; }
    static thread_local bool way[YMY][YMX]; memset(way, 0, sizeof way);
    for (int q = 0; q < w.nCr; q++) for (int k = 0; k < w.cr[q].n; k++) for (int z = -1; z <= 1; z++) { auto &c = w.cr[q].p[k]; way[c.y + (c.o ? z : 0)][c.x + (c.o ? 0 : z)] = 1; }
    auto fits = [&](int x, int y, int me) {
        if (x < 1 || y < 1 || x > w.w - 2 || y > w.d - 3 || way[y][x]) return false;
        char a = w.t[y][x], b = w.t[y + 1][x]; if (!(a == '.' || hOf(a)) || a != b) return false;
        if (y == w.gy && x == w.gx) return false;
        for (int j = 0; j < w.nLi; j++) if (w.li[j].x == x && y <= 2) return false;
        for (int j = 0; j < w.nLad; j++) if (w.lad[j].x == x && (w.lad[j].y == y || w.lad[j].y == y - 1)) return false;
        for (int j = 0; j < g.nCo; j++) if (j != me && g.co[j].x == x && abs(g.co[j].y - y) < 2) return false;
        return true; };
    for (int i = 0; i < g.nCo; i++) if (!fits(g.co[i].x, g.co[i].y, i)) for (int k = 0; k < 300; k++) { int x = ri(r, 1, w.w - 2), y = ri(r, 1, w.d - 3); if (fits(x, y, i)) { g.co[i].x = x; g.co[i].y = y; break; } }
    if (g.nLa < 3 * g.nf || !ri(r, 0, 4)) for (int k = 0; k < 60; k++) { int x = ri(r, 1, w.w - 2), y = ri(r, 1, w.d - 3); int a = YBase(w.t[y][x]), b = YBase(w.t[y + 1][x]); if (a == b + 1 && a <= 3 && g.nLa < 14) { g.la[g.nLa++] = {x, y}; break; } }
    build(g, w);
    for (int i = 0; i < w.nCon; i++) if (!fits(w.con[i].x, w.con[i].y, i)) BAD += 3;
    return !BAD;
}

static bool valid(const World &w, const Gen &g)
{
    static thread_local YGrid yg; YFixed(&w, &yg); int was = BAD;
    int tt = 0; for (int y = 0; y < w.d; y++) for (int x = 0; x < w.w; x++) tt += w.t[y][x] == 'M'; BAD += 4 * abs(tt - w.nCr * g.nf);
    for (int i = 0; i < YBoxes(&w); i++) { YPos b = YBox(&w, &w.init, i); for (int k = -1; k <= 1; k++) { auto &v = yg.v[b.l][b.y + (b.o ? k : 0)][b.x + (b.o ? 0 : k)]; if (v) BAD += 2; v = 10 + i; } }
    YBuild(&w, &w.init, &yg);
    if (!YStand(&w, &w.init, &yg, w.sx, w.sy, w.sh) || !YStand(&w, &w.init, &yg, w.gx, w.gy, w.gh)) BAD += 3;
    for (int i = 0; i < w.nCon; i++) if (YHidden(&w, &yg, w.con[i].x, w.con[i].y, w.con[i].h, 1)) BAD += 3;
    for (int i = 0; i < w.nCr; i++) for (int f = 0; f < g.nf; f++) if (YHidden(&w, &yg, w.cr[i].x + 4 * g.nx * f, w.cr[i].y, 0, 1)) BAD += 3;
    for (int i = 0; i < w.nLi; i++) if (w.t[1][w.li[i].x] != '.' && !hOf(w.t[1][w.li[i].x])) BAD += 3;
    for (int i = 0; i < w.nPl; i++) if (yg.v[w.pl[i].h][w.init.pl[i].y][w.init.pl[i].x]) BAD += 3;
    int n = 0; for (int i = 0; i < w.nPl; i++) n += 4 * g.pl[i].n - 1 + 2 * g.pl[i].cross;
    for (int y = 0; y < w.d; y++) for (int x = 0; x < w.w; x++) n -= w.t[y][x] == 'T'; BAD += 3 * abs(n);      // tracks and belts in one piece
    for (int i = 0; i < g.nBe; i++) { int m = 7; for (int y = 0; y < w.d; y++) for (int x = 0; x < w.w; x++) m -= w.t[y][x] == 'A' + i; if (m || (g.be[i].i % g.nx == g.nx - 1 && g.be[i].hor)) BAD += 3 + abs(m); }
    (void)was; return !BAD;
}

static void put(Gen &g, const Preset &p, Rng &r, int what)
{
    int X = g.nx * g.nf;
    switch (what) {
    case 0: g.bay[ri(r, 0, X - 1)][ri(r, 0, g.ny - 1)] = rndBay(r); break;
    case 1: g.vs[ri(r, 1, X - 1)][ri(r, 0, g.ny - 1)] = rndSeam(r); break;
    case 2: g.hs[ri(r, 0, X - 1)][ri(r, 1, g.ny - 1)] = rndSeam(r); break;
    case 3: if (g.nCr) { auto &c = g.cr[ri(r, 0, g.nCr - 1)]; if (!ri(r, 0, 4)) { c.i = ri(r, 0, g.nx - 1); c.j = ri(r, 0, g.ny - 1); } else c.at = ri(r, 0, 3); } break;
    case 4: case 5: case 16: case 17: if (g.nCr) { auto &c = g.cr[ri(r, 0, g.nCr - 1)]; int k = ri(r, 0, c.n - 1); if (ri(r, 0, 1)) rndPose(g, c, k, r); else switch (ri(r, 0, 3)) { case 0: c.p[k].hd = ri(r, 0, 3); break; case 1: c.p[k].l = ri(r, 0, 2); break; case 2: c.p[k].o ^= 1; break; default: c.n = 7 - c.n; if (c.n == 4) rndPose(g, c, 3, r); } } break;
    case 6: case 7: { int k = ri(r, 0, 13); if (k >= g.nLa && g.nLa < 14) k = g.nLa++; if (k < g.nLa) g.la[k] = {ri(r, 1, 4 * X - 1), ri(r, 1, 4 * g.ny - 2)}; } break;
    case 8: if (g.nLa > 0) { int k = ri(r, 0, g.nLa - 1); g.la[k] = g.la[g.nLa - 1]; g.nLa--; } break;
    case 9: case 10: case 11: { auto &c = g.co[ri(r, 0, g.nCo - 1)]; c.x = ri(r, 1, 4 * X - 1); c.y = ri(r, 1, 4 * g.ny - 2); } break;
    case 12: if (g.nBe) { auto &b = g.be[ri(r, 0, g.nBe - 1)]; b.hor = ri(r, 0, 1); b.i = ri(r, 0, X - 1 - b.hor); b.j = ri(r, 0, g.ny - 2 + b.hor); b.dir = b.hor ? ri(r, 0, 1) * 2 + 1 : ri(r, 0, 1) * 2; b.load = ri(r, 0, 2); if (b.load == 2) b.load = BOX_LONG; b.end = b.dir == DE || b.dir == DS; } break;
    case 13: if (g.nPl) { auto &b = g.pl[ri(r, 0, g.nPl - 1)]; b.hor = ri(r, 0, 1); b.cross = ri(r, 0, 1); b.n = b.cross ? 1 : ri(r, 1, 2); b.i = ri(r, 0, X - (b.hor ? b.n : 1)); b.j = ri(r, 0, g.ny - (b.hor ? 1 : b.n)); b.h = ri(r, 0, 2); b.at = ri(r, 0, 1); b.dir = b.cross ? ri(r, 0, 3) : b.hor ? ri(r, 0, 1) * 2 + 1 : ri(r, 0, 1) * 2;
        for (int k = 0; k < b.n; k++) g.bay[b.i + (b.hor ? k : 0)][b.j + (b.hor ? 0 : k)] = '_'; if (b.n == 2) { if (b.hor) g.vs[b.i + 1][b.j] = '_'; else g.hs[b.i][b.j + 1] = '_'; } } break;
    case 14: g.gx = ri(r, 0, g.nx - 1) + (g.nf - 1) * g.nx; g.gh = p.gh; break;
    case 15: g.sx = ri(r, 0, g.nx - 1); break;
    case 18: if (g.nDr) { auto &d = g.dr[ri(r, 0, g.nDr - 1)]; d.a = ri(r, 0, g.nx - 1); d.b = ri(r, 0, g.nx - 1); } break;
    }
}

static Gen fresh(const Preset &p, Rng &r)
{
    Gen g; memset((void *)&g, 0, sizeof g); g.nx = p.nx; g.ny = p.ny; g.nf = p.nf; g.nCr = p.nCr; g.nBe = p.nBe; g.nPl = p.nPl; g.nDr = p.dr;
    for (int i = 0; i < BX; i++) for (int j = 0; j < BY; j++) g.bay[i][j] = rndBay(r);
    for (int i = 0; i < BX; i++) for (int j = 0; j < BY; j++) { g.vs[i][j] = rndSeam(r); g.hs[i][j] = rndSeam(r); }
    for (int i = 0; i < p.nCr; i++) { auto &c = g.cr[i]; c.i = ri(r, 0, g.nx - 1); c.j = ri(r, 0, g.ny - 1); c.kind = p.kinds[i]; c.n = ri(r, 3, 4); for (int k = 0; k < 4; k++) rndPose(g, c, k, r); g.co[g.nCo++] = {0, 0, CON_CRANE, i}; }
    for (int i = 0; i < p.nBe; i++) g.co[g.nCo++] = {0, 0, CON_BELT, i};
    for (int i = 0; i < p.nPl; i++) g.co[g.nCo++] = {0, 0, CON_PLAT, i};
    for (int i = 0; i < p.dr; i++) g.dr[i] = {i % (g.nf > 1 ? g.nf - 1 : 1), ri(r, 0, g.nx - 1), ri(r, 0, g.nx - 1)};
    for (int k = 0; k < 8; k++) put(g, p, r, 6);
    for (int k = 12; k < 16; k++) for (int q = 0; q < 3; q++) put(g, p, r, k);
    return g;
}

static double score(const World &w, const Preset &p, Result &R)
{
    R = solve(w, 15000, true, false); if (R.capped && (R.ops >= 0 || R.near < 8)) R = solve(w, p.cap, true, false);
    if (R.ops < 0) return -60 - R.near * 2 + min(60, R.seen / 4) + min(20.0, log(1.0 + R.states) * 2);
    if (R.trap || R.capped) return -15;
    double s = min(R.treks, p.want) * 16 + max(0, R.treks - p.want) * -2 + min(R.visits, p.want) * 4 + __builtin_popcount(R.heights) * 8 + log2(R.states) * 3 + R.used * 14 + min(R.rides, 3) * 4 + min(R.belts, 2) * 5 + __builtin_popcount(R.kinds) * 28 - max(0, R.walk - 12 * p.want) * 0.15 - max(0, R.presses - 2 * (R.visits - R.rides)) * 3;
    int rough = 0; for (int y = 1; y < w.d - 1; y++) for (int x = 1; x < w.w - 1; x++) { char c = w.t[y][x]; if (strchr("ABCDTM", c)) continue; for (int q = 0; q < 2; q++) { char e = q ? w.t[y][x + 1] : w.t[y + 1][x]; if (e != c && !strchr("ABCDTM#=", e)) rough++; } }
    for (int i = 0; i < w.nCr; i++) for (int k = 0; k < w.cr[i].n; k++) { auto &a = w.cr[i].p[k], &b = w.cr[i].p[(k + 1) % w.cr[i].n]; if (abs(a.x - b.x) == 8 || abs(a.y - b.y) == 8) s -= 3; }    // half turns
    s -= rough * ROUGH;
    for (int y = 1; y < w.d - 2; y++) for (int x = 1; x < w.w - 1; x++) if (strchr("ABCDT", w.t[y][x])) {                   // a belt or a track behind a deck can't be seen
        int h = 0; if (w.t[y][x] == 'T') for (int i = 0; i < w.nPl; i++) if (abs(w.init.pl[i].x - x) + abs(w.init.pl[i].y - y) < 9) h = w.pl[i].h;
        for (int z = 1; z < 4 && y + z < w.d - 1; z++) if (hOf(w.t[y + z][x]) - h >= z) { s -= 9; break; }
    }
    for (int i = 0; i < w.nCon; i++) for (int j = 0; j < i; j++) { int q = abs(w.con[i].x - w.con[j].x) + abs(w.con[i].y - w.con[j].y); if (q < 7) s -= 7 - q; }      // spread the controls out
    for (int i = 0; i < w.nCr; i++) if (w.cr[i].kind == BOX_REEFER) {                                                  // does the solution need the ice?
        static thread_local World q; q = w; for (int y = 0; y < w.d; y++) for (int x = 0; x < w.w; x++) if (q.t[y][x] == 'v') q.t[y][x] = '_';
        Result z = solve(q, p.cap, false, false); if (z.ops != R.ops) s += 20;
        break;
    }
    if (R.stuck) s -= 60 + 60.0 * R.stuck / R.states;       // every position must still lead out
    return s;
}

static void writeWorld(const World &w, const char *path)
{
    FILE *f = fopen(path, "w");
    fprintf(f, "size %d %d\n", w.w, w.d); for (int y = 0; y < w.d; y++) fprintf(f, "%.*s\n", w.w, w.t[y]);
    for (int i = 0; i < w.nLad; i++) fprintf(f, "lad %d %d %d\n", w.lad[i].x, w.lad[i].y, w.lad[i].h);
    for (int i = 0; i < w.nCr; i++) { fprintf(f, "cr %d %d %d %d ", w.cr[i].x, w.cr[i].y, w.cr[i].kind, w.cr[i].n); for (int k = 0; k < w.cr[i].n; k++) { auto &p = w.cr[i].p[k]; fprintf(f, " %d %d %d %d ", p.x, p.y, p.l, p.o); } fprintf(f, " %d\n", w.init.pose[i]); }
    for (int i = 0; i < w.nLo; i++) fprintf(f, "loose %d %d %d %d\n", w.looseKind[i], w.init.loose[i].x, w.init.loose[i].y, w.init.loose[i].o);
    for (int i = 0; i < w.nPl; i++) fprintf(f, "pl %d %d %d %d %d\n", w.pl[i].h, w.pl[i].step, w.init.pl[i].x, w.init.pl[i].y, w.init.pl[i].dir);
    for (int i = 0; i < w.nCon; i++) fprintf(f, "con %d %d %d %d %d\n", w.con[i].x, w.con[i].y, w.con[i].h, w.con[i].kind, w.con[i].arg);
    for (int i = 0; i < w.nLi; i++) fprintf(f, "link %d %d %d %d %d %d\n", w.li[i].x, w.li[i].y, w.li[i].h, w.li[i].tx, w.li[i].ty, w.li[i].th);
    for (int i = 0; i < 4; i++) fprintf(f, "belt %d %d\n", i, w.beltDir[i]);
    fprintf(f, "start %d %d %d\ngoal %d %d %d\n", w.sx, w.sy, w.sh, w.gx, w.gy, w.gh); fclose(f);
}

// a layout file back into the form the search changes
static Gen unbuild(const char *path, const Preset &p)
{
    World w; if (!readWorld(path, w)) { fprintf(stderr, "can't read %s\n", path); exit(1); } Gen g; memset((void *)&g, 0, sizeof g); g.nx = p.nx; g.ny = p.ny; g.nf = p.nf; int X = p.nx * p.nf;
    for (int i = 0; i <= X; i++) for (int j = 0; j < g.ny; j++) g.vs[i][j] = w.t[4 * j + 1][4 * i];
    for (int i = 0; i < X; i++) for (int j = 0; j <= g.ny; j++) { g.hs[i][j] = w.t[4 * j][4 * i + 1]; if (j < g.ny) g.bay[i][j] = w.t[4 * j + 1][4 * i + 1]; }
    g.nCr = w.nCr;
    for (int i = 0; i < w.nCr; i++) {
        auto &q = g.cr[i]; auto &c = w.cr[i]; q.i = c.x / 4; q.j = c.y / 4; q.kind = c.kind; q.n = c.n; q.at = w.init.pose[i];
        for (int k = 0; k < c.n; k++) { int bi = c.p[k].x / 4, bj = c.p[k].y / 4, f = bi / g.nx, hd = 0; bi %= g.nx; for (int d = 0; d < 4; d++) if (q.i + YDX[d] == bi && q.j + YDY[d] == bj) hd = d; q.p[k] = {f, hd, c.p[k].l, c.p[k].o}; }
    }
    for (int i = 0; i < w.nLad; i++) g.la[g.nLa++] = {w.lad[i].x, w.lad[i].y};
    for (int i = 0; i < w.nCon; i++) g.co[g.nCo++] = {w.con[i].x, w.con[i].y, w.con[i].kind, w.con[i].arg};
    for (int b = 0; b < p.nBe; b++) {
        int x0 = 99, x1 = 0, y0 = 99; for (int y = 0; y < w.d; y++) for (int x = 0; x < w.w; x++) if (w.t[y][x] == 'A' + b) { x0 = min(x0, x); x1 = max(x1, x); y0 = min(y0, y); }
        auto &q = g.be[g.nBe++]; q.i = x0 / 4; q.j = y0 / 4; q.hor = x1 > x0; q.dir = w.beltDir[b]; q.load = -1;
        if (b < w.nLo) { q.load = w.looseKind[b]; q.end = (q.hor ? w.init.loose[b].x - 4 * q.i : w.init.loose[b].y - 4 * q.j) == 6; }
    }
    for (int i = 0; i < w.nPl; i++) {                      // the track this platform stands on
        auto &q = g.pl[g.nPl++]; int px = w.init.pl[i].x, py = w.init.pl[i].y, dx = 0; auto T = [&](int x, int y) { return w.t[y][x] == 'T'; };
        dx = T(px - 1, py) || T(px + 1, py); int a = dx ? px : py, z = a; while (dx ? T(a - 1, py) : T(px, a - 1)) a--; while (dx ? T(z + 1, py) : T(px, z + 1)) z++;
        q.hor = dx; q.n = (z - a + 2) / 4; q.i = (dx ? a : px) / 4; q.j = (dx ? py : a) / 4; q.cross = w.pl[i].step == 1; q.h = w.pl[i].h; q.dir = w.init.pl[i].dir; q.at = (dx ? px : py) == z;
    }
    for (int i = 0; i < w.nLi; i += 2) g.dr[g.nDr++] = {w.li[i].x / 4 / g.nx, w.li[i].x / 4 % g.nx, w.li[i].tx / 4 % g.nx};
    g.sx = w.sx / 4; g.gx = w.gx / 4; g.gh = w.gh; return g;
}

int main(int argc, char **argv)
{
    if (argc > 5) ROUGH = atof(argv[5]);
    const Preset &p = PRE[atoi(argv[1])]; int secs = atoi(argv[2]), seed = atoi(argv[3]);
    auto t0 = chrono::steady_clock::now(); mutex mu; double best = -1e9; vector<thread> th; Gen top{};
    for (int t = 0; t < 10; t++) th.emplace_back([&, t] {
        Rng r(seed * 1000 + t); Gen cur{}; double cs = -1e9; int stale = 0; static thread_local World w; Result R;
        if (argc > 6 && strstr(argv[6], ".txt")) { cur = unbuild(argv[6], p); bool ok = repair(cur, w, r) && valid(w, cur); cs = score(w, p, R); if (!t) printf("from %s: valid %d score %.1f treks %d presses %d stuck %d\n", argv[6], ok, cs, R.treks, R.presses, R.stuck); }
        else if (argc > 6) if (FILE *f = fopen(argv[6], "rb")) { if (fread(&cur, sizeof cur, 1, f) == 1) cs = 0; fclose(f); }     // carry on from an earlier run

        while (chrono::duration<double>(chrono::steady_clock::now() - t0).count() < secs) {
            Gen g; bool ok = false;
            if (stale > 1500 && best > 0 && cs < best && ri(r, 0, 2)) { lock_guard<mutex> l(mu); cur = top; cs = best - 12; stale = 0; }     // carry on from the best so far
            if (cs < -1e8 || stale > 3000) { g = fresh(p, r); Gen t = g; int low = 1 << 30;
                for (int q = 0; q < 6000 && !ok; q++) { t = g; if (q) for (int n = 1 + ri(r, 0, 2); n--;) put(t, p, r, ri(r, 0, 18)); ok = repair(t, w, r) && valid(w, t); if (!ok && BAD >= 100) ; else if (!ok) valid(w, t); if (ok || BAD <= low) { low = BAD; g = t; } }
                if (!ok) continue; cs = -1e9; stale = 0; }
            else { for (int k = 0; k < 30 && !ok; k++) { g = cur; int n = 1 + ri(r, 0, 3); while (n--) put(g, p, r, ri(r, 0, 18)); ok = repair(g, w, r) && valid(w, g); } if (!ok) { stale++; continue; } }
            double s = score(w, p, R); stale++;
            if (s >= cs - (ri(r, 0, 30) ? 0 : 3)) { if (s > cs) stale = 0; cur = g; cs = s; }
            lock_guard<mutex> l(mu);
            if (s > best) { best = s; top = g; writeWorld(w, argv[4]); if (FILE *f = fopen((string(argv[4]) + ".gen").c_str(), "wb")) { fwrite(&g, sizeof g, 1, f); fclose(f); } printf("%5.0fs score %.1f treks %d visits %d presses %d rides %d belts %d controls %d states %d stuck %d\n", chrono::duration<double>(chrono::steady_clock::now() - t0).count(), s, R.treks, R.visits, R.presses, R.rides, R.belts, R.used, R.states, R.stuck); fflush(stdout); }
        }
    });
    for (auto &x : th) x.join();
    return 0;
}
