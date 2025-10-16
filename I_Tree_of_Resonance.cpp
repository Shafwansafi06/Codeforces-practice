#include <bits/stdc++.h>
using namespace std;
 
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
 
    int n; 
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++){
        cin >> arr[i];
    }
    int m = 2 * n; 
    int logm = floor(log2(m)) + 1;
    vector<vector<int>> stRMQ(logm, vector<int>(m));
    for (int i = 0; i < m; i++){
        stRMQ[0][i] = i;
    }
    for (int j = 1; j < logm; j++){
        for (int i = 0; i + (1 << j) <= m; i++){
            int i1 = stRMQ[j-1][i];
            int i2 = stRMQ[j-1][i + (1 << (j-1))];
            stRMQ[j][i] = (arr[i1 % n] < arr[i2 % n] ? i1 : i2);
        }
    }
    auto rmqQuery = [&](int L, int R) -> int {
        int len = R - L + 1;
        int j = floor(log2(len));
        int i1 = stRMQ[j][L];
        int i2 = stRMQ[j][R - (1 << j) + 1];
        return (arr[i1 % n] < arr[i2 % n] ? i1 : i2);
    };
 
    
    vector<int> parent(m, -1), leftChild(m, -1), rightChild(m, -1);
    vector<int> st;
    for (int i = 0; i < m; i++){
        int current = i;
        int last = -1;
        while (!st.empty() && (arr[st.back() % n] > arr[current % n])){
            last = st.back();
            st.pop_back();
        }
        if (!st.empty()){
            parent[current] = st.back();
            rightChild[st.back()] = current;
        }
        if (last != -1){
            parent[last] = current;
            leftChild[current] = last;
        }
        st.push_back(current);
    }
    int root = -1;
    for (int i = 0; i < m; i++){
        if (parent[i] == -1){
            root = i;
            break;
        }
    }


    vector<int> depth(m, 0);
    function<void(int, int)> dfs = [&](int node, int d) {
        if (node == -1) return;
        depth[node] = d;
        dfs(leftChild[node], d + 1);
        dfs(rightChild[node], d + 1);
    };
    dfs(root, 0);

    int logM_depth = floor(log2(m)) + 1;
    vector<vector<int>> stMax(logM_depth, vector<int>(m));
    for (int i = 0; i < m; i++){
        stMax[0][i] = depth[i];
    }
    for (int j = 1; j < logM_depth; j++){
        for (int i = 0; i + (1 << j) <= m; i++){
            stMax[j][i] = max(stMax[j-1][i], stMax[j-1][i + (1 << (j-1))]);
        }
    }
    auto maxDepthQuery = [&](int L, int R) -> int {
        int len = R - L + 1;
        int j = floor(log2(len));
        return max(stMax[j][L], stMax[j][R - (1 << j) + 1]);
    };

    int bestShift = 0, bestHeight = INT_MAX;
    for (int s = 0; s < n; s++){
        int L = s, R = s + n - 1;
        int minIndex = rmqQuery(L, R);  
        int maxD = maxDepthQuery(L, R); 
        int treeHeight = (maxD - depth[minIndex]) + 1;
        if (treeHeight < bestHeight){
            bestHeight = treeHeight;
            bestShift = s;
        }
    }
 
    cout << bestHeight << " " << bestShift << "\n";
    return 0;
}
