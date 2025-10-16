#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; 
    if(!(cin >> T)) return 0;
    while (T--) {
        int n; cin >> n;
        vector<int> b(n);
        for (int i = 0; i < n; ++i) cin >> b[i];
        vector<vector<int>> pos(n+1);
        for (int i = 0; i < n; ++i) {
            pos[b[i]].push_back(i);
        }
        bool ok = true;
        vector<int> a(n, -1);
        int next_id = 1;
        for (int v = 1; v <= n; ++v) {
            int cnt = (int)pos[v].size();
            if (cnt == 0) continue;
            if (cnt % v != 0) { ok = false; break; }
            for (int start = 0; start < cnt; start += v) {
                for (int j = 0; j < v; ++j) {
                    a[pos[v][start + j]] = next_id;
                }
                ++next_id;
            }
        }
        if (!ok) {
            cout << -1 << '\n';
        } else {
            for (int i = 0; i < n; ++i) {
                if (i) cout << ' ';
                cout << a[i];
            }
            cout << '\n';
        }
    }
    return 0;
}
