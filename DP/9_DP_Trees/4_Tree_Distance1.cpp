#include <bits/stdc++.h>
using namespace std;

const int N = 2e5+1;

vector<int> adj[N];
int endpoint = 0;
int maxDis = 0;
int disA[N], disB[N];

void printAns(int n){
    for(int i=1; i<=n; i++){
        cout<<max(disA[i], disB[i])<<" ";
    }
    cout<<"\n";
}

class Solution1DFS{
private:
    void dfs(int node, int d, int p, int dis[]){
        if(d>maxDis){
            maxDis = d;
            endpoint = node;
        }
        
        dis[node] = d;
        
        for(int ngb : adj[node]){
            if(ngb == p) continue;
            
            dfs(ngb, d+1, node, dis);
        }
    }

public:
    void treeDistance1(int n){
        // find one endpoint (endpointA) of tree diameter
        dfs(1, 0, -1, disA);
        
        // find another endpoint (endpointB) of tree diameter and distance of each node from endpointA
        maxDis = 0;
        dfs(endpoint, 0, -1, disA);
        
        // find distance of each node from endpointB
        maxDis = 0;
        dfs(endpoint, 0, -1, disB);
        
        printAns(n);
    }
};

class Solution2BFS{
private:
    void bfs(int node, int dis[]){
        queue<int> q;
        q.push(node);
        
        fill(dis, dis + N, -1);
        dis[node] = 0;
        
        while(!q.empty()){
            int top = q.front();
            q.pop();
            
            endpoint = top;
            
            for(int child: adj[top]){
                if(dis[child]!=-1) continue;
                
                dis[child] = dis[top] + 1;
                
                q.push(child);
            }
        }
    }

public:
    void treeDistance1(int n){
        // find one endpoint (endpointA) of tree diameter
        bfs(1, disA);
        
        // find another endpoint (endpointB) of tree diameter and distance of each node from endpointA
        bfs(endpoint, disA);
        
        // find distance of each node from endpointB
        bfs(endpoint, disB);
        
        printAns(n);
    }
};

int main() {
    int n;
    cin>>n;
    
    for(int i=1; i<n; i++){
        int u,v;
        cin>>u>>v;
        
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    Solution1DFS dfsSol;
    dfsSol.treeDistance1(n);

    Solution2BFS bfsSol;
    bfsSol.treeDistance1(n);
    
    return 0;
}
