#include <bits/stdc++.h>

using namespace std;

/*
    [A]: appends A to the displayed value.
    [*A]: multiplies the displayed value by A.
    [/A]:  divides the displayed value by A, rounded down.
    [A->B]: replaces all instances of A in the displayed value with B. 
    [oct]:  octal representation.
    [bksp]: removes the rightmost digit 
    
*/

long long fromDigits(const string& s, long long limit){
    size_t i = s.find_first_not_of('0');
    if(i == string::npos) return 0;
    if(s.size() - i > 18) return -1;
    long long v = stoll(s.substr(i));
    return v > limit ? -1 : v;
}

long long press(const string& b, long long num, long long limit){
    if(b == "bksp") return num / 10;
    if(b == "oct"){
        string s;
        for(long long t = num; t > 0; t /= 8) s.insert(s.begin(), char('0' + t % 8));
        return fromDigits(s.empty() ? "0" : s, limit);
    }
    size_t pos = b.find("->");
    if(pos != string::npos){
        string A = b.substr(0, pos), B = b.substr(pos + 2), s = to_string(num), out;
        for(size_t i = 0; i < s.size();){
            if(s.compare(i, A.size(), A) == 0){ out += B; i += A.size(); }
            else out += s[i++];
        }
        return fromDigits(out, limit);
    }
    if(b[0] == '*'){
        long long A = stoll(b.substr(1));
        if(num != 0 && A > limit / num) return -1;
        return num * A;
    }
    if(b[0] == '/') return num / stoll(b.substr(1));
    return fromDigits(num == 0 ? b : to_string(num) + b, limit);   // append
}

// redid this to handel presses and 4 digit limit
long long microwave(const string& program, int presses, long long limit){
    vector<string> buttons;
    stringstream ss(program);
    string tok;
    while(ss >> tok) buttons.push_back(tok.substr(1, tok.size() - 2));
    
    set<long long> seen = {0}, zzz = {0};
    for(int p = 0; !zzz.empty() && (presses < 0 || p < presses); p++){
        set<long long> next;
        for(long long num : zzz)
            for(auto& b : buttons){
                long long r = press(b, num, limit);
                if(r >= 0 && !seen.count(r)) next.insert(r);
            }
        seen.insert(next.begin(), next.end());
        zzz = move(next);
    }

    long long sum = 0;
    for(long long n : seen) sum += n;
    return sum;
}

int main(int argc, char** argv){
    ifstream file(argc > 1 ? argv[1] : "input.txt");
    string program;
    getline(file, program);
    cout << "Part 1: " << microwave(program, 3, LLONG_MAX) << "\n";
    cout << "Part 2: " << microwave(program, -1, 9999) << "\n";
    return 0;
}
