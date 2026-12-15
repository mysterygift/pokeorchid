/* Option A, round 2: look for a deep arrangement of doors, stairs, lift rights and pass desks.
   Four floors of nine rooms (0 1 2 / 3 4 5 / 6 7 8). Rooms side by side may be joined by a gap, rooms one above the other by a door or
   an opening. A door is open if you wear its colour, or if its colour lies on a pass desk of the same floor.
   cc -O2 -o search_a2 search_a2.c && ./search_a2 seed seconds target */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define F 4
#define D 5                              /* desks */
#define N (F * 9 + 1)                    /* rooms + 1F */
#define P 720
enum {V, B, Y, R, G, DIR};               /* passes */
typedef struct {
    char gap[F][9], ver[F][6];           /* gap r-(r+1); ver: 0 wall, 1-4 colour, 5 opening, between r and r+3 */
    char lift[F], up[F], down[F];        /* top-row rooms */
    char rights[6];                      /* floor mask per pass */
    char desk[D], on[D];
} Net;
static char item[P][6];                  /* 0-4 on desks, 5 worn */
static short swp[P][D];
static int rnd(int n) { return (int)(drand48() * n); }
static int rank(const char *a) {
    int r = 0;
    for (int i = 0; i < 6; i++) { int c = 0; for (int j = i + 1; j < 6; j++) c += a[j] < a[i]; r = r * (6 - i) + c; }
    return r;
}
static void init(void) {
    char a[6];
    for (int c = 0; c < 46656; c++) {
        int t = c, m = 0;
        for (int i = 0; i < 6; i++) { a[i] = t % 6; t /= 6; m |= 1 << a[i]; }
        if (m == 63) memcpy(item[rank(a)], a, 6);
    }
    for (int p = 0; p < P; p++) for (int d = 0; d < D; d++) {
        char b[6]; memcpy(b, item[p], 6); char t = b[d]; b[d] = b[5]; b[5] = t; swp[p][d] = rank(b);
    }
}
static int nb(const Net *n, int p, int s, int *out, int *kind) {    /* rooms one move away; kind 1: a door held open by a desk */
    int k = 0, worn = item[p][5];
    if (s == N - 1) {
        for (int f = 0; f < F; f++) if (n->rights[worn] >> f & 1) { kind[k] = 2; out[k++] = f * 9 + n->lift[f]; }
        return k;
    }
    int f = s / 9, r = s % 9, open = 1 << worn;
    for (int d = 0; d < D; d++) if (n->desk[d] / 9 == f) open |= 1 << item[p][d];
    if (r % 3 < 2 && n->gap[f][r]) { kind[k] = 0; out[k++] = s + 1; }
    if (r % 3 > 0 && n->gap[f][r - 1]) { kind[k] = 0; out[k++] = s - 1; }
    for (int up = 0; up < 2; up++) {
        int a = up ? r - 3 : r;
        if (a < 0 || a > 5) continue;
        int v = n->ver[f][a];
        if (v == 5 || (v && (open >> v & 1))) { kind[k] = v < 5 && v != worn ? 1 : 0; out[k++] = up ? s - 3 : s + 3; }
    }
    if (f < F - 1 && r == n->up[f]) { kind[k] = 2; out[k++] = (f + 1) * 9 + n->down[f + 1]; }
    if (f && r == n->down[f]) { kind[k] = 2; out[k++] = (f - 1) * 9 + n->up[f - 1]; }
    if (r == n->lift[f]) {
        for (int g = 0; g < F; g++) if (g != f && (n->rights[worn] >> g & 1)) { kind[k] = 2; out[k++] = g * 9 + n->lift[g]; }
        kind[k] = 2; out[k++] = N - 1;
    }
    return k;
}
static int goal(const Net *n, int p, int s) { return item[p][5] == DIR && (s == N - 1 || s % 9 == n->lift[s / 9]); }
static short dist[P * N];
static int prev[P * N], q0[P * N], q1[P * N];
typedef struct { int swaps, states, held, travel, colours, desks, dup, stuck; double v; } Res;
static int path[4096], plen;
static Res solve(const Net *n, int full, int target) {
    Res r = {0};
    memset(dist, -1, sizeof dist);
    char a[6]; memcpy(a, n->on, 5); a[5] = V;
    int st = rank(a) * N + N - 1, c0 = 0, c1 = 0, end = -1, lv = 0;
    q0[c0++] = st; dist[st] = 0; prev[st] = -1;
    int *x = q0, *y = q1, out[16], kind[16];
    while (c0) {
        c1 = 0;
        for (int i = 0; i < c0; i++) {
            int u = x[i], p = u / N, s = u % N;
            r.states++;
            if (goal(n, p, s)) { if (end < 0) end = u; continue; }
            int k = nb(n, p, s, out, kind);
            for (int j = 0; j < k; j++) { int w = p * N + out[j]; if (dist[w] < 0) { dist[w] = lv; prev[w] = u; x[c0++] = w; } }
        }
        for (int i = 0; i < c0; i++) {
            int u = x[i], p = u / N, s = u % N;
            if (goal(n, p, s)) continue;
            for (int d = 0; d < D; d++) if (n->desk[d] == s) { int w = swp[p][d] * N + s; if (dist[w] < 0) { dist[w] = lv + 1; prev[w] = u; y[c1++] = w; } }
        }
        int *t = x; x = y; y = t; c0 = c1; lv++;
    }
    if (end < 0) { r.v = -1000 + r.states / 50.; return r; }
    r.swaps = dist[end];
    plen = 0;
    for (int u = end; u >= 0; u = prev[u]) path[plen++] = u;
    int cm = 0, dm = 0, seen[D] = {0}, last = -1;
    for (int i = plen - 1; i > 0; i--) {
        int u = path[i], w = path[i - 1], s = u % N, t = w % N, p = u / N;
        if (p != w / N) {
            for (int d = 0; d < D; d++) if (n->desk[d] == s) { dm |= 1 << d; seen[d]++; if (last >= 0 && last / 9 != s / 9) r.travel++; last = s; }
            continue;
        }
        if (s < N - 1 && t < N - 1 && s / 9 == t / 9 && abs(s - t) == 3) {
            int v = n->ver[s / 9][(s < t ? s : t) % 9];
            if (v < 5) { cm |= 1 << v; if (v != item[p][5]) r.held++; }
        }
    }
    r.colours = __builtin_popcount(cm); r.desks = __builtin_popcount(dm);
    for (int d = 0; d < D; d++) r.dup += seen[d] > 1;
    int over = r.swaps > target ? r.swaps - target : 0, fl = 0;
    for (int d = 0; d < D; d++) fl |= 1 << n->desk[d] / 9;
    r.v = 30. * (r.swaps - over) - 25 * over + 14 * (r.held > 6 ? 6 : r.held) + 10 * (r.travel > 8 ? 8 : r.travel) + 15 * r.colours + 12 * r.dup
        + 15 * __builtin_popcount(fl) + 4 * log(r.states);
    if (full) {                          /* states from which the top floor is out of reach */
        static char ok[P * N];
        memset(ok, 0, sizeof ok);
        for (int ch = 1; ch;) {
            ch = 0;
            for (int u = 0; u < P * N; u++) {
                if (dist[u] < 0 || ok[u]) continue;
                int p = u / N, s = u % N, good = goal(n, p, s), k = nb(n, p, s, out, kind);
                for (int j = 0; j < k && !good; j++) good = ok[p * N + out[j]];
                for (int d = 0; d < D && !good; d++) good = n->desk[d] == s && ok[swp[p][d] * N + s];
                if (good) ok[u] = ch = 1;
            }
        }
        for (int u = 0; u < P * N; u++) r.stuck += dist[u] >= 0 && !ok[u];
        /* second pass: no traps, every room reachable, a full set of doors, not too much walking */
        char room[N] = {0}; int rooms = 0, doors = 0, open2 = 0;
        for (int u = 0; u < P * N; u++) if (dist[u] >= 0) room[u % N] = 1;
        for (int i = 0; i < N; i++) rooms += room[i];
        char on[N] = {0}; int used = 0, fused[F] = {0}; /* rooms the best route walks through, and per floor */
        for (int i = 0; i < plen; i++) on[path[i] % N] = 1;
        for (int i = 0; i < N - 1; i++) { used += on[i]; fused[i / 9] += on[i]; }
        r.v += 7 * used;
        for (int f = 0; f < F; f++) r.v += 12 * (fused[f] > 5 ? 5 : fused[f]);
        for (int d = 0; d < D; d++) if (n->on[d] == DIR && n->desk[d] < 3 && n->desk[d] != n->lift[0]) r.v += 60; /* seen from the start on 2F */
        for (int f = 0; f < F; f++) for (int i = 0; i < 6; i++) { doors += n->ver[f][i] && n->ver[f][i] < 5; open2 += n->ver[f][i] == 5; }
        r.v += 12 * rooms + 4 * (doors > 16 ? 16 : doors) - (r.stuck ? 80 + 25 * log(r.stuck) : 0) - 2. * (plen > 66 ? plen - 66 : 0);

    }
    return r;
}
static void stairs(Net *n, int f) { int a[3] = {0, 1, 2}; for (int i = 2; i; i--) { int j = rnd(i + 1), t = a[i]; a[i] = a[j]; a[j] = t; }
    n->lift[f] = a[0]; n->up[f] = a[1]; n->down[f] = a[2]; }
static int onefloor(void) { return 1 << rnd(F) | (rnd(3) == 0 ? 1 << rnd(F) : 0); }
static Net make(void) {
    Net n; memset(&n, 0, sizeof n);
    for (int f = 0; f < F; f++) {
        for (int r = 0; r < 9; r++) n.gap[f][r] = r % 3 < 2 && rnd(100) < 40;
        for (int r = 0; r < 6; r++) n.ver[f][r] = rnd(100) < 75 ? 1 + rnd(4) : rnd(2) ? 5 : 0;
        stairs(&n, f);
    }
    for (int i = 0; i < 4; i++) n.rights[1 + i] = onefloor();
    n.rights[V] = 1; n.rights[DIR] = 0;
    for (int d = 0; d < D; d++) { int ok; do { n.desk[d] = rnd(F * 9); ok = 1; for (int e = 0; e < d; e++) ok &= n.desk[e] != n.desk[d]; } while (!ok); n.on[d] = d + 1; }
    for (int i = D - 1; i; i--) { int j = rnd(i + 1); char t = n.on[i]; n.on[i] = n.on[j]; n.on[j] = t; }
    return n;
}
static void mutate(Net *n) {
    for (int c = 1 + rnd(3); c; c--) {
        int f = rnd(F), k = rnd(10);
        if (k < 2) { int r; do r = rnd(9); while (r % 3 == 2); n->gap[f][r] ^= 1; }
        else if (k < 5) n->ver[f][rnd(6)] = rnd(100) < 75 ? 1 + rnd(4) : rnd(2) ? 5 : 0;
        else if (k < 6) stairs(n, f);
        else if (k < 7) n->rights[1 + rnd(4)] = onefloor();
        else if (k < 9) { int d = rnd(D), w = rnd(F * 9), ok = 1; for (int e = 0; e < D; e++) ok &= n->desk[e] != w; if (ok) n->desk[d] = w; }
        else { int i = rnd(D), j = rnd(D); char t = n->on[i]; n->on[i] = n->on[j]; n->on[j] = t; }
    }
}
static void show(const Net *n, Res r) {
    printf("{\"v\":%.1f,\"swaps\":%d,\"states\":%d,\"held\":%d,\"travel\":%d,\"colours\":%d,\"dup\":%d,\"stuck\":%d,", r.v, r.swaps, r.states, r.held, r.travel, r.colours, r.dup, r.stuck);
    printf("\"gap\":["); for (int f = 0; f < F; f++) { printf("%s[", f ? "," : ""); for (int i = 0; i < 9; i++) printf("%s%d", i ? "," : "", n->gap[f][i]); printf("]"); }
    printf("],\"ver\":["); for (int f = 0; f < F; f++) { printf("%s[", f ? "," : ""); for (int i = 0; i < 6; i++) printf("%s%d", i ? "," : "", n->ver[f][i]); printf("]"); }
    printf("],\"lift\":[%d,%d,%d,%d],\"up\":[%d,%d,%d,%d],\"down\":[%d,%d,%d,%d],", n->lift[0], n->lift[1], n->lift[2], n->lift[3], n->up[0], n->up[1], n->up[2], n->up[3], n->down[0], n->down[1], n->down[2], n->down[3]);
    printf("\"rights\":[%d,%d,%d,%d,%d,%d],\"desk\":[%d,%d,%d,%d,%d],\"on\":[%d,%d,%d,%d,%d]}\n", n->rights[0], n->rights[1], n->rights[2], n->rights[3], n->rights[4], n->rights[5],
        n->desk[0], n->desk[1], n->desk[2], n->desk[3], n->desk[4], n->on[0], n->on[1], n->on[2], n->on[3], n->on[4]);
    fflush(stdout);
}
int main(int c, char **a) {
    srand48(atoi(a[1])); int secs = atoi(a[2]), target = atoi(a[3]); time_t t0 = time(0);
    init();
    while (time(0) - t0 < secs) {
        Net n = make(), best = n; Res r = solve(&n, 0, target), br = r;
        int IT = 5000;
        for (int i = 0; i < IT; i++) {
            Net m = n; mutate(&m); Res q = solve(&m, 0, target);
            if (q.v >= r.v || drand48() < exp((q.v - r.v) / (30. * (1 - (double)i / IT) + 1))) { n = m; r = q; if (r.v > br.v) { best = n; br = r; } }
            if ((i & 255) == 0 && time(0) - t0 > secs) break;
        }
        n = best; r = br = solve(&n, 1, target);
        for (int i = 0; i < 2500 && time(0) - t0 < secs; i++) {
            Net m = n; mutate(&m); Res q = solve(&m, 1, target);
            if (q.v >= r.v || drand48() < exp((q.v - r.v) / (8. * (1 - i / 2500.) + .5))) { n = m; r = q; if (r.v > br.v) { best = n; br = r; } }
        }
        br = solve(&best, 1, target); br.states = plen; show(&best, br);     /* states column: rooms walked through */
    }
}
