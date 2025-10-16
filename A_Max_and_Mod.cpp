#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        if (n % 2 == 0) {
            cout << -1 << "\n";
        } else {
            vector<int> p(n+1);
            p[1] = n;
            if (n >= 2) p[2] = 2;
            if (n >= 3) p[3] = 1;
            for (int i = 4; i <= n; ++i) {
                p[i] = i - 1;
            }
            for (int i = 1; i <= n; ++i) {
                cout << p[i] << (i == n ? '\n' : ' ');
            }
        }
    }
    return 0;
}
