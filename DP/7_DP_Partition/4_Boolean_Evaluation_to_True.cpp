#include <bits/stdc++.h>
using namespace std;

/*
    Question: Return number of ways to evalute the expression to true.
    As we can start with any operator, hence we can see this can be done using partition DP

    Examaple: s="T|F&T^F",
    One way : (T|F)&(T^F) = T
    Another way: T|(F&T)^F = T
*/

/*
    Approach: Do partition on each operator

    if operator is '&' then for subproblem : ls & rs to be true, ls and rs both should be true. And number of ways will be s*y, w = ls yield true and y = rs yield true 

    if operator is '|' and ls (x1 true, y1 false) and rs (x2 true, y2 false)
    then no of ways to get true is : x1*x2 + x1*y2 + y1*x2 (as for OR operator any one subproblem is true result is true)

    if operator is '^' and ls (x1 true, y1 false) and rs (x2 true, y2 false)
    then no of ways to get true is : x1*y2 + y1*x2 (as for XOR operator only one subproblem is true result is true)

    Thus we need to find the number of ways subproblem can yield true and false

    function(i,j,isTrue) initial isTrue will be true, as we are looking for ture and know the answer will be true atleast in one way. And function will return number of ways to evaluate the expression from i to j to true
*/

/*
    Recursion: 
    base case : if i>j return 0, as there will be no partition

    if i==j, return 1 if s[i] is true and isTrue is true, else s[i] is false and isTrue is false, 

    For each partition 
    Calculate LeftTrue, LeftFalse, RightTrue, RightFalse

    and based on the operator count the number of ways as discussed above and return the count

*/

class Solution {
private:
    const int mod = 1e9+7;

    int recursion(string &s, int i, int j, bool isTrue){
        if(i>j) return 0;

        if(i==j){
            if(isTrue){
                return s[i]=='T';
            }else{
                return s[i]=='F';
            }
        }

        long long ways = 0;
        
        // First char and last character will be T/F
        for(int ind=i+1; ind<j; ind+=2){
            long long lt = recursion(s, i, ind-1, true);
            long long lf = recursion(s, i, ind-1, false);

            long long rt = recursion(s, ind+1, j, true);
            long long rf = recursion(s, ind+1, j, false);

            char op = s[ind];

            if(op=='&'){
                if(isTrue){
                    ways+=lt*rt;
                }else{
                    ways+= lt*rf + lf*rt + lf*rf;
                }
            }else if(op=='|'){
                if(isTrue){
                    ways+= lt*rf + lf*rt + lt*rt;
                }else{
                    ways+= lf*rf;
                }
            }else if(op=='^'){
                if(isTrue){
                    ways+= lt*rf + lf*rt;
                }else{
                    ways+= lt*rt + lf*rf;
                }
            }

            ways%=mod;
        }

        return ways;
    }

    int memoization(string &s, vector<vector<vector<int>>> &dp, int i, int j, bool isTrue){
        if(i>j) return 0;

        if(dp[i][j][isTrue]!=-1) return dp[i][j][isTrue];

        if(i==j){
            if(isTrue){
                return s[i]=='T';
            }else{
                return s[i]=='F';
            }
        }

        long long ways = 0;
        
        // First char and last character will be T/F
        for(int ind=i+1; ind<j; ind+=2){
            long long lt = memoization(s, dp, i, ind-1, true);
            long long lf = memoization(s, dp, i, ind-1, false);

            long long rt = memoization(s, dp, ind+1, j, true);
            long long rf = memoization(s, dp, ind+1, j, false);

            char op = s[ind];

            if(op=='&'){
                if(isTrue){
                    ways+=lt*rt;
                }else{
                    ways+= lt*rf + lf*rt + lf*rf;
                }
            }else if(op=='|'){
                if(isTrue){
                    ways+= lt*rf + lf*rt + lt*rt;
                }else{
                    ways+= lf*rf;
                }
            }else if(op=='^'){
                if(isTrue){
                    ways+= lt*rf + lf*rt;
                }else{
                    ways+= lt*rt + lf*rf;
                }
            }

            ways%=mod;
        }

        return dp[i][j][isTrue] = ways;
    }

    int tabulation(string &s){
        int n = s.size();
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(n, vector<int>(2, 0)));

        for(int i=n-1; i>=0; i--){
            for(int j=i; j<n; j++){
                for(int isTrue=0; isTrue<=1; isTrue++){                                                        
                    if(i==j){
                        if(isTrue){
                            dp[i][j][isTrue] = s[i]=='T';
                        }else{
                            dp[i][j][isTrue] = s[i]=='F';
                        }
                    }else{
                        long long ways = 0;
                        for(int ind=i+1; ind<j; ind+=2){
                            long long lt = dp[i][ind-1][1];
                            long long lf = dp[i][ind-1][0];

                            long long rt = dp[ind+1][j][1];
                            long long rf = dp[ind+1][j][0];

                            char op = s[ind];

                            if(op=='&'){
                                if(isTrue){
                                    ways+=lt*rt;
                                }else{
                                    ways+= lt*rf + lf*rt + lf*rf;
                                }
                            }else if(op=='|'){
                                if(isTrue){
                                    ways+= lt*rf + lf*rt + lt*rt;
                                }else{
                                    ways+= lf*rf;
                                }
                            }else if(op=='^'){
                                if(isTrue){
                                    ways+= lt*rf + lf*rt;
                                }else{
                                    ways+= lt*rt + lf*rf;
                                }
                            }

                            ways%=mod;
                        }
                        dp[i][j][isTrue] = ways;
                    }
                }
            }
        }
        return dp[0][n-1][1];
    }
    
public:
    int evaluateExp(string & exp) {
        int n = exp.size();

        /*
            // Recursion: TC: O(4^n), SC: O(n)
            
            return recursion(exp, 0, n-1, true);
        */

        /*
            // Memoization: TC: O(n^3), SC: O(n^2) + O(n)

            vector<vector<vector<int>>> dp(n, vector<vector<int>>(n, vector<int>(2, -1)));
            return memoization(exp, dp, 0, n-1, true);
        */
        

        return tabulation(exp);
    }
};