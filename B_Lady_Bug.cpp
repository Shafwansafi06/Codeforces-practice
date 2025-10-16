#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;cin >> t;
    while(t--){
        int n;
        cin >> n;
        string a, b;
        cin >> a >> b;
        int ones_a_odd = 0, ones_a_even = 0, ones_b_odd = 0, ones_b_even = 0;
        for (int i = 0; i < n; i++){
            if(a[i]=='1'){
                if((i+1)&1) 
                ones_a_odd++;
                else 
                ones_a_even++;
            }
            if(b[i]=='1'){
                if((i+1)&1) 
                ones_b_odd++;
                else 
                ones_b_even++;
            }
        }
        int comp1_capacity = n/2; 
        int comp2_capacity = (n+1)/2;
        int comp1_ones = ones_a_odd + ones_b_even;
        int comp2_ones = ones_a_even + ones_b_odd;
        cout << ((comp1_ones <= comp1_capacity && comp2_ones <= comp2_capacity) ? "YES" : "NO") << "\n";
    }
    return 0;
}
