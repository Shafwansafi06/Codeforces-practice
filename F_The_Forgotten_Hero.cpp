#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 998244353;
ll cd(__int128 a, __int128 b){ return (long long)((a + b - 1) / b); }
ll fd(__int128 a, __int128 b){ return (long long)(a / b); }
int main(){
 ios::sync_with_stdio(false);
 cin.tie(nullptr);
 int t; cin >> t;
 while(t--){
  ll x, l, r; cin >> x >> l >> r;
  if(x <= 2){ cout << -1 << "\n"; continue; }
  __int128 L = 1, R = (x - 1) / 2;
  ll s = 0, c = 1, d = 0;
  bool fnd = false;
  auto addI = [&](ll a, ll b, ll c){
   ll Lc = max(a, l), Rc = min(b, r);
   if(Lc <= Rc){
    ll cnt = (Rc - Lc + 1) % MOD;
    s = (s + (cnt * (c % MOD)) % MOD) % MOD;
   }
  };
  addI((ll)L, (ll)R, c);
  if(l >= (ll)L && l <= (ll)R){ fnd = true; d = c; }
  while(R < r){
   __int128 nL = cd((__int128)2 * x * L - x, 2);
   __int128 nR = fd((__int128)2 * x * (R + 1) - x - 1, 2);
   if(nL > nR) break;
   L = nL; R = nR;
   c++;
   addI((ll)L, (ll)R, c);
   if(!fnd && l >= (ll)L && l <= (ll)R){ fnd = true; d = c; }
   if((ll)L > r) break;
  }
  ll ans = (s + d) % MOD;
  cout << ans % MOD << "\n";
 }
 return 0;
}
