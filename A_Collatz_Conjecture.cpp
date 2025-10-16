#include <bits/stdc++.h>
using namespace std;
using ll = long long;

bool dfs(int steps, ll cur, ll &answer) {
    if (steps == 0) {
        answer = cur;
        return true;
    }
    if ((cur - 1) % 3 == 0) {
        ll prev = (cur - 1) / 3;
        if (prev > 0 && (prev % 2 == 1)) {
            if (dfs(steps - 1, prev, answer)) return true;
        }
    }
    if (dfs(steps - 1, cur * 2LL, answer)) return true;

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        int k; ll x;
        cin >> k >> x;
        ll ans = -1;
        dfs(k, x, ans);
        cout << ans << '\n';
    }
    return 0;
}
