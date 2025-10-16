#include <bits/stdc++.h>
using namespace std;
 
typedef long long ll;

int M = 31;
vector<ll> zebra;

void precomputeZebra(){
    zebra.resize(M);
    ll a = 1;
    for (int i = 0; i < M; i++){
        zebra[i] = a;
        a = 4 * a + 1; 
    }
}

vector<int> getRep(ll X) {
    vector<int> rep(M, 0);
    for (int pos = M-1; pos >= 0; pos--){
        int d = (int)(X / zebra[pos]);
        if(d > 4) d = 4; 
        rep[M-1 - pos] = d;
        X -= (ll)d * zebra[pos];
    }
    return rep;
}

long long memo[40][130][2][2];
bool seen[40][130][2][2];
 
ll dp_func (int pos, int sum, int tight, int forced, const vector<int>& rep, int target) {
    if(pos == M) {
        return (sum == target) ? 1LL : 0LL;
    }
    if(seen[pos][sum][tight][forced])
        return memo[pos][sum][tight][forced];
    seen[pos][sum][tight][forced] = true;
    ll res = 0;
    int limit = (tight ? rep[pos] : 4);
 
    if(forced == 1) {
        int d = 0;
        int ntight = (tight && (d == limit)) ? 1 : 0;
        res = dp_func(pos+1, sum + d, ntight, 1, rep, target);
    } else {
        for (int d = 0; d <= limit; d++){
            if(sum + d > target) break;
            int ntight = (tight && (d == limit)) ? 1 : 0;
            int nforced = forced;
            if(d == 4 && pos < M-1) nforced = 1;
            res += dp_func(pos+1, sum + d, ntight, nforced, rep, target);
        }
    }
    memo[pos][sum][tight][forced] = res;
    return res;
}

ll countUpTo(ll X, int target) {
    if(X < 0) return 0;
    vector<int> rep = getRep(X);
    memset(seen, 0, sizeof(seen));
    return dp_func(0, 0, 1, 0, rep, target);
}
 
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    precomputeZebra();
    
    int t;
    cin >> t;
    while(t--){
        ll l, r, k_ll;
        cin >> l >> r >> k_ll;
        if(k_ll > 4LL * M){
            cout << 0 << "\n";
            continue;
        }
        int k = (int) k_ll;
        ll ans = countUpTo(r, k) - countUpTo(l - 1, k);
        cout << ans << "\n";
    }
    return 0;
}
