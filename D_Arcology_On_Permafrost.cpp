#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<int> a(n, 1e9); 

    int L = n - m * k;
    int x = min(k, L); 

    for (int num = 0; num < x; ++num) {
        int current_pos = num;
        for (int cnt = 0; cnt < m + 1; ++cnt) {
            if (current_pos >= n) break;
            a[current_pos] = num;
            current_pos += k;
        }
    }

    for (int i = 0; i < n; ++i) {
        if (a[i] == 1e9) {
            a[i] = x;
        }
    }

    for (int val : a) {
        cout << val << " ";
    }
    cout << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}