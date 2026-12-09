#include <bits/stdc++.h>
using namespace std;

const int N = 2e5+1;
vector<int> adj[N];
// int dp[N];

int ans = 0;

int dfs(int u, int p){
    int maxi1 = 0;
    int maxi2 = 0;
    
    for(int v : adj[u]){
        if(v==p) continue;
        
        int curr = dfs(v, u);
        
        if(curr > maxi1){
            maxi2 = maxi1;
            maxi1 = curr;
        }
        else if(curr > maxi2){
            maxi2 = curr;
        }
    }
    
    ans = max(ans, maxi1 + maxi2);
    
    return 1 + maxi1;
}
// Time Complexity: O(n)
// Space Complexity: O(n)

int main() {
    int n;
    cin>>n;
    
    while(--n){
        int x, y;
        cin>>x>>y;
        
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    
    dfs(1,-1);
    
    cout<<ans<<endl;
}


