#include <bits/stdc++.h>
using namespace std;
 
typedef long long ll;
 
const int MOD = 998244353;

ll modexp(ll base, ll exp, ll m) {
    ll res = 1 % m;
    base %= m;
    while(exp > 0){
        if(exp & 1) res = (res * base) % m;
        base = (base * base) % m;
        exp >>= 1;
    }
    return res;
}
 
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t;
    cin >> t;
    
    const int MAX = 500000;
    vector<ll> fact(MAX+1), invFact(MAX+1);
    fact[0] = 1;
    for (int i = 1; i <= MAX; i++){
        fact[i] = (fact[i-1] * i) % MOD;
    }
    invFact[MAX] = modexp(fact[MAX], MOD-2, MOD);
    for (int i = MAX; i >= 1; i--){
        invFact[i-1] = (invFact[i] * i) % MOD;
    }
    
    while(t--){
        vector<int> c(26);
        int total = 0;
        for (int i = 0; i < 26; i++){
            cin >> c[i];
            total += c[i];
        }
        
        int oddCount = (total + 1) / 2;
        int evenCount = total / 2;

        vector<ll> dp(oddCount+1, 0);
        dp[0] = 1;
        for (int i = 0; i < 26; i++){
            if(c[i] > 0){
                for (int s = oddCount; s >= c[i]; s--){
                    dp[s] = (dp[s] + dp[s - c[i]]) % MOD;
                }
            }
        }
 
        ll waysPartition = dp[oddCount]; 

        ll arrangements = (fact[oddCount] * fact[evenCount]) % MOD;
        for (int i = 0; i < 26; i++){
            arrangements = (arrangements * invFact[c[i]]) % MOD;
        }
 
        ll ans = (waysPartition * arrangements) % MOD;
        cout << ans % MOD << "\n";
    }
    return 0;
}
