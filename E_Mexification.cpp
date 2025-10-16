#include <bits/stdc++.h>
using namespace std;
using ll = long long;

vector<int> apply_op(const vector<int>& a) {
    int n = (int)a.size();
    vector<int> cnt(n + 1, 0);
    for (int x : a) {
        if (0 <= x && x <= n) cnt[x]++;
    }
    int mex = 0;
    while (mex <= n && cnt[mex] > 0) ++mex;

    vector<int> b(n);
    for (int i = 0; i < n; ++i) {
        int x = a[i];
        if (0 <= x && x <= n && cnt[x] >= 2) {
            b[i] = mex;
        } else {
            if (x < mex) b[i] = x;  
            else b[i] = mex;         
        }
    }
    return b;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        long long k;
        cin >> n >> k;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        if (k == 0) {
            ll s = 0;
            for (int x : a) s += x;
            cout << s << '\n';
            continue;
        }

        vector<int> a1 = apply_op(a);
        if (k == 1) {
            ll s = 0;
            for (int x : a1) s += x;
            cout << s << '\n';
            continue;
        }

        vector<int> a2 = apply_op(a1);
        if (a1 == a2) {
            ll s = 0;
            for (int x : a1) s += x;
            cout << s << '\n';
        } else {
            if (k % 2 == 1) {
                ll s = 0;
                for (int x : a1) s += x;
                cout << s << '\n';
            } else {
                ll s = 0;
                for (int x : a2) s += x;
                cout << s << '\n';
            }
        }
    }
    return 0;
}
