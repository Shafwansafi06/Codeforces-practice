#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
 
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t;
    cin >> t;
    while(t--){
        int n, k;
        long long x;
        cin >> n >> k >> x;
        vector<long long> a(n);
        for (int i = 0; i < n; i++){
            cin >> a[i];
        }

        vector<long long> p(n + 1, 0);
        for (int i = 0; i < n; i++){
            p[i + 1] = p[i] + a[i];
        }
        long long S = p[n];  

        long long total = k * S;

        long long ans = 0;
        for (int r = 0; r < n; r++){
            long long available = total - x - p[r];
            if (available < 0)
                continue;
            long long maxT = available / S;
            long long count = min((long long)k, maxT + 1);
            ans += count;
        }
 
        cout << ans << "\n";
    }
    return 0;
}
