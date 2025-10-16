#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    vector<int> a(n+1);
    for(int i=1;i<=n;i++) cin >> a[i];
    const int R = 4096;
    const long long NEG = -1000000000000000000LL;
    vector<vector<int>> nxt(n+2);
    for(int i=1;i<=n;i++){
        for(int j=1;j<i;j++){
            if(std::gcd(i,j)!=1 && i+j <= n+1){
                nxt[i].push_back(i+j);
            }
        }
    }
    static long long dp[505][4096], bestArr[505][4096];
    for(int r=0;r<R;r++){
        dp[n+1][r] = 0;
    }
    for(int i = n; i >= 1; i--){
        if(!nxt[i].empty()){
            for(int r = 0; r < R; r++){
                bestArr[i][r] = NEG;
            }
            for(auto x : nxt[i]){
                for(int r = 0; r < R; r++){
                    bestArr[i][r] = max(bestArr[i][r], dp[x][r]);
                }
            }
        }
        for(int r = 0; r < R; r++){
            long long skip = dp[i+1][r];
            long long cand = NEG;
            if(r >= a[i]){
                int nr = r ^ a[i];
                if(!nxt[i].empty()){
                    cand = nr + bestArr[i][nr];
                } else {
                    cand = nr;
                }
            }
            dp[i][r] = max(skip, cand);
        }
    }
    long long scoreJ = dp[1][3797];
    long long scoreT = dp[1][3892];
    if(scoreJ > scoreT) cout << "JIANGLY";
    else if(scoreT > scoreJ) cout << "TOURIST";
    else cout << "DRAW";
    return 0;
}
