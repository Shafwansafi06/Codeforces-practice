#include <bits/stdc++.h>
using namespace std;

struct PairHash {
    size_t operator()(const pair<int,int>& p) const {
        return ((size_t)p.first) ^ (((size_t)p.second) << 32);
    }
};
 
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vector<int> a(n), b(n);
        for (int i = 0; i < n; i++){
            cin >> a[i];
        }
        for (int i = 0; i < n; i++){
            cin >> b[i];
        }

        vector<int> symmetric;
        unordered_map<pair<int,int>, vector<int>, PairHash> mp;
        for (int i = 0; i < n; i++){
            if(a[i] == b[i]){
                symmetric.push_back(i);
            } else {
                mp[{a[i], b[i]}].push_back(i);
            }
        }
 
        bool possible = true;
        vector<pair<int,int>> pairedNonSym;
        for(auto &entry : mp){
            auto key = entry.first; 
            if(key.first > key.second) continue;
            vector<int>& list1 = mp[{key.first, key.second}];
            vector<int>& list2 = mp[{key.second, key.first}];
            if(list1.size() != list2.size()){
                possible = false;
                break;
            }
            for (size_t i = 0; i < list1.size(); i++){
                pairedNonSym.push_back({ list1[i], list2[i] });
            }
        }
 
        if(!possible){
            cout << -1 << "\n";
            continue;
        }

        int leftover = -1;
        if(n % 2 == 1){
            if(symmetric.empty()){
                possible = false;
            } else {
                leftover = symmetric.back();
                symmetric.pop_back();
            }
        }
 
        if(!possible){
            cout << -1 << "\n";
            continue;
        }

        vector<pair<int,int>> pairedSym;
        sort(symmetric.begin(), symmetric.end());
        for (int i = 0; i + 1 < (int)symmetric.size(); i += 2){
            pairedSym.push_back({ symmetric[i], symmetric[i+1] });
        }

        vector<int> target(n, -1);
        int L = 0, R = n - 1;
        for(auto &pr : pairedNonSym){
            target[L] = pr.first;
            target[R] = pr.second;
            L++;
            R--;
        }

        for(auto &pr : pairedSym){
            target[L] = pr.first;
            target[R] = pr.second;
            L++;
            R--;
        }

        if(n % 2 == 1){
            target[n/2] = leftover;
        }

        bool valid = true;
        for (int i = 0; i < n; i++){
            if(a[target[i]] != b[target[n-1-i]]){
                valid = false;
                break;
            }
        }
        if(!valid){
            cout << -1 << "\n";
            continue;
        }
 
        vector<int> current(n);
        for (int i = 0; i < n; i++){
            current[i] = i;
        }

        vector<int> pos(n);
        for (int i = 0; i < n; i++){
            pos[current[i]] = i;
        }
 
        vector<pair<int,int>> ops;
        for (int i = 0; i < n; i++){
            if(current[i] == target[i]) continue;
            int j = pos[target[i]];
            swap(current[i], current[j]);
            pos[current[i]] = i;
            pos[current[j]] = j;
            ops.push_back({i, j});
        }
        if(ops.size() > (size_t)n){
            cout << -1 << "\n";
        } else {
            cout << ops.size() << "\n";
            for(auto &p: ops){
                cout << p.first + 1 << " " << p.second + 1 << "\n";
            }
        }
    }
    return 0;
}
