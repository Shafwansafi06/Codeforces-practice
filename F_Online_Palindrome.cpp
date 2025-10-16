#include <bits/stdc++.h>
using namespace std;

vector<pair<int,int>> computeSwaps(string s) {
    int n = s.size();
    vector<pair<int,int>> swaps;
    vector<char> t(s.begin(), s.end());
    int l = 0, r = n - 1;
    while(l < r) {
        if(t[l] == t[r]) {
            l++; r--;
            continue;
        }
        int k = r;
        while(k > l && t[k] != t[l])
            k--;
        if(k == l) { 
            swaps.push_back({l, l+1});
            swap(t[l], t[l+1]);
        } else {
            for (int i = k; i < r; i++){
                swaps.push_back({i, i+1});
                swap(t[i], t[i+1]);
            }
            l++; r--;
        }
    }
    return swaps;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    cin >> n;
    string s;
    cin >> s;
    
    vector<pair<int,int>> moves = computeSwaps(s);
    int m = moves.size();
    
    int extra = n - m;
    for (int i = 0; i < extra; i++){
        cout << "0 0" << "\n";
        cout.flush();
    }

    for (auto &p: moves){
        cout << p.first+1 << " " << p.second+1 << "\n";
        cout.flush();
    }
    
    return 0;
}
