#include <iostream>
#include <vector>
using namespace std;
 
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; 
    cin >> t;
    while(t--){
        int n; 
        cin >> n;
        vector<int> p(n+1);
        for (int i = 1; i <= n; i++){
            cin >> p[i];
        }
        vector<int> d(n);
        for (int i = 0; i < n; i++){
            cin >> d[i];
        }

        vector<int> comp(n+1, 0);
        vector<bool> visited(n+1, false);
        int compCount = 0;
        vector<int> compSize;
        compSize.push_back(0); 
 
        for (int i = 1; i <= n; i++){
            if(!visited[i]){
                compCount++;
                int cnt = 0;
                int cur = i;
                while(!visited[cur]){
                    visited[cur] = true;
                    comp[cur] = compCount;
                    cnt++;
                    cur = p[cur];
                }
                compSize.push_back(cnt);
            }
        }

        long long intactSum = 0;
        vector<bool> intact(compCount+1, true);
        for (int i = 1; i <= compCount; i++){
            intactSum += compSize[i];
        }

        for (int i = 0; i < n; i++){
            int pos = d[i];
            int cid = comp[pos];
            if (cid > 0 && intact[cid]){
                intact[cid] = false;
                intactSum -= compSize[cid];
            }
            cout << (n - intactSum) << " ";
        }
        cout << "\n";
    }
    return 0;
}
