#include<bits/stdc++.h>
using namespace std;

/*
    Approach : Front Partiion
    We will partition the string from the front and check if the substring is palindrome or not. If it is palindrome then we will make a cut and call the function for the next substring. We will keep track of the minimum cuts required to partition the string into palindromic substrings.
*/

class Solution {
private:
    bool isPalindrome(int i, int j, const string &s){
        while(i<j){
            if(s[i]!=s[j]) return false;
            i++;
            j--;
        }
        return true;
    }
    
    int recursion(int i, int n, string &s){
        if(i==n) return 0;

        int mini = INT32_MAX;

        for(int j=i; j<n; j++){
            if(isPalindrome(i,j,s)){
                mini = min(mini, 1+recursion(j+1, n, s));
            }
        }

        return mini;
    }

    int memoization(int i, vector<int> &dp, int n, string &s){
        if(i==n) return 0;

        if(dp[i]!=-1) return dp[i];

        int mini = INT32_MAX;

        for(int j=i; j<n; j++){
            if(isPalindrome(i,j,s)){
                mini = min(mini, 1+memoization(j+1, dp, n, s));
            }
        }

        return dp[i] = mini;
    }

    int tabulation(int n, string &s){
        vector<int> dp(n+1, 0);

        for(int i=n-1; i>=0; i--){
            int mini = INT32_MAX;

            for(int j=i; j<n; j++){
                if(isPalindrome(i,j,s)){
                    mini = min(mini, 1+dp[j+1]);
                }
            }

            dp[i] = mini;
        }

        return dp[0]-1;
    }

    int palindromeDPTabulation(string &s){
        int n = s.size();
        vector<vector<bool>> isPalindromeMatrix(n, vector<bool>(n, false));

        for(int i=n-1; i>=0; i--){
            for(int j=i; j<n; j++){
                if(s[i]==s[j] && (j-i<=2 || isPalindromeMatrix[i+1][j-1])){
                    isPalindromeMatrix[i][j] = true;
                }
            }
        }

        vector<int> optimalDp(n+1, 0);

        for(int i=n-1; i>=0; i--){
            int mini = INT32_MAX;

            for(int j=i; j<n; j++){
                if(isPalindromeMatrix[i][j]){
                    mini = min(mini, 1+optimalDp[j+1]);
                }
            }

            optimalDp[i] = mini;
        }

        return optimalDp[0]-1;
    }
    // Time Complexity : O(n^2) for isPalindromeMatrix + O(n^2) for optimalDp array = O(n^2)
    // Space Complexity : O(n^2) for isPalindromeMatrix + O(n) for optimalDp array = O(n^2)


    // We can use reduce the extra O(n^2) loop for isPalindromeMatrix by checking the palindrome in the same loop as we are calculating the optimalDp array. Hence we can reduce the space complexity to O(n) for optimalDp array.
    int optimalTabulation(string s) {
        int n = s.size();

        vector<vector<bool>> isPalindrome(n, vector<bool>(n,false));

        vector<int> dp(n+1, 0);

        for(int i=n-1; i>=0; i--){
            int mini = INT32_MAX;

            for(int j=i; j<n; j++){
                if(s[i]==s[j] && (j-i<=2 || isPalindrome[i+1][j-1])){
                    isPalindrome[i][j] = true;
                    mini = min(mini, 1 + dp[j+1]);
                }
            }

            dp[i] = mini;
        }
        
        return dp[0] -1;
    } 
    // Time Complexity : O(n^2)
    // Space Complexity : O(n^2) for isPalindrome + O(n) for dp array = O(n^2)


public:
    int minCut(string s) {
        int n = s.size();

        /*
            // Recursion
            return recursion(0, n, s);
            
            // Time Complexity : O(2^n)
            // Space Complexity : O(n) for recursion stack
        */

        /*
            // Memoization
            vector<int> dp(n, -1);
            return memoization(0, dp, n, s);
            
            // Time Complexity : O(n^2)*O(n) = O(n^3)
            // Space Complexity : O(n) for dp array + O(n) for recursion stack
        */

        /*
            // Tabulation
            return tabulation(n, s);
            
            // Time Complexity : O(n^2)*O(n) = O(n^3)
            // Space Complexity : O(n) for dp array
        */

        // Optimal Tabulation
        return palindromeDPTabulation(s);

        // Time Complexity : O(n^2)
        // Space Complexity : O(n^2) for isPalindromeMatrix + O(n) for optimalDp array
    }
};