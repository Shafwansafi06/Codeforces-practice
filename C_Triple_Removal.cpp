#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

vector<vector<int>> precompute(const vector<int> &L) {
    int m = L.size();
    vector<int> D;
    for (int i = 0; i < m - 2; i++) {
        D.push_back(min(L[i+1] - L[i], L[i+2] - L[i+1]));
    }
    vector<vector<int>> S(3);
    for (int r = 0; r < 3; r++) {
        S[r].push_back(0);
        for (int i = r; i < D.size(); i += 3) {
            S[r].push_back(S[r].back() + D[i]);
        }
    }
    return S;
}

int getCost(const vector<vector<int>> &S, int start, int k) {
    if (k == 0) return 0;
    int r = start % 3;
    int idx = (start - r) / 3;
    return S[r][idx + k] - S[r][idx];
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        int n, q;
        cin >> n >> q;
        string s;
        cin >> s;
        vector<int> Z, O;
        for (int i = 0; i < n; i++) {
            if (s[i] == '0') {
                Z.push_back(i+1);
            } else {
                O.push_back(i+1);
            }
        }
        vector<vector<int>> S0 = precompute(Z);
        vector<vector<int>> S1 = precompute(O);
        while (q--) {
            int l, r;
            cin >> l >> r;
            auto it0 = lower_bound(Z.begin(), Z.end(), l);
            auto it0_end = upper_bound(Z.begin(), Z.end(), r);
            int c0 = it0_end - it0;
            auto it1 = lower_bound(O.begin(), O.end(), l);
            auto it1_end = upper_bound(O.begin(), O.end(), r);
            int c1 = it1_end - it1;
            if (c0 % 3 != 0 || c1 % 3 != 0) {
                cout << -1 << '\n';
            } else {
                int start0 = it0 - Z.begin();
                int start1 = it1 - O.begin();
                int k0 = c0 / 3;
                int k1 = c1 / 3;
                int cost0 = getCost(S0, start0, k0);
                int cost1 = getCost(S1, start1, k1);
                int ans = min(cost0 + k1, cost1 + k0);
                cout << ans << '\n';
            }
        }
    }
    return 0;
}