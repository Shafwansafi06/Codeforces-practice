#include <iostream>
#include <vector>
using namespace std;

inline int query(int i, int j) {
    cout << "? " << i << " " << j << "\n" << flush;
    int res;
    cin >> res;
    return res;
}
 
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
 
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;

        vector<int> mins, maxs;

        for (int i = 1; i + 1 <= n; i += 2) {
            int i1 = i, i2 = i+1;
            int res = query(i2, i1);
            if(res == 0){
                mins.push_back(i1);
                maxs.push_back(i2);
            } else {
                mins.push_back(i2);
                maxs.push_back(i1);
            }
        }

        if(n % 2 == 1){
            mins.push_back(n);
            maxs.push_back(n);
        }
 
        int candidateMin = mins[0];
        for (size_t i = 1; i < mins.size(); i++){
            if(query(candidateMin, mins[i]) == 0){
                candidateMin = mins[i];
            }
        }

        int candidateMax = maxs[0];
        for (size_t i = 1; i < maxs.size(); i++){
            if(query(maxs[i], candidateMax) == 0){
                candidateMax = maxs[i];
            }
        }
 
        cout << "\n";

        cout << "! " << candidateMin << " " << candidateMax << "\n" << flush;
    }
    return 0;
}
