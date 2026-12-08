#include <bits/stdc++.h>
using namespace std;

// ******************* Greedy Approach *******************

const int N = 2e5 + 1;
vector<int> adj[N];
int dp[N][2];

bool vis[N];
int ans = 0;

void dfs(int u, int p) {
    for (int v : adj[u]) {
        if (v == p) continue;

        dfs(v, u);

        if (!vis[u] && !vis[v]) {
            ans++;
            vis[u] = vis[v] = true;
        }
    }
}
// Time Complexity: O(n)
// Space Complexity: O(n)


// ******************* DP on Trees Approach *******************
int solve(int u, int p, bool included){
    if(dp[u][included]!=-1){
        return dp[u][included];   
    }
    
    int ans = 0;
    
    if(!included){
        for(int v : adj[u]){
            if(v==p) continue;
            
            ans+= max(solve(v,u,0), solve(v,u,1));
        }
    }else{
        for(int v : adj[u]){
            if(v==p) continue;
            
            int curr = 1 + solve(v,u,0);
            
            for(int x : adj[u]){
                if(x==v || x==p) continue;
                
                curr+=max(solve(x,u,0), solve(x,u,1));
            }
            
            ans = max(ans, curr);
        }
        
    }
    return dp[u][included] = ans;
}
// Time Complexity: O(n*n)
// DP Space : O(n)
// Recursive Stack space: O(n)


int solveOptimal(int u, int p, bool included) {
    if (dp[u][included] != -1) {
        return dp[u][included];
    }

    int ans = 0;
    int sum = 0;

    for (int v : adj[u]) {
        if (v == p) continue;
        
        sum += max(solveOptimal(v, u, 0), solveOptimal(v, u, 1));
    }

    if (!included)
        return dp[u][included] = sum;

    for (int v : adj[u]) {
        if (v == p) continue;

        int best = max(solveOptimal(v, u, 0), solveOptimal(v, u, 1));
        int curr = sum - best + solveOptimal(v, u, 0) + 1;
        
        ans = max(ans, curr);
    }

    return dp[u][included] = ans;
}
// Time Complexity: O(n)
// DP Space : O(n)
// Recursive Stack space: O(n)


int main() {
    int n;
    cin >> n;

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    memset(dp, -1, sizeof(dp));

    /*
    
    // Greedy DFS Approach
    dfs(1, -1);
    cout << ans << '\n';
    
    */

    /*
    
    // DP on Trees Approach
    cout<<max(solve(1,-1,0),solve(1,-1,1))<<endl;
    
    */

    // Optimal DP on Trees Approach
    cout << max(solveOptimal(1, -1, 0), solveOptimal(1, -1, 1)) << '\n';
}




