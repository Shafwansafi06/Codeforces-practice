#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric> 
using namespace std;
 
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; 
    cin >> t;
    while(t--){
        int n; 
        cin >> n;
        vector<unsigned long long> a(n);
        for(int i = 0; i < n; i++){
            cin >> a[i];
        }
        
        unsigned long long m = *min_element(a.begin(), a.end());
        int freq = 0;
        for(auto &x : a){
            if(x == m) freq++;
        }
        
        if(freq >= 2){
            cout << "Yes\n";
            continue;
        }
        
        bool foundExtra = false;
        unsigned long long g = 0;
        for(auto &x : a){
            if(x % m == 0){
                if(x == m) continue; 
                foundExtra = true;
                unsigned long long quotient = x / m;
                g = (g == 0 ? quotient : std::gcd(g, quotient));
            }
        }
        
        if(!foundExtra) {
            cout << "No\n";
        } else {
            cout << (g == 1 ? "Yes" : "No") << "\n";
        }
    }
    return 0;
}
