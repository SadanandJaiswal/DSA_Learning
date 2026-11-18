#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    int recursion(int i, int n, vector<int> &arr, int k){
        if(i>=n) return 0;

        int maxi = INT32_MIN;
        int maxElm = INT32_MIN;

        for(int j=i; j<min(n, j+k); j++){
            maxElm = max(maxElm, arr[j]);
            maxi = max(maxi, (j-i+1)*maxElm + recursion(j+1, n, arr, k));
        }

        return maxi;
    }
    // Time Complexity : O(n*k^n)
    // Space Complexity : O(n) for recursion stack


    int memoization(int i, int n, vector<int> &dp, vector<int>& arr, int k){
        if(i==n) return 0;

        if(dp[i]!=-1) return dp[i];

        int maxi = INT32_MIN;
        int maxElm = INT32_MIN;

        for(int j=i; j<min(n, i+k); j++){
            maxElm = max(maxElm, arr[j]);

            maxi = max(maxi, (j-i+1)*maxElm + memoization(j+1, n, dp, arr, k));
        }

        return dp[i] = maxi;
    }
    // Time Complexity : O(n*k)
    // Space Complexity : O(n) for dp array + O(n) for recursion stack


    int tabulation(vector<int>& arr, int k) {
        int n = arr.size();

        vector<int> dp(n+1,0);

        for(int i=n-1; i>=0; i--){
            int maxi = INT_MIN;
            int maxElm = INT_MIN;

            for(int j=i; j<min(n, i+k); j++){
                maxElm = max(maxElm, arr[j]);

                maxi = max(maxi, (j-i+1)*maxElm + dp[j+1]);
            }

            dp[i] = maxi;
        }

        return dp[0];
    }
    // Time Complexity : O(n*k)
    // Space Complexity : O(n) for dp array


    int maxSumAfterPartitioning(vector<int>& arr, int k) {
        int n = arr.size();

        return tabulation(arr, k);

        vector<int> dp(n, -1);
        return memoization(0, n, dp, arr, k);

        return recursion(0, n, arr, k);
    }
};