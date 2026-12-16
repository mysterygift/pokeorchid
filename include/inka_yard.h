// Inka City Gym: the rules of the machines, as plain C, shared by the game (src/inka_gym.c) and the solver that proves the halls
// can be finished and never trap you (dev_scripts/inka_gym/yard.cpp). Change a rule here and both change; run the solver again.
//
// The world is a grid of columns seen from above ("ground space": x, y). Each column can hold solid blocks on levels 0-4.
// A walker stands on top of a block: height 0 is the floor, 1 is on one block, and so on.
// On screen a thing at height h is drawn h rows further up, so map row = y - h.
//
// Every machine works the same way: stand at its control tile, press A, and it goes to its next state.
//   crane     carries one container for good, and steps round 3 or 4 fixed positions (swung, turned, raised, lowered)
//   belt      runs the other way; a loose container standing on it rides to the other end
//   platform  its arrow turns; step on and it carries you that way until its track ends or something blocks it
// A machine whose next state is blocked stays where it is and buzzes.
#ifndef GUARD_INKA_YARD_H
#define GUARD_INKA_YARD_H
#ifdef GUARD_GLOBAL_H
#define YFN static UNUSED
typedef u8 u8y;
typedef s8 s8y;
#else
#include <string.h>
#define YFN static
typedef unsigned char u8y;
typedef signed char s8y;
#endif

#ifndef YMX
#define YMX 64           // largest hall, in cells (the floors of a tower stand side by side)
#endif
#ifndef YMY
#define YMY 34
#endif
#define YLV 5            // block levels
#define YCR 8            // cranes; container i belongs to crane i
#define YLO 3            // loose containers on belts
#define YPO 4            // positions of a crane
#define YPL 3            // platforms
#define YCO 14           // control tiles
#define YLA 24           // fixed ladders
#define YLI 8            // doors between the floors of a tower

enum { BOX_LONG, BOX_STEP, BOX_REEFER };                    // plain / with a ladder on its long side / ice on top, freezes pools
enum { CON_CRANE, CON_BELT, CON_PLAT };
enum { DN, DE, DS, DW };
static const s8y YDX[4] = {0, 1, 0, -1}, YDY[4] = {-1, 0, 1, 0};

struct YGrid { u8y v[YLV][YMY][YMX]; u8y frozen; };   // 0 empty, 1 fixed, 2 npc/control, 10 + i container i

#ifndef YGRID_HERE                                          // working copy of the grid: on the stack here, in EWRAM in the game
#define YGRID_HERE(n) struct YGrid n##Here, *const n = &n##Here
#endif

struct YPos { u8y x, y, l, o; };                            // a container: centre, level of its base, o: 0 = east-west, 1 = north-south

struct YWorld {
    int w, d;
    char t[YMY][YMX];                                     // terrain, see yard.cpp
    int nLad; struct { u8y x, y, h; } lad[YLA];             // ladder on the south face of (x, y), from height h to h + 1
    int nCr; struct { u8y x, y, n, kind; struct YPos p[YPO]; } cr[YCR];   // mast, number of positions, container, positions
    int nLo; u8y looseKind[YLO];
    int nPl; struct { u8y h, step; } pl[YPL];               // platform height; its control adds `step` quarter turns
    int nCon; struct { u8y x, y, h, kind, arg; } con[YCO];  // the player stands south of it, at height h
    int nLi; struct { u8y x, y, h, tx, ty, th; } li[YLI];     // doors in a north wall: go north from (x, y), come out at (tx, ty)
    int nNpc; struct { u8y x, y, h; } npc[8];
    u8y beltDir[4];                                         // direction of belt line A-D when its bit is clear
    u8y sx, sy, sh, gx, gy, gh;                             // start, goal
    const struct YGrid *fixed;                              // everything that never moves, if worked out beforehand
};

#define YPACK __attribute__((packed))                       // the game's compiler pads small structs to 4 bytes
struct YPACK YState {
    u8y pose[YCR];
    struct YPACK { u8y x, y, o; } loose[YLO];
    struct YPACK { u8y x, y, dir; } pl[YPL];
    u8y belts;
};

struct YNode { u8y x, y, h; };

YFN int YIn(const struct YWorld *w, int x, int y) { return x >= 0 && y >= 0 && x < w->w && y < w->d; }
YFN int YBoxes(const struct YWorld *w) { return w->nCr + w->nLo; }
YFN int YKind(const struct YWorld *w, int i) { return i < w->nCr ? w->cr[i].kind : w->looseKind[i - w->nCr]; }

YFN struct YPos YBox(const struct YWorld *w, const struct YState *s, int i)
{
    struct YPos q;
    if (i < w->nCr) return w->cr[i].p[s->pose[i]];
    i -= w->nCr;
    q.x = s->loose[i].x; q.y = s->loose[i].y; q.l = 0; q.o = s->loose[i].o;
    return q;
}

YFN int YBase(char c)                                    // fixed blocks under the walking surface
{
    switch (c) {
    case '1': return 1;
    case '2': return 2;
    case '3': return 3;
    case 'M': return 3;
    case '#': case '=': return YLV;                         // '=' is the cut-away wall nearest the camera
    default: return 0;
    }
}

YFN void YFixed(const struct YWorld *w, struct YGrid *g)
{
    int i, l, x, y;
    memset(g, 0, sizeof(*g));
    for (y = 0; y < w->d; y++)
        for (x = 0; x < w->w; x++)
            for (l = YBase(w->t[y][x]); l > 0; l--)
                g->v[l - 1][y][x] = 1;
    for (i = 0; i < w->nCon; i++) g->v[w->con[i].h][w->con[i].y][w->con[i].x] = 2;
    for (i = 0; i < w->nNpc; i++) g->v[w->npc[i].h][w->npc[i].y][w->npc[i].x] = 2;
}

YFN void YBuild(const struct YWorld *w, const struct YState *s, struct YGrid *g)
{
    int i, k, l, x, y;
    if (w->fixed) *g = *w->fixed;
    else YFixed(w, g);
    for (i = 0; i < YBoxes(w); i++) {
        struct YPos b = YBox(w, s, i);
        for (k = -1; k <= 1; k++) g->v[b.l][b.y + (b.o ? k : 0)][b.x + (b.o ? 0 : k)] = 10 + i;
        // a reefer at floor level freezes every pool it touches (pools are 'v' and 'w')
        if (YKind(w, i) == BOX_REEFER && b.l == 0)
            for (k = -1; k <= 1; k++)
                for (l = 0; l < 5; l++) {
                    x = b.x + (b.o ? 0 : k) + (l < 4 ? YDX[l] : 0);
                    y = b.y + (b.o ? k : 0) + (l < 4 ? YDY[l] : 0);
                    if (YIn(w, x, y)) {
                        if (w->t[y][x] == 'v') g->frozen |= 1;
                        if (w->t[y][x] == 'w') g->frozen |= 2;
                    }
                }
    }
}

// what a walker at height h would stand on at (x, y): 0 nothing, 1 plain, 2 ice, 3 belt, 4 + p platform p
YFN int YSurface(const struct YWorld *w, const struct YState *s, const struct YGrid *g, int x, int y, int h)
{
    int p, b;
    char c = w->t[y][x];
    for (p = 0; p < w->nPl; p++)
        if (w->pl[p].h == h && s->pl[p].x == x && s->pl[p].y == y) return 4 + p;
    if (h > 0) {
        b = g->v[h - 1][y][x];
        if (b >= 10) return YKind(w, b - 10) == BOX_REEFER ? 2 : 1;
        return YBase(c) == h && b == 1 && c != 'M' ? 1 : 0;
    }
    if (c == '.') return 1;
    if (c == '~') return 2;
    if (c == 'v') return g->frozen & 1 ? 2 : 0;
    if (c == 'w') return g->frozen & 2 ? 2 : 0;
    if (c >= 'A' && c <= 'D') return 3;
    return 0;
}

// hidden on screen by something nearer the camera
YFN int YHidden(const struct YWorld *w, const struct YGrid *g, int x, int y, int h, int fixedOnly)
{
    int k, b;
    for (k = 1; h + k - 1 < YLV; k++) {
        if (y + k >= w->d || w->t[y + k][x] == '=') break;
        b = g->v[h + k - 1][y + k][x];
        if (b && b != 2 && !(fixedOnly && b >= 10)) return 1;
        if (h + k < YLV) {
            b = g->v[h + k][y + k][x];
            if (b && b != 2 && !(fixedOnly && b >= 10)) return 1;
        }
    }
    return 0;
}

YFN int YStand(const struct YWorld *w, const struct YState *s, const struct YGrid *g, int x, int y, int h)
{
    int t;
    if (!YIn(w, x, y) || h >= YLV || g->v[h][y][x]) return 0;
    t = YSurface(w, s, g, x, y, h);
    if (!t) return 0;
    if (h > 0 && h + 1 < YLV && g->v[h + 1][y][x]) return 0;       // ducking under a load only works on the floor
    if (YHidden(w, g, x, y, h, h == 0)) return 0;
    return t;
}

YFN int YLadder(const struct YWorld *w, const struct YState *s, int x, int y, int h)   // on the south face of (x, y)?
{
    int i;
    for (i = 0; i < w->nLad; i++) if (w->lad[i].x == x && w->lad[i].y == y && w->lad[i].h == h) return 1;
    for (i = 0; i < YBoxes(w); i++)
        if (YKind(w, i) == BOX_STEP) {
            struct YPos b = YBox(w, s, i);
            if (!b.o && b.l == h && b.x == x && b.y == y) return 1;
        }
    return 0;
}

// One press of a direction. Returns 0 = no move, 1 = moved and at rest at *n, 2 = stopped on a platform, -1 = never stops
YFN int YStep(const struct YWorld *w, const struct YState *s, const struct YGrid *g, struct YNode *n, int d)
{
    int moved = 0, t, guard;
    if (d == DN)
        for (t = 0; t < w->nLi; t++)
            if (w->li[t].x == n->x && w->li[t].y == n->y && w->li[t].h == n->h) { n->x = w->li[t].tx; n->y = w->li[t].ty; n->h = w->li[t].th; return 1; }
    for (guard = 0; guard < 300; guard++) {
        int x = n->x + YDX[d], y = n->y + YDY[d], h = n->h;
        t = YIn(w, x, y) ? YStand(w, s, g, x, y, h) : 0;
        if (!t && d == DN && YIn(w, x, y) && YLadder(w, s, x, y, h)) { h++; t = YStand(w, s, g, x, y, h); }
        else if (!t && d == DS && h > 0 && YIn(w, x, y) && YLadder(w, s, n->x, n->y, h - 1)) { h--; t = YStand(w, s, g, x, y, h); }
        if (!t) return moved;
        n->x = x; n->y = y; n->h = h; moved = 1;
        if (t >= 4) return 2;
        if (t == 3) d = (w->beltDir[w->t[y][x] - 'A'] + (s->belts >> (w->t[y][x] - 'A') & 1) * 2) & 3;
        else if (t == 1) return 1;
    }
    return -1;
}

// may container i be at q? `me` is the player, who must not be crushed
YFN int YFits(const struct YWorld *w, const struct YGrid *g, const struct YState *s, int i, struct YPos q, struct YNode me)
{
    int k, p;
    for (k = -1; k <= 1; k++) {
        int x = q.x + (q.o ? 0 : k), y = q.y + (q.o ? k : 0), b;
        if (!YIn(w, x, y)) return 0;
        b = g->v[q.l][y][x];
        if (b && b != 10 + i) return 0;
        if (x == me.x && y == me.y && (q.l == me.h || q.l == me.h + 1)) return 0;
        for (p = 0; p < w->nPl; p++)
            if (s->pl[p].x == x && s->pl[p].y == y && q.l <= w->pl[p].h && q.l + 1 >= w->pl[p].h) return 0;
    }
    return 1;
}

// loose containers ride their belt to the end, or until something is in the way
YFN void YBelts(const struct YWorld *w, struct YState *s, struct YNode me)
{
    int i, moved = 1, guard = 0;
    YGRID_HERE(g);
    while (moved && guard++ < 100) {
        moved = 0;
        for (i = 0; i < w->nLo; i++) {
            struct YPos q = YBox(w, s, w->nCr + i);
            char c = w->t[q.y][q.x];
            int d;
            if (c < 'A' || c > 'D') continue;
            d = (w->beltDir[c - 'A'] + (s->belts >> (c - 'A') & 1) * 2) & 3;
            if ((d & 1) == q.o) continue;
            q.x += YDX[d]; q.y += YDY[d];
            if (!YIn(w, q.x + YDX[d], q.y + YDY[d]) || w->t[q.y + YDY[d]][q.x + YDX[d]] != c) continue;
            YBuild(w, s, g);
            if (!YFits(w, g, s, w->nCr + i, q, me)) continue;
            s->loose[i].x = q.x; s->loose[i].y = q.y; moved = 1;
        }
    }
}

YFN void YPlatRun(const struct YWorld *w, struct YState *s, int p)
{
    YGRID_HERE(g);
    YBuild(w, s, g);
    for (;;) {
        int d = s->pl[p].dir, x = s->pl[p].x + YDX[d], y = s->pl[p].y + YDY[d], h = w->pl[p].h, q, hit = 0;
        if (!YIn(w, x, y) || w->t[y][x] != 'T') break;
        if (g->v[h][y][x] || g->v[h + 1][y][x] || (h && g->v[h - 1][y][x])) break;
        for (q = 0; q < w->nPl; q++) if (q != p && s->pl[q].x == x && s->pl[q].y == y) hit = 1;
        if (hit) break;
        s->pl[p].x = x; s->pl[p].y = y;
    }
}

// Press A at control tile c, standing at `me`. Returns 1 if the machine moved.
YFN int YPress(const struct YWorld *w, struct YState *s, int c, struct YNode me)
{
    YGRID_HERE(g);
    int a = w->con[c].arg, k;
    if (w->con[c].kind == CON_PLAT) { s->pl[a].dir = (s->pl[a].dir + w->pl[a].step) & 3; return 1; }
    if (w->con[c].kind == CON_BELT) s->belts ^= 1 << a;
    else {
        k = s->pose[a] + 1 == w->cr[a].n ? 0 : s->pose[a] + 1;
        YBuild(w, s, g);
        if (!YFits(w, g, s, a, w->cr[a].p[k], me)) return 0;
        s->pose[a] = k;
    }
    YBelts(w, s, me);                                       // a belt load that was held back may go on
    YBuild(w, s, g);
    return YStand(w, s, g, me.x, me.y, me.h) != 0;          // never hide or bury the player
}
#endif
