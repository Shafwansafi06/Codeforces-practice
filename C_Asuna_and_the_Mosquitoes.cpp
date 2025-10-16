#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin >> t;
    while(t--){
        int n;cin >> n;
        vector<long long> a(n);
        long long sum = 0;
        int oddCount = 0;
        long long mx = 0;
        for (int i = 0; i < n; i++){
            cin >> a[i];
            sum += a[i];
            if(a[i] & 1) oddCount++;
            mx = max(mx, a[i]);
        }
        if(n == 1){
            cout << a[0] << "\n";
            continue;
        }
        if(oddCount == 0 || oddCount == n){
            cout << mx << "\n";
        } else {
            cout << (sum - oddCount + 1) << "\n";
        }
    }
    return 0;
}
