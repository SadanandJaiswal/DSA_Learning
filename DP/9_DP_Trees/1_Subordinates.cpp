#include<bits/stdc++.h>
using namespace std;

int dfs(int node, vector<vector<int>>& adj, vector<int>& dp){
    if(dp[node] != -1) return dp[node];

    dp[node] = 0; // Count the node itself

    for(int child : adj[node]){
        dp[node] += 1 + dfs(child, adj, dp);
    }

    return dp[node];
}

int main(){
    int n;
    cin>>n;

    vector<vector<int>> adj(n+1);

    for(int i=2; i<=n; i++){
        int x;
        cin>>x;

        adj[x].push_back(i);
    }

    vector<int> dp(n+1, -1);
    
    dfs(1, adj, dp);

    for(int i=1; i<=n; i++){
        cout<<dp[i]<<" ";
    }
}