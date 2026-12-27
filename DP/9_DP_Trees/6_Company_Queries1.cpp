#include<bits/stdc++.h>
using namespace std;

const int N = 2*1e5 + 1;

class BruteForce{
private:
    int parent[N];
public:
    BruteForce(){
        memset(parent, -1, sizeof(parent));
    }

    void setter(int node, int boss){
        parent[node] = boss;
    }
    
    void companyQueries1(int node, int k){
        while(node!=-1 && k>0){
            node = parent[node];
            k--;
        }
        
        cout<<node<<endl;
    }
};

class Optimal{
private:
    int up[N][20];
    
public:
    Optimal(){
        memset(up, -1, sizeof(up));
    }

    void setter(int node, int boss){
        up[node][0] = boss;
    }
    
    void preprocessing(int n){
        for(int node=2; node<=n; node++){
            for(int k=1; k<20; k++){
                if(up[node][k-1] != -1){
                    up[node][k] = up[up[node][k-1]][k-1];
                }
            }
        }
    }
    
    void companyQueries1(int node, int k){
        int bitpos = 0;
        while(k && node!=-1){
            if(k&1){
                node = up[node][bitpos];
            }
            k = k>>1;
            bitpos++;
        }
        cout<<node<<endl;
    }
};


int main(){
    int n, q;
    cin >> n >> q;
    
    // BruteForce bruteForce;
    Optimal optimal;


    for(int i=2; i<=n; i++){
        int boss;
        cin >> boss;
        // bruteForce.setter(i, boss);
        optimal.setter(i, boss);
    }

    optimal.preprocessing(n);

    while(q--){
        int node, k;
        cin >> node >> k;
        // bruteForce.companyQueries1(node, k);
        optimal.companyQueries1(node, k);
    }

    return 0;
}

