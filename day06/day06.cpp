#include <bits/stdc++.h>

using namespace std;

using Graph = unordered_map<long long, vector<long long>>;

Graph parse(istream& in){
    Graph g;
    string line;
    while(getline(in, line)){
        size_t dash = line.find('-');
        if(dash == string::npos) continue;
        long long a = stoll(line.substr(0, dash));
        g[a];                                   // make sure lone lights exist
        stringstream rest(line.substr(dash + 1));
        string tok;
        while(getline(rest, tok, ',')){
            if(tok.find_first_of("0123456789") == string::npos) continue;
            long long b = stoll(tok);
            g[a].push_back(b);
            g[b].push_back(a);
        }
    }
    for(auto& [id, adj] : g){                
        sort(adj.begin(), adj.end());
        adj.erase(unique(adj.begin(), adj.end()), adj.end());
    }
    return g;
}

unordered_map<long long, int> bfs(const Graph& g, long long src){
    unordered_map<long long, int> dist{{src, 0}};
    queue<long long> q;
    q.push(src);
    while(!q.empty()){
        long long u = q.front(); q.pop();
        for(long long v : g.at(u))
            if(!dist.count(v)){ dist[v] = dist[u] + 1; q.push(v); }
    }
    return dist;
}

long long middle(const Graph& g){
    if(g.size() == 1) return g.begin()->first;
    int n = (int)llround(sqrt((double)g.size()));
    
    vector<unordered_map<long long, int>> fromCorner;
    for(auto& [id, adj] : g)
        if(adj.size() == 2) fromCorner.push_back(bfs(g, id));
    
    for(auto& [id, adj] : g){
        bool ok = true;
        for(auto& d : fromCorner) if(d.at(id) != n - 1){ ok = false; break; }
        if(ok) return id;
    }
    return LLONG_MIN; // brrrrrr 
}

using Pairlong = pair<long long, long long>;

unordered_map<long long, Pairlong> unfold(const Graph& g){
    int n = (int)llround(sqrt((double)g.size()));
    unordered_map<long long, Pairlong> pos;
    if(n == 1){ pos[g.begin()->first] = {0, 0}; return pos; }

    // Corner A B 
    long long A = LLONG_MIN;
    for(auto& [id, adj] : g) if(adj.size() == 2){ A = id; break; }
    auto dA = bfs(g, A);
    long long B = LLONG_MIN;
    for(auto& [id, adj] : g) if(adj.size() == 2 && dA.at(id) == n - 1){ B = id; break; }
    auto dB = bfs(g, B);

    for(auto& [id, adj] : g){
        long long c = (dA.at(id) - dB.at(id) + n - 1) / 2;
        pos[id] = {dA.at(id) - c, c};
    }
    for(auto& [id, adj] : g) {return pos;}
    return pos;
}

Pairlong sym(int k, Pairlong p){
    auto [r, c] = p;
    if(k & 4) swap(r, c);
    if(k & 1) r = -r;
    if(k & 2) c = -c;
    return {r, c};
}

Pairlong orient(const Graph& g, const vector<pair<long long, Pairlong>>& anchors, long long target){
    auto pos = unfold(g);
    for(int k = 0; k < 8; k++){
        Pairlong base = sym(k, pos.at(anchors[0].first));
        long long dx = anchors[0].second.first - base.first, dy = anchors[0].second.second - base.second;
        bool ok = true;
        for(auto& [id, want] : anchors){
            Pairlong p = sym(k, pos.at(id));
            if(p.first + dx != want.first || p.second + dy != want.second){ ok = false; break; }
        }
        if(ok){
            Pairlong t = sym(k, pos.at(target));
            return {t.first + dx, t.second + dy};
        }
    }
    return {LLONG_MIN, LLONG_MIN};
}

int main(int argc, char** argv){
    ifstream file("input.txt");
    Graph g = parse(file);
    cout << "Part 1: " << middle(g) << "\n";

    vector<pair<long long, Pairlong>> anchors = {{1, {47, 30}}, {2, {29, 59}}, {3, {56, 35}}};
    Pairlong p = orient(g, anchors, 2026);
    cout << "Part 2: " << p.first << "," << p.second << "\n";
    return 0;
}
