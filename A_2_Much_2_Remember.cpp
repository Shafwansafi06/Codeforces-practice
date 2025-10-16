#include <bits/stdc++.h>
using namespace std;
struct Edge {
    long long x1, y1, x2, y2;
    bool operator==(const Edge &o) const { return x1==o.x1 && y1==o.y1 && x2==o.x2 && y2==o.y2; }
};
struct EdgeHash {
    size_t operator()(const Edge &e) const {
        auto h1 = std::hash<long long>()(e.x1), h2 = std::hash<long long>()(e.y1);
        auto h3 = std::hash<long long>()(e.x2), h4 = std::hash<long long>()(e.y2);
        size_t res = h1;
        res = res * 31 + h2;
        res = res * 31 + h3;
        res = res * 31 + h4;
        return res;
    }
};
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m; long long k;
    cin >> n >> k >> m;
    vector<array<long long,8>> sq(n);
    for (int i=0;i<n;i++){
        for (int j=0;j<8;j++){
            cin >> sq[i][j];
        }
    }
    auto getEdges = [&](int idx)->vector<Edge>{
        auto &a = sq[idx];
        long long xs[4] = {a[0],a[2],a[4],a[6]};
        long long ys[4] = {a[1],a[3],a[5],a[7]};
        long long minx = *min_element(xs,xs+4), maxx = *max_element(xs,xs+4);
        long long miny = *min_element(ys,ys+4), maxy = *max_element(ys,ys+4);
        auto makeEdge = [&](long long ax, long long ay, long long bx, long long by)->Edge{
            if(ax < bx || (ax==bx && ay<by))
                return Edge{ax,ay,bx,by};
            return Edge{bx,by,ax,ay};
        };
        vector<Edge> res;
        res.push_back(makeEdge(minx, miny, maxx, miny));
        res.push_back(makeEdge(maxx, miny, maxx, maxy));
        res.push_back(makeEdge(maxx, maxy, minx, maxy));
        res.push_back(makeEdge(minx, maxy, minx, miny));
        return res;
    };
    vector<Edge> startEdges = getEdges(m-1);
    unordered_set<Edge,EdgeHash> sset;
    for(auto &e : startEdges) sset.insert(e);
    bool sideShare = false;
    for(int i=0;i<n;i++){
        if(i==m-1) continue;
        vector<Edge> edges = getEdges(i);
        for(auto &e : edges){
            if(sset.count(e)){
                sideShare = true;
                break;
            }
        }
        if(sideShare) break;
    }
    bool possible = false;
    if(k < 4) possible = false;
    else if(sideShare) possible = (k % 2 == 0);
    else possible = (k % 4 == 0);
    cout << (possible ? "YES" : "NO") << "\n";
    return 0;
}
