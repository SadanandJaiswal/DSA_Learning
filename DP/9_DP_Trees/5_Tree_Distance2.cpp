#include<bits/stdc++.h>
using namespace std;

const int N = 2e5+1;
vector<int> adj[N];

class SolutionBruteForce{
private:
    int dfs(int node, int p, int d){
        int sum = d;
        for(int child : adj[node]){
            if(child == p) continue;
            sum += dfs(child, node, d+1);
        }
        return sum;
    }

public:
    void treeDistance2(int n){
        for(int i=1; i<=n; i++){
            cout<<dfs(i, -1, 0)<<" ";
        }
    }
};
// Time Complexity : O(n^2)
// Space Complexity : O(n)


class solutionOptimalReroutingDP {
private:
    long long sx[N];
    long long dis[N];
    long long ans[N];

public:
    void dfs1(int node, int p) {
        sx[node] = 1;

        for(int child : adj[node]) {
            if(child == p) continue;

            dfs1(child, node);

            sx[node] += sx[child];
            dis[node] += dis[child] + sx[child];
        }
    }

    void dfs2(int node, int p) {
        ans[node] = dis[node];
        for(int child : adj[node]) {
            if(child == p) continue;

            dis[node] -= dis[child] + sx[child];
            sx[node] -= sx[child];

            sx[child] += sx[node];
            dis[child] += dis[node] + sx[node];

            dfs2(child, node);

            dis[child] -= dis[node] + sx[node];
            sx[child] -= sx[node];

            sx[node] += sx[child];
            dis[node] += dis[child] + sx[child];
        }
    }
    
    void updatedDfs2(int node, int p, int n){
        ans[node] = dis[node];
        for(int child : adj[node]) {
            if(child == p) continue;

            dis[child] = dis[node] - n + 2*sx[child];

            updatedDfs2(child, node, n);
        }
    }


    void treeDistance2(int n) {
        dfs1(1, -1);
        dfs2(1, -1);
        
        for(int i = 1; i <= n; i++) {
            cout << ans[i] << " ";
        }
    }
};
// Time Complexity : O(n)
// space Complexity : O(n)


/*
    dis[node] = dis[node] - (dis[child] + sx[child])
    sx[node] = sx[node] - sx[child]
    sx[child] = sx[child] + sx[node]
    dis[child] = dis[child] + dis[node] + sx[node]

    n = sx[node] + sx[child]
    sx[child] = n - sx[node]

    dis[child] = dis[child] + (dis[node] - (dis[child] + sx[child])) + sx[node]
    dis[child] = dis[child] + dis[node] - dis[child] - sx[child] + sx[node]
    dis[child] = dis[node] - sx[child] + sx[node]
    dis[child] = dis[node] - (n - sx[node]) + sx[node]
    dis[child] = dis[node] - n + 2*sx[node]
*/

class solutionOptimalReroutingDPUpdated {
private:
    long long sx[N];
    long long ans[N];
public:
    void dfs1(int node, int p) {
        sx[node] = 1;

        for(int child : adj[node]) {
            if(child == p) continue;

            dfs1(child, node);

            sx[node] += sx[child];
            ans[node] += ans[child] + sx[child];
        }
    }

    void updatedDfs2(int node, int p, int n){
        for(int child : adj[node]) {
            if(child == p) continue;

            ans[child] = ans[node] - n + 2*sx[child];

            updatedDfs2(child, node, n);
        }
    }

    void treeDistance2(int n) {
        dfs1(1, -1);
        updatedDfs2(1, -1, n);
        
        for(int i = 1; i <= n; i++) {
            cout << ans[i] << " ";
        }
    }
};
// Time Complexity : O(n)
// space Complexity : O(n)


int main() {
    int n;
    cin>>n;
    
    for(int i=1; i<n; i++){
        int u,v;
        cin>>u>>v;
        
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // SolutionBruteForce solBruteForce;
    // solBruteForce.treeDistance2(n);

    // solutionOptimalReroutingDP solOptimal;
    // solOptimal.treeDistance2(n);

    solutionOptimalReroutingDPUpdated solOptimalUpdated;
    solOptimalUpdated.treeDistance2(n);

    return 0;
}