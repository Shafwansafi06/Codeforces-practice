#include <bits/stdc++.h>
using namespace std;
using int64 = long long;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; 
    if(!(cin >> T)) return 0;
    while(T--){
        int64 a, b;
        cin >> a >> b;
        // compute v2(b)
        int t = 0;
        int64 tmp = b;
        while((tmp % 2) == 0){
            tmp /= 2;
            ++t;
        }
        if ( (a % 2 == 0) && (t == 0) ) {
            cout << -1 << '\n';
            continue;
        }
        if ( (a % 2 == 1) && (t == 1) ) {
            cout << -1 << '\n';
            continue;
        }
        if (t == 0) {
            // b odd
            cout << a * b + 1 << '\n';
        } else {
            // b even and valid cases -> choose d = b/2
            cout << a * (b / 2) + 2 << '\n';
        }
    }
    return 0;
}
