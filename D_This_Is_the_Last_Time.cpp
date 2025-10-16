#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Casino { ll l, r, re; };

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int n;
        ll k;
        cin >> n >> k;
        vector<Casino> v(n);
        for (int i = 0; i < n; ++i) cin >> v[i].l >> v[i].r >> v[i].re;
        sort(v.begin(), v.end(), [](const Casino &A, const Casino &B){
            return A.l < B.l;
        });

        set<pair<ll,int>> candidates; 
        priority_queue<ll, vector<ll>, greater<ll>> pq;
        unordered_set<ll> seen;
        seen.reserve(n*2 + 10);

        pq.push(k);
        seen.insert(k);
        ll ans = k;
        int idx = 0;

        while (!pq.empty()) {
            ll s = pq.top(); pq.pop();

            while (idx < n && v[idx].l <= s) {
                candidates.insert({v[idx].r, idx});
                ++idx;
            }

            auto it = candidates.lower_bound({s, -1});
            vector<int> remove_list;
            for (auto it2 = it; it2 != candidates.end(); ++it2) {
                remove_list.push_back(it2->second);
            }
            for (int id : remove_list) {
                candidates.erase({v[id].r, id});
                ll nv = v[id].re;
                if (!seen.count(nv)) {
                    seen.insert(nv);
                    pq.push(nv);
                    if (nv > ans) ans = nv;
                }
            }
        }

        cout << ans << '\n';
    }
    return 0;
}
