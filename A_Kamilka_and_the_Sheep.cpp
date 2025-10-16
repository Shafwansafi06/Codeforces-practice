#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vector<long long> a(n);
        for(auto &x : a) cin >> x;
        long long mn = *min_element(a.begin(), a.end());
        long long mx = *max_element(a.begin(), a.end());
        cout << (mx - mn) << "\n";
    }
    return 0;
}
