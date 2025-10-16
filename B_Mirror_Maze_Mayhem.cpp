#include <bits/stdc++.h>
using namespace std;
 
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t; cin >> t;
    while(t--){
        int n, m; cin >> n >> m;
        string s; cin >> s;
        vector<string> g(n);
        for (int i = 0; i < n; i++) 
            cin >> g[i];
 
        int r, c, d;
        char side = s[0];
        int num = stoi(s.substr(1));
        if(side=='N'){ r = 0; c = num-1; d = 2; }      
        else if(side=='S'){ r = n-1; c = num-1; d = 0; } 
        else if(side=='E'){ r = num-1; c = m-1; d = 3; }  
        else { r = num-1; c = 0; d = 1; }                
 
        int dr[4] = {-1,0,1,0}, dc[4] = {0,1,0,-1};
        const int INF = 1e9;
        vector<vector<vector<int>>> dist(n, vector<vector<int>>(m, vector<int>(4, INF)));
        deque<array<int,4>> dq;
 
        if(r < 0 || r >= n || c < 0 || c >= m || g[r][c]=='#'){
            cout << -1 << "\n";
            continue;
        }
 
        dist[r][c][d] = 0;
        dq.push_back({r, c, d, 0});
        int ans = -1;
 
        while(!dq.empty()){
            auto cur = dq.front(); dq.pop_front();
            int cr = cur[0], cc = cur[1], cd = cur[2], cost = cur[3];
            if(cost != dist[cr][cc][cd]) continue;

            int nr = cr + dr[cd], nc = cc + dc[cd];
            if(nr < 0 || nr >= n || nc < 0 || nc >= m){ ans = cost; break; }
            if(g[nr][nc]=='.' && cost < dist[nr][nc][cd]){
                dist[nr][nc][cd] = cost;
                dq.push_front({nr, nc, cd, cost});
            }

            for(auto nd : { (cd+3)%4, (cd+1)%4 }){
                int ncost = cost + 1;
                int rr = cr + dr[nd], cc2 = cc + dc[nd];
                if(rr < 0 || rr >= n || cc2 < 0 || cc2 >= m){ ans = ncost; goto finish; }
                if(g[rr][cc2]=='.' && ncost < dist[rr][cc2][nd]){
                    dist[rr][cc2][nd] = ncost;
                    dq.push_back({rr, cc2, nd, ncost});
                }
            }
        }
        finish:
        cout << ans << "\n";
    }
    return 0;
}
