#include <bits/stdc++.h>
using namespace std;

/*
    cuts = {1, 3, 4, 5} , n=7
    we will select cuts in sorted order and add 0 and n to the cuts array
    because we need to calculate the stick length to which we performed the cut we want start and end (0, n)

    cut cost = cuts[j+1] - cuts[i-1] + cost of left partition + cost of right partition
    where i is the start index and j is the end index of the cuts array

    We need the cuts array sorted to make the partition independent, if we have 5,2 then we can't perform cut at 5 and right partioon will not have 2 to cut
    So we will sort the cuts array and add 0 and n to the cuts array
*/

class Solution {
private:
    int recursion(vector<int> &cuts, int i, int j){
        if(i>j) return 0;

        int mini = INT32_MAX;

        for(int k=i; k<=j; k++){
            int cost = cuts[j+1] - cuts[i-1] 
                + recursion(cuts, i, k-1)
                + recursion(cuts, k+1, j);
            
            mini = min(cost, mini);
        }

        return mini;
    }

    int memoization(vector<int> &cuts, vector<vector<int>> &dp, int i, int j){
        if(i>j) return 0;

        if(dp[i][j]!=-1) return dp[i][j];

        int mini = INT32_MAX;

        for(int k=i; k<=j; k++){
            int cost = cuts[j+1] - cuts[i-1] 
                + memoization(cuts, dp, i, k-1)
                + memoization(cuts, dp, k+1, j);
            
            mini = min(cost, mini);
        }

        return dp[i][j] = mini;
    }

    int tabulation(vector<int> &cuts){
        int sz = cuts.size();

        vector<vector<int>> dp(sz, vector<int>(sz,0));

        for(int i=sz-2; i>=1; i--){
            for(int j=i; j<=sz-2; j++){
                int mini = INT32_MAX;

                for(int k=i; k<=j; k++){
                    int cost = cuts[j+1]-cuts[i-1]
                        + dp[i][k-1]
                        + dp[k+1][j];
                    mini = min(mini, cost);
                }

                dp[i][j] = mini;
            }
        }

        return dp[1][sz-2];
    }
public:
    int minCost(int n, vector<int>& cuts) {

        cuts.push_back(0);
        cuts.push_back(n);
        sort(cuts.begin(), cuts.end());

        int sz = cuts.size();

        vector<vector<int>> dp(sz-1, vector<int>(sz-1, -1));

        /*
            Recursive Solution
            Time Complexity: O(2^n)
            Space Complexity: O(n) for recursion stack

            // return recursion(cuts, 1, sz-2);
        */

        /*
            Memoization Solution
            Time Complexity: O(n^3)
            Space Complexity: O(n^2) for dp array + O(n) for recursion stack
            
            // return memoization(cuts, dp, 1, sz-2);
        */

        /*
            Tabulation Solution
            Time Complexity: O(n^3)
            Space Complexity: O(n^2) for dp array
        */
        return tabulation(cuts);
    }
};