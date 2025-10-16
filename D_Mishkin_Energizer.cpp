#include <bits/stdc++.h>
using namespace std;
 
bool balanced(const vector<char>& s) {
    int cnt[3] = {0,0,0};
    for (char c : s) {
        if(c=='L') cnt[0]++;
        else if(c=='I') cnt[1]++;
        else cnt[2]++;
    }
    return (cnt[0]==cnt[1] && cnt[1]==cnt[2]);
}
 
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin >> t;
    while(t--){
        int n; cin >> n;
        string str; cin >> str;
        if(n==1){
            cout << -1 << "\n";
            continue;
        }
        vector<char> s(str.begin(), str.end());
        vector<int> ops;
        auto countLetters = [&](const vector<char>& s) -> array<int,3> {
            array<int,3> cnt = {0,0,0};
            for(char c : s){
                if(c=='L') cnt[0]++;
                else if(c=='I') cnt[1]++;
                else cnt[2]++;
            }
            return cnt;
        };
        auto getMissing = [&](char a, char b) -> char {
            string all = "LIT";
            for(char c : all) if(c != a && c != b) return c;
            return 'X';
        };
        int limit = 2 * n, opCount = 0;
        bool progress = true;
        while(!balanced(s) && opCount < limit && progress){
            progress = false;
            auto cnt = countLetters(s);
            int mx = max({cnt[0], cnt[1], cnt[2]});
            for(int i = 0; i < (int)s.size() - 1; i++){
                if(s[i] == s[i+1]) continue;
                char missing = getMissing(s[i], s[i+1]);
                int idx = (missing=='L' ? 0 : (missing=='I' ? 1 : 2));
                if(cnt[idx] < mx){
                    int pos = i + 1;
                    s.insert(s.begin()+pos, missing);
                    ops.push_back(pos);
                    opCount++;
                    progress = true;
                    break;
                }
            }
        }
        if(balanced(s)){
            cout << ops.size() << "\n";
            for(auto op : ops) cout << op << "\n";
        } else cout << -1 << "\n";
    }
    return 0;
}
