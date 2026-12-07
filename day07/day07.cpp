#include <bits/stdc++.h>

using namespace std;

using pairlong = pair<long long, long long>;

struct Rule {
    enum Kind { AT, OFFSET, BETWEEN } kind;
    pairlong v{};             
    string a, b;          
};

pairlong parsePair(const string& s){
    size_t comma = s.find(',');
    return {stoll(s.substr(0, comma)), stoll(s.substr(comma + 1))};
}


vector<pair<string, Rule>> parse(istream& in){
    vector<pair<string, Rule>> rrrrr;
    string line;
    while(getline(in, line)){
        stringstream ss(line);
        vector<string> w;
        for(string t; ss >> t; ) w.push_back(t);
        if(w.size() < 3 || w[1] != "is") continue;
        Rule r;
        if(w[2] == "at" && w.size() == 4){
            r.kind = Rule::AT; r.v = parsePair(w[3]);
        } else if(w[2] == "between" && w.size() == 6 && w[4] == "and"){
            r.kind = Rule::BETWEEN; r.a = w[3]; r.b = w[5];
        } else if(w.size() == 5 && w[3] == "from"){
            r.kind = Rule::OFFSET; r.v = parsePair(w[2]); r.a = w[4];
        }
        rrrrr.push_back({w[0], r});
    }
    return rrrrr;
}

unordered_map<string, pairlong> resolveAll(const vector<pair<string, Rule>>& rules){
    unordered_map<string, pairlong> known;
    for(bool changed = true; changed; ){
        changed = false;
        for(auto& [name, r] : rules){
            pairlong p;
            if(r.kind == Rule::AT) p = r.v;
            else if(r.kind == Rule::OFFSET){
                auto it = known.find(r.a);
                if(it == known.end()) continue;
                p = {it->second.first + r.v.first, it->second.second + r.v.second};
            } else {
                auto ia = known.find(r.a), ib = known.find(r.b);
                if(ia == known.end() || ib == known.end()) continue;
                long long sx = ia->second.first + ib->second.first;
                long long sy = ia->second.second + ib->second.second;
                p = {sx / 2, sy / 2};
            }
            auto [it, inserted] = known.emplace(name, p);
            if(inserted) changed = true;
        }
    }
    return known;
}

int main(int argc, char** argv){
    ifstream file(argc > 1 ? argv[1] : "input.txt");
    if(!file) { cerr << "no input file\n"; return 1; }
    auto known = resolveAll(parse(file));
    if(!known.count("SHOVEL")) { cerr << "SHOVEL can't be located\n"; return 1; }
    pairlong p = known["SHOVEL"];
    cout << "Part 1: " << p.first << "," << p.second << "\n";
    return 0;
}
