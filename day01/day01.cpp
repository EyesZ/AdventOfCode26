#include <bits/stdc++.h>

using namespace std;

int main(){
    long long result1, result2;
    int num ;

    unordered_map<int, int> listIDs;

    while(cin >> num){
        listIDs[num]++;
    }   

    vector<pair<int, int>> v(listIDs.begin(), listIDs.end());
    sort(v.begin(), v.end(), [](const auto& a, const auto& b){return a.second > b.second;});
    result1 = v[0].first *v[1].first *v[2].first;
    cout << "Result Part 1: " << result1 << "\n";

    const size_t n = v.size()-1 ;
    result2 = v[n].first *v[n-1].first *v[n-2].first;
    cout << "Result Part 2: " << result2 << "\n";
    return 0;
}