#include <bits/stdc++.h>
using namespace std;

const int N = 2e5+1;
vector<int> adj[N];

int endpoint = 1, dis = 0;

void dfs(int v, int p, int d){
    if(d>dis){
        dis=d;
        endpoint=v;
    }
    
    for(int u : adj[v]){
        if(u==p) continue;
        dfs(u,v,d+1);
    }
}

int main() {
    int n;
    cin>>n;
    
    while(--n){
        int x, y;
        cin>>x>>y;
        
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    
    dfs(1,-1,0);
    dfs(endpoint,-1,0);
    
    cout<<dis<<endl;
}