#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9+7;

vector<int> fact, inv_fact;

int binpow(int a, int b) {
    int res = 1;
    while (b > 0) {
        if (b & 1) res = 1LL * res * a % MOD;
        a = 1LL * a * a % MOD;
        b >>= 1;
    }
    return res;
}

void precompute(int n) {
    fact.resize(n+1);
    inv_fact.resize(n+1);
    fact[0] = 1;
    for (int i = 1; i <= n; ++i) {
        fact[i] = 1LL * fact[i-1] * i % MOD;
    }
    inv_fact[n] = binpow(fact[n], MOD-2);
    for (int i = n-1; i >= 0; --i) {
        inv_fact[i] = 1LL * inv_fact[i+1] * (i+1) % MOD;
    }
}

int comb(int a, int b) {
    if (a < 0 || b < 0 || a < b) return 0;
    return 1LL * fact[a] * inv_fact[b] % MOD * inv_fact[a - b] % MOD;
}

int solve_case(int n, vector<int>& a) {
    vector<int> fixed;
    vector<bool> is_fixed(n, false);
    for (int i = 0; i < n; ++i) {
        if (a[i] != -1) {
            fixed.push_back(a[i]);
            is_fixed[i] = true;
        }
    }
    sort(fixed.begin(), fixed.end());
    int k = n - fixed.size();
    vector<int> M;
    int ptr = 0;
    for (int i = 0; i < n; ++i) {
        while (ptr < fixed.size() && fixed[ptr] < i) ++ptr;
        if (ptr < fixed.size() && fixed[ptr] == i) continue;
        M.push_back(i);
    }
    if (fixed.size() + M.size() != n) return 0;

    vector<int> pos(n, -1);
    for (int i = 0; i < n; ++i) {
        if (a[i] != -1) pos[a[i]] = i;
    }

    vector<int> pre_var(n+1, 0);
    for (int i = 0; i < n; ++i) {
        pre_var[i+1] = pre_var[i] + (a[i] == -1 ? 1 : 0);
    }

    precompute(n);

    int total = 0;

    for (int x = 1; x <= n; ++x) {
        bool valid = true;
        vector<int> F;
        for (int y = 0; y < x; ++y) {
            if (pos[y] == -1) {
                if (!binary_search(M.begin(), M.end(), y)) {
                    valid = false;
                    break;
                }
            } else {
                F.push_back(pos[y]);
            }
        }
        if (!valid) continue;
        int t = x - F.size();
        if (t < 0) continue;
        if (F.empty()) {
            for (int l = 0; l < n; ++l) {
                for (int r = l; r < n; ++r) {
                    int v = pre_var[r+1] - pre_var[l];
                    if (v < t) continue;
                    int numerator = comb(k - t, v - t);
                    int denominator = comb(k, v);
                    if (denominator == 0) continue;
                    int prob = 1LL * numerator * binpow(denominator, MOD-2) % MOD;
                    total = (total + prob) % MOD;
                }
            }
        } else {
            int min_pos = *min_element(F.begin(), F.end());
            int max_pos = *max_element(F.begin(), F.end());
            for (int l = 0; l <= min_pos; ++l) {
                for (int r = max_pos; r < n; ++r) {
                    int v = pre_var[r+1] - pre_var[l];
                    if (v < t) continue;
                    int numerator = comb(k - t, v - t);
                    int denominator = comb(k, v);
                    if (denominator == 0) continue;
                    int prob = 1LL * numerator * binpow(denominator, MOD-2) % MOD;
                    total = (total + prob) % MOD;
                }
            }
        }
    }

    total = 1LL * total * fact[k] % MOD;
    return total;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        cout << solve_case(n, a) << '\n';
    }
    return 0;
}