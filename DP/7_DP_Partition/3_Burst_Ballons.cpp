#include <bits/stdc++.h>
using namespace std;

/*
    In this question we can't take top to bottom approach because we don't know the number of balloons in the left and right partition. So we will take bottom to top approach and find the best partition which will give us the maximum coins.
    
    We will be using bottom to up approach
*/

class Solution {
private: 
    int recursion(vector<int> &nums, int i, int j){
        if(i>j) return 0;

        int maxi = INT32_MIN;

        for(int ind=i; ind<=j; ind++){
            int coins = nums[i-1]*nums[ind]*nums[j+1]
                + recursion(nums, i, ind-1)
                + recursion(nums, ind+1, j);

            maxi = max(maxi, coins);
        }

        return maxi;
    }

    int memoization(vector<int> &nums, vector<vector<int>> &dp, int i, int j){
        if(i>j) return 0;

        if(dp[i][j]!=-1) return dp[i][j];

        int maxi = INT32_MIN;

        for(int ind=i; ind<=j; ind++){
            int coins = nums[i-1]*nums[ind]*nums[j+1]
                + memoization(nums, dp, i, ind-1)
                + memoization(nums, dp, ind+1, j);

            maxi = max(maxi, coins);
        }

        return dp[i][j] = maxi;
    }

    int tabulation(vector<int> &nums){
        int n = nums.size();

        vector<vector<int>> dp(n, vector<int>(n, 0));

        for(int i=n-2; i>=1; i--){
            for(int j=i; j<=n-2; j++){
                int maxi = INT32_MIN;

                for(int ind=i; ind<=j; ind++){
                    int coins = nums[i-1]*nums[ind]*nums[j+1]
                        + dp[i][ind-1]
                        + dp[ind+1][j];
                    maxi = max(maxi, coins);
                }

                dp[i][j] = maxi;
            }
        }

        return dp[1][n-2];
    }
public:
    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        nums.insert(nums.begin(), 1);
        nums.push_back(1);

        vector<vector<int>> dp(n+2, vector<int>(n+2, -1));

        // return recursion(nums, 1, n);   
        // return memoization(nums, dp, 1, n);
        return tabulation(nums);
    }
};