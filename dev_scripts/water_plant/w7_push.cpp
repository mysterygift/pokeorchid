// W7: pushing puzzles (Unit 2's pallets, the hold's crates), as w7_push.py, fast enough to search layouts with.
// clang++ -O2 -std=c++17 -o w7_push w7_push.cpp
// stdin: rows of the room ('#' solid, '.' floor, 'P' pallet, 'E' way out, 'x' floor no pallet may be pushed onto, 'G' goal, '@' start),
// then a blank line. A way out takes no pallets either.
// stdout: "pushes N states S trapped T dead D" and then the pushes, one "x y dir" a line. -1 pushes if the goal can't be reached.
// Rooms keep coming until end of input, so a search can send many. A room over the state limit answers "capped".
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <unordered_map>
#include <iostream>
#include <algorithm>
using namespace std;

static int W, H;
static vector<char> wall, ex, nop;
static int goal, start;
static const int DX[4] = {0, 0, -1, 1}, DY[4] = {-1, 1, 0, 0};
static const char *NAME[4] = {"up", "down", "left", "right"};

struct St { vector<unsigned short> pal; int at; };       // pallets sorted, the player's lowest reachable square
static string key(const vector<unsigned short> &p, int at)
{
    string s;
    for (auto c : p) { s.push_back((char)c); s.push_back((char)(c >> 8)); }
    s.push_back((char)at); s.push_back((char)(at >> 8));
    return s;
}

static void flood(const vector<unsigned short> &pal, int from, vector<char> &seen)
{
    vector<char> occ(W * H, 0);
    for (auto c : pal) occ[c] = 1;
    seen.assign(W * H, 0);
    vector<int> todo{from};
    seen[from] = 1;
    while (!todo.empty()) {
        int c = todo.back(); todo.pop_back();
        int x = c % W, y = c / W;
        for (int d = 0; d < 4; d++) {
            int nx = x + DX[d], ny = y + DY[d];
            if (nx < 0 || ny < 0 || nx >= W || ny >= H) continue;
            int n = ny * W + nx;
            if (wall[n] || occ[n] || seen[n]) continue;
            seen[n] = 1; todo.push_back(n);
        }
    }
}

int main(int argc, char **argv)
{
    size_t limit = argc > 1 ? atol(argv[1]) : 2000000;
    string line;
    while (true) {
        vector<string> rows;
        while (getline(cin, line) && !line.empty()) rows.push_back(line);
        if (rows.empty()) { if (!cin) break; else continue; }
        H = rows.size(); W = rows[0].size();
        wall.assign(W * H, 0); ex.assign(W * H, 0); nop.assign(W * H, 0); goal = start = -1;
        vector<unsigned short> pal;
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) {
            char c = rows[y][x]; int i = y * W + x;
            if (c == '#') wall[i] = 1;
            else if (c == 'P') pal.push_back(i);
            else if (c == 'E') { ex[i] = nop[i] = 1; if (start < 0) start = i; }
            else if (c == 'x') nop[i] = 1;
            else if (c == 'G') goal = i;
            else if (c == '@') start = i;
        }
        for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) if (rows[y][x] == '@') start = y * W + x;
        sort(pal.begin(), pal.end());
        vector<St> st; vector<int> parent, how; vector<vector<int>> succ;
        unordered_map<string, int> id;
        vector<char> seen;
        flood(pal, start, seen);
        int lo = find(seen.begin(), seen.end(), 1) - seen.begin();
        st.push_back({pal, lo}); parent.push_back(-1); how.push_back(0); succ.emplace_back();
        id[key(pal, lo)] = 0;
        vector<char> win, out;
        bool capped = false;
        for (size_t q = 0; q < st.size(); q++) {
            St s = st[q];
            flood(s.pal, s.at, seen);
            win.push_back(goal >= 0 && seen[goal]);
            char o = 0;
            for (int i = 0; i < W * H; i++) if (seen[i] && ex[i]) { o = 1; break; }
            out.push_back(o);
            for (size_t k = 0; k < s.pal.size(); k++) {
                int p = s.pal[k], x = p % W, y = p / W;
                for (int d = 0; d < 4; d++) {
                    int sx = x - DX[d], sy = y - DY[d], tx = x + DX[d], ty = y + DY[d];
                    if (sx < 0 || sy < 0 || sx >= W || sy >= H || tx < 0 || ty < 0 || tx >= W || ty >= H) continue;
                    int sc = sy * W + sx, tc = ty * W + tx;
                    if (!seen[sc] || wall[tc] || nop[tc] || binary_search(s.pal.begin(), s.pal.end(), (unsigned short)tc)) continue;
                    vector<unsigned short> np = s.pal; np[k] = tc; sort(np.begin(), np.end());
                    vector<char> r2; flood(np, p, r2);
                    int l2 = find(r2.begin(), r2.end(), 1) - r2.begin();
                    string kk = key(np, l2);
                    auto it = id.find(kk);
                    int n;
                    if (it == id.end()) {
                        if (st.size() >= limit) { capped = true; continue; }
                        n = st.size(); id[kk] = n; st.push_back({np, l2}); parent.push_back(q); how.push_back(p * 4 + d); succ.emplace_back();
                    } else n = it->second;
                    succ[q].push_back(n);
                }
            }
        }
        if (capped) { printf("capped %zu\n\n", st.size()); fflush(stdout); continue; }
        size_t N = st.size();
        vector<vector<int>> pred(N);
        for (size_t i = 0; i < N; i++) for (int j : succ[i]) pred[j].push_back(i);
        auto back = [&](vector<char> good) {
            vector<int> todo; for (size_t i = 0; i < N; i++) if (good[i]) todo.push_back(i);
            while (!todo.empty()) { int k = todo.back(); todo.pop_back(); for (int p : pred[k]) if (!good[p]) { good[p] = 1; todo.push_back(p); } }
            size_t bad = 0; for (size_t i = 0; i < N; i++) bad += !good[i]; return bad;
        };
        size_t trapped = back(out), dead = back(win);
        int w = -1;
        for (size_t i = 0; i < N; i++) if (win[i]) { w = i; break; }       // first found in BFS order: fewest pushes
        vector<int> path;
        for (int k = w; k > 0; k = parent[k]) path.push_back(how[k]);
        reverse(path.begin(), path.end());
        printf("pushes %d states %zu trapped %zu dead %zu\n", w < 0 ? -1 : (int)path.size(), N, trapped, dead);
        for (int h : path) printf("%d %d %s\n", (h / 4) % W, (h / 4) / W, NAME[h % 4]);
        printf("\n");
        fflush(stdout);
    }
}
