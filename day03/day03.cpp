#include <bits/stdc++.h>
using namespace std;

// Max grid width (columns). AoC maps are small; 2048 is plenty.
static const int MAXW = 2048;

// --- Brute force ---------------------------------------------------------
// For every tree used as the TOP-LEFT corner, grow a square of side s and
// test the other three corners. A square of side s has corners:
//   (r,c)  (r,c+s)  (r+s,c)  (r+s,c+s)
// Complexity: O(R * C * min(R,C)).
long long countBrute(const vector<string>& g) {
    int R = (int)g.size();
    int C = R ? (int)g[0].size() : 0;
    long long total = 0;
    for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c)
            if (g[r][c] == '#')
                for (int s = 1; r + s < R && c + s < C; ++s)
                    if (g[r][c + s] == '#' && g[r + s][c] == '#' && g[r + s][c + s] == '#')
                        ++total;
    return total;
}

// --- Optimal (bitset) ----------------------------------------------------
// Same idea, reframed: fix the two horizontal edges (rows r1 < r2). Their
// vertical gap d = r2 - r1 IS the side length, so the two vertical edges must
// also be d apart. A square exists at left column c iff both rows have a tree
// at c AND at c+d.
//   common = row[r1] & row[r2]   -> columns where BOTH rows have a tree
//   common & (common >> d)       -> columns c with a tree at c and at c+d
// popcount of that = squares with this top/bottom pair. Doing 64 columns per
// machine word makes this ~64x faster. Complexity: O(R^2 * C / 64).
long long countFast(const vector<string>& g) {
    int R = (int)g.size();
    int C = R ? (int)g[0].size() : 0;
    assert(C <= MAXW && "grid wider than MAXW; raise the limit");

    vector<bitset<MAXW>> row(R);
    for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c)
            if (g[r][c] == '#')
                row[r].set(c);

    long long total = 0;
    for (int r1 = 0; r1 < R; ++r1)
        for (int r2 = r1 + 1; r2 < R; ++r2) {
            int d = r2 - r1;
            bitset<MAXW> common = row[r1] & row[r2];
            total += (common & (common >> d)).count();
        }
    return total;
}

// --- Part 2: squares at ANY rotation -------------------------------------
// Part 1 only counted axis-aligned squares. Now tilted ones count too.
// A square is fixed by one edge: take an ordered pair of trees A->B with
// v = B - A = (dr,dc). Rotate v by 90 deg to perp = (-dc, dr) and build the
// square on the +perp side:
//   A=(r,c)              B=(r+dr, c+dc)
//   D=(r-dc, c+dr)       C=(r+dr-dc, c+dc+dr)
// Count it when B, C, D are all trees (A already is). Axis-aligned squares are
// just the v=(0,s) case, so this counts ALL squares, not an add-on to Part 1.
// Every square is generated once from each of its 4 corners as A (same
// rotational sense), so the answer is total / 4.
// Complexity: O(T^2), T = number of trees.
long long countRotated(const vector<string>& g) {
    int R = (int)g.size();
    int C = R ? (int)g[0].size() : 0;

    vector<pair<int,int>> trees;
    for (int r = 0; r < R; ++r)
        for (int c = 0; c < C; ++c)
            if (g[r][c] == '#') trees.push_back({r, c});

    auto isTree = [&](int r, int c) {
        return r >= 0 && r < R && c >= 0 && c < C && g[r][c] == '#';
    };

    long long total = 0;
    for (auto& a : trees)
        for (auto& b : trees) {
            if (a == b) continue;
            int dr = b.first - a.first, dc = b.second - a.second;
            // B is b (a tree by construction); check D and C.
            if (isTree(a.first - dc, a.second + dr) &&
                isTree(b.first - dc, b.second + dr))
                ++total;
        }
    return total / 4;
}

int main() {
    ifstream file("input.txt");
    vector<string> g;
    string line;
    while (getline(file, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n'))
            line.pop_back();
        if (!line.empty()) g.push_back(line);
    }

    long long brute = countBrute(g);
    long long fast  = countFast(g);
    if (brute != fast)
        cerr << "MISMATCH: brute=" << brute << " fast=" << fast << "\n";

    cout << "Result Part 1: " << fast << "\n";
    cout << "Result Part 2: " << countRotated(g) << "\n";
    return 0;
}
