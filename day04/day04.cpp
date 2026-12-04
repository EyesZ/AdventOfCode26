#include <bits/stdc++.h>

using namespace std;

auto color_swap(char c) {
    switch (c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
    }
    return -1;
}
// tape = "roygbv";
long long selfOverlap(const vector<uint64_t>& M, int W, int d) {
    int q = d >> 6, s = d & 63;
    long long cnt = 0;
    if (s == 0) {
        for (int j = 0; j + q < W; ++j)
            cnt += M[j] & M[j + q];
    } else {
        for (int j = 0; j + q < W; ++j) {
            uint64_t hi = (j + q + 1 < W) ? M[j + q + 1] : 0ULL;
            uint64_t shifted = (M[j + q] >> s) | (hi << (64 - s));
            cnt += M[j] & shifted;
        }
    }
    return cnt;
}
//funtion so devious copilot didnt do the documentation
int minInstructions(const string& bc) {
    int n = (int)bc.size();
    if (n == 0) return 0;
    int W = (n + 63) / 64;

    vector<vector<uint64_t>> col(6, vector<uint64_t>(W, 0));
    vector<uint64_t> known(W, 0);
    for (int i = 0; i < n; ++i) {
        int c = color_swap(bc[i]);
        if (c < 0) continue;
        col[c][i >> 6] |= 1ULL << (i & 63);
        known[i >> 6] |= 1ULL << (i & 63);
    }

    vector<char> conflict(n, 0);
    for (int d = 1; d < n; ++d) {
        long long aligned = selfOverlap(known, W, d), same = 0;
        for (int c = 0; c < 6; ++c) same += selfOverlap(col[c], W, d);
        if (aligned > same) conflict[d] = 1;
    }

    for (int L = 1; L <= n; ++L) {
        bool ok = true;
        for (int d = L; d < n; d += L)
            if (conflict[d]) {
                ok = false;
                break;
            }
        if (ok) return L;
    }
    return n;  // unreachable for n >= 1
}

int main() {
    ifstream file("input.txt");
    string line;
    long long total = 0;

    string giant;

    while (getline(file, line)) {
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n'))
            line.pop_back();
        if (!line.empty()) {
            total += minInstructions(line);
            giant += line;
        }
    }

    cout << "Result Part 1: " << total << "\n";
    cout << "Result Part 2: " << minInstructions(giant) << "\n";
    return 0;
}
