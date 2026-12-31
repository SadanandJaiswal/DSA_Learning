#include <bits/stdc++.h>
using namespace std;

const int N = 2*1e5+1;
const int LOG = 20;
vector<int> adj[N];
int depth[N];
int up[N][LOG];
int diff[N];

class BruteForce{
public:
    bool countingPaths(int a, int p, int b){
        if(a==b){
            diff[a]++;
            return true;
        }
        
        for(int ngh : adj[a]){
            if(ngh==p) continue;
            
            if(countingPaths(ngh, a, b)){
                diff[a]++;
                return true;
            }
        }
        
        return false;
    }
};
// Time Complexity : O(q*n)

class OptimalLCATreeDifference{
private:
    int n;

    void dfs(int u, int p){
        up[u][0] = p;
        
        for(int ngh : adj[u]){
            if(ngh==p) continue;
            depth[ngh] = depth[u]+1;
            dfs(ngh, u);
        }
    }

    int lca(int a, int b){
        if(depth[b]>depth[a]){
            swap(a,b);
        }
        
        int diff = depth[a] - depth[b];
        
        for(int k=0; k<LOG; k++){
            if(diff & (1<<k)){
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

public:
    OptimalLCATreeDifference(int n){
        this->n = n;

        depth[1] = 0;
        dfs(1,-1);

        for(int k=1; k<LOG; k++){
            for(int u=1; u<=n; u++){
                if(up[u][k-1]!=-1)  
                    up[u][k] = up[up[u][k-1]][k-1];
            }
        }
    }

    void dfs2(int u, int p){
        for(int ngh: adj[u]){
            if(ngh==p) continue;
            
            dfs2(ngh, u);
            diff[u]+=diff[ngh];
        }
    }

    void countingPaths(int a, int b){
        int l = lca(a,b);
        
        diff[a]++;
        diff[b]++;
        diff[l]--;
        
        if(up[l][0]!=-1){
            diff[up[l][0]]--;   
        }
    }
};

int main() {
	int n,m;
	cin>>n>>m;
    
    for(int i=0; i<n-1; i++){
        int u,v;
        cin>>u>>v;
        
        adj[u].push_back(v);
        adj[v].push_back(u);
    }	
    
    memset(diff, 0, sizeof(diff));

    // BruteForce sol1;

    OptimalLCATreeDifference sol2(n);
    
    while(m--){
        int a, b;
        cin>>a>>b;
        
        // sol1.countingPaths(a,-1,b);
        sol2.countingPaths(a,b);
    }

    sol2.dfs2(1,-1);
    
    for(int i=1; i<=n; i++){
        cout<<diff[i]<<" ";
    }
}
