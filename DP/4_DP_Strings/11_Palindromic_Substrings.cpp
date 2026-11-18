#include<bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool recursionIsPalindrome(int i, int j, string &s){    // O(n) time complexity for checking palindrome
        if(i>j) return true;

        if(s[i]==s[j]){
            return recursionIsPalindrome(i+1, j-1, s);
        }

        return false;
    }

    bool memoizationIsPalindrome(int i, int j, vector<vector<int>> &dp, string &s){ // O(n^2) time complexity for checking palindrome
        if(i>j) return true;

        if(dp[i][j]!=-1) return dp[i][j];

        if(s[i]==s[j]){
            return dp[i][j] = memoizationIsPalindrome(i+1, j-1, dp, s);
        }

        return dp[i][j] = false;
    }

    int countSubstrings(string s) {
        int n = s.size();

        int count = 0;

        /*
            // Recursion
            for(int i=0; i<n; i++){
                for(int j=i; j<n; j++){
                    count+= recursionIsPalindrome(i,j,s);
                }
            }
            
            // Time Complexity : O(n^3)
            // Space Complexity : O(n) for recursion stack
        */

        /*
            // Memoization
            vector<vector<int>> dp(n, vector<int>(n, -1));
            
            for(int i=0; i<n; i++){
                for(int j=i; j<n; j++){
                    count+= memoizationIsPalindrome(i,j,dp,s);
                }
            }
            
            // Time Complexity : O(n^2)
            // Space Complexity : O(n^2) for dp array + O(n) for recursion stack

            // Because memoization function take only n*n time to check for all pairs (i,j) whether substring is palindrome or not. And loop take n*n but palindrome check on average take O(1) time because we are storing the result in dp array. Hence overall time complexity is O(n^2).
        */

        // Tabulation
        vector<vector<bool>> dp(n, vector<bool>(n, false));

        for(int i=n-1; i>=0; i--){
            for(int j=i; j<n; j++){
                
                /*
                    if(i==j) dp[i][j]=true;
                    else if(i+1==j) dp[i][j]= (s[i]==s[j]);
                    else dp[i][j] = (s[i]==s[j])& (dp[i+1][j-1]);
                    if(dp[i][j]) count++;
                */
                
                            // OR

                if(s[i]==s[j] && (j-i<=2 || dp[i+1][j-1])){
                    dp[i][j] = true;
                    count++;
                }
            }
        }

        // Time Complexity : O(n^2)
        // Space Complexity : O(n^2) for dp array


        // Expand Around Center
        for(int i=0; i<n; i++){
            // Odd length palindrome
            int left = i, right = i;
            while(left >= 0 && right < n && s[left] == s[right]){
                count++;
                left--;
                right++;
            }

            // Even length palindrome
            left = i, right = i+1;
            while(left >= 0 && right < n && s[left] == s[right]){
                count++;
                left--;
                right++;
            }
        }
        // Time Complexity : O(n^2)
        // Space Complexity : O(1)

        return count;
    }
};