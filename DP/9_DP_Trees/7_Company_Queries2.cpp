#include<bits/stdc++.h>
using namespace std;

const int N = 2*1e5 + 1;
const int LOG = 20;

int up[N][LOG];
int depth[N];
vector<int> adj[N];

// Depth Calculation
void dfs(int node, int parent){
    for(int child : adj[node]){
        if(child == parent) continue;

        depth[child] = depth[node] + 1;
        dfs(child, node);
    }
}

int lca(int a, int b){
    if(depth[b]>depth[a]){
        swap(a,b);
    }

    // Step 1: Equalize depths
    int diff = depth[a] - depth[b];

    for(int i = 0; i < LOG; i++){
        if(diff & (1 << i)){
            a = up[a][i];
        }
    }

    if(a==b) return a;

    // Step 2: Jump both nodes
    for(int i=LOG-1; i>=0; i--){
        if(up[a][i]!=up[b][i]){
            a = up[a][i];
            b = up[b][i];
        }
    }

    return up[a][0];
}

int main(){
    int n, q;
    cin >> n >> q;

    memset(up,-1,sizeof(up));

    for(int i=2; i<=n; i++){
        int x;
        cin >> x;

        adj[x].push_back(i);
        adj[i].push_back(x);

        up[i][0] = x;
    }

    // Depth Calculation
    depth[0] = 0;
    dfs(1,-1);

    // Preprocessing
    for(int i=1; i<=n; i++){
        for(int k=1; k<LOG; k++){
            if(up[i][k-1]!=-1)
                up[i][k] = up[up[i][k-1]][k-1];
        }
    }

    while(q--){
        int a,b;
        cin>>a>>b;

        cout<<lca(a,b)<<endl;
    }

    return 0;
}