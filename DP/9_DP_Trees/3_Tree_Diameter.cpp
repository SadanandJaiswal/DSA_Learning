#include <bits/stdc++.h>
using namespace std;

const int N = 2e5+1;
vector<int> adj[N];
// int dp[N];

class Solution1DFS{
private:
    int ans   = 0;

public:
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

    int treeDiameter(int n){
        dfs(1,-1);
        
        return ans;
    }
};


class Solution2DFS{
private:
    int endpoint = 1, dis = 0;

public:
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
    // Time Complexity: O(n)
    // Space Complexity: O(n)

    int treeDiameter(int n){
        dfs(1,-1,0);
        dfs(endpoint,-1,0);
        
        return dis;
    };
};

int main() {
    int n;
    cin>>n;
    
    while(--n){
        int x, y;
        cin>>x>>y;
        
        adj[x].push_back(y);
        adj[y].push_back(x);
    }

    Solution1DFS sol1;
    cout << sol1.treeDiameter(n) << endl;

    Solution2DFS sol2;
    cout << sol2.treeDiameter(n) << endl;
}


