#include<bits/stdc++.h>
using namespace std;

const int N = 2*1e5 + 1;
const int LOG = 20;

vector<int> adj[N];
int depth[N];
int up[N][LOG];

void dfs(int node, int parent){
    up[node][0] = parent;

    for(int child : adj[node]){
        if(child==parent) continue;

        depth[child] = depth[node] + 1;
        dfs(child, node);
    }
}

int lca(int a, int b){
    if(depth[b]>depth[a]){
        swap(a,b);
    }

    int diff = depth[a] - depth[b];

    for(int k=0; k<LOG; k++){
        if(diff&(1<<k)){
            a = up[a][k];
        }
    }

    if(a==b) return a;

    for(int k=LOG-1; k>=0; k--){
        if(up[a][k]!=up[b][k]){
            a = up[a][k];
            b = up[b][k];
        }
    }

    return up[a][0];
}

int main(){
    int n,q;
    cin>>n>>q;

    memset(up, -1, sizeof(up));

    for(int i=2; i<=n; i++){
        int x,y;
        cin>>x>>y;

        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    // Depth Calculation
    depth[1] = 0;
    dfs(1, -1);

    // Preprocessing : Build Binary Lifting
    for(int k = 1; k < LOG; k++){
        for(int node = 1; node <= n; node++){
            if(up[node][k-1] != -1){
                up[node][k] = up[up[node][k-1]][k-1];
            }
        }
    }


    while(q--){
        int a, b;
        cin>>a>>b;

        int L = lca(a,b);

        cout<<depth[a]+depth[b]-2*depth[L]<<endl;
    }

    return 0;
}
