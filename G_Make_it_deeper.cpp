#include <bits/stdc++.h>
using namespace std;
int n, timer;
vector<vector<int>> adj;
vector<int> tin, tout, dep, sub;
vector<int> euler;
void dfs(int v, int p, int d){
    dep[v] = d;
    tin[v] = timer++;
    euler.push_back(v);
    sub[v] = d;
    for(auto nxt: adj[v]){
        if(nxt==p) continue;
        dfs(nxt,v,d+1);
        sub[v] = max(sub[v], sub[nxt]);
    }
    tout[v] = timer-1;
}
struct SegTree {
    int size;
    vector<int> tree;
    SegTree(int n) {
        size = n;
        tree.resize(2*n, 0);
    }
    void build(vector<int>& arr) {
        for (int i = 0; i < size; i++) tree[size+i] = arr[i];
        for (int i = size-1; i > 0; i--) tree[i] = max(tree[2*i], tree[2*i+1]);
    }
    int query(int l, int r) {
        int res = -1e9;
        for(l += size, r += size; l < r; l /=2, r /=2){
            if(l&1) res = max(res, tree[l++]);
            if(r&1) res = max(res, tree[--r]);
        }
        return res;
    }
};
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t; cin >> t;
    while(t--){
        cin >> n;
        adj.assign(n+1, vector<int>());
        for(int i=1;i<=n-1;i++){
            int u,v; cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        tin.assign(n+1,0); tout.assign(n+1,0); dep.assign(n+1,0); sub.assign(n+1,0);
        euler.clear(); timer = 0;
        dfs(1,0,0);
        vector<int> arr(n);
        for(int i=0;i<n;i++){
            arr[i] = dep[euler[i]];
        }
        SegTree seg(n);
        seg.build(arr);
        int orig = seg.query(0,n);
        int best = orig;
        for(int v = 2; v <= n; v++){
            int left = (tin[v] > 0 ? seg.query(0, tin[v]) : -1e9);
            int right = (tout[v] < n-1 ? seg.query(tout[v]+1, n) : -1e9);
            int outd = max(left, right);
            best = max(best, outd + 1 + (sub[v] - dep[v]));
        }
        cout << best << "\n";
    }
    return 0;
}
