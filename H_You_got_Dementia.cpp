#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Query { int l, r, k, idx; ll ord; };
 
inline ll hilbertOrder(int x, int y, int pow, int rotate) {
    if(pow == 0) return 0;
    int hpow = 1 << (pow - 1);
    int seg = (x < hpow ? (y < hpow ? 0 : 3) : (y < hpow ? 1 : 2));
    seg = (seg + rotate) & 3;
    static const int rotateDelta[4] = {3, 0, 0, 1};
    int nx = x & (hpow - 1), ny = y & (hpow - 1);
    int nrot = (rotate + rotateDelta[seg]) & 3;
    ll subSquareSize = ll(1) << (2 * pow - 2);
    ll ans = seg * subSquareSize;
    ll add = hilbertOrder(nx, ny, pow - 1, nrot);
    ans += (seg == 1 || seg == 2) ? add : (subSquareSize - add - 1);
    return ans;
}
 
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n,q; cin >> n >> q;
    vector<int> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    vector<Query> Q(q);
    int maxCoord = n;
    int pow = 0; while((1 << pow) < maxCoord) pow++;
    for (int i = 0; i < q; i++){
        int l,r,k; cin >> l >> r >> k;
        Q[i] = {l-1, r-1, k, i, hilbertOrder(l-1, r-1, pow, 0)};
    }
    sort(Q.begin(), Q.end(), [](const Query &A, const Query &B){ return A.ord < B.ord; });
    const int MAX_A = 2000000;
    vector<int> freq(MAX_A+1, 0), freqCount(n+1, 0);
    int distinct = 0, cl = 0, cr = -1;
    vector<int> ans(q);
    for(auto &qu: Q){
        while(cr < qu.r){
            int idx = ++cr, val = a[idx];
            int old = freq[val], nw = old+1; freq[val] = nw;
            if(old==0) distinct++; else freqCount[old]--;
            freqCount[nw]++;
        }
        while(cr > qu.r){
            int idx = cr--, val = a[idx];
            int old = freq[val], nw = old-1; freq[val] = nw;
            freqCount[old]--; if(nw==0) distinct--; else freqCount[nw]++;
        }
        while(cl < qu.l){
            int idx = cl++, val = a[idx];
            int old = freq[val], nw = old-1; freq[val] = nw;
            freqCount[old]--; if(nw==0) distinct--; else freqCount[nw]++;
        }
        while(cl > qu.l){
            int idx = --cl, val = a[idx];
            int old = freq[val], nw = old+1; freq[val] = nw;
            if(old==0) distinct++; else freqCount[old]--;
            freqCount[nw]++;
        }
        int k = qu.k;
        int cntK = (k<=n? freqCount[k] : 0);
        ans[qu.idx] = distinct - cntK;
    }
    for(auto v: ans) cout << v << "\n";
    return 0;
}
