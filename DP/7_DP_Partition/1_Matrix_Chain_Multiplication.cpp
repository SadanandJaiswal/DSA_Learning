#include <bits/stdc++.h>
using namespace std;

// Matrix can be multiplied if the number of coloumns in the first matrix is equal to the number of rows in the second matrix. The cost of multiplying two matrices A and B is given by the formula: cost = rows(A) * cols(A) * cols(B).
// A(10*20) * B(20*5) = MAT(10*5)
// Number of Operation = 10 * 20 * 5 = 1000

/*
    Example : A(10*20) * B(20*5) * C(5*15)

    (AB)C = (10*20*5) + (10*5*15) = 1000 + 750 = 1750
    A(BC) = (20*5*15) + (10*20*15) = 1500 + 3000 = 4500

    Multiplying AB first then result with C is cheaper

    If we have this type of patter where we have to chose either of the portion then we will be using partition DP
    Ex : Array of size (n) --> 0 to k, k+1 to n-1. Where k can vary and we want to find the best k which will give us the minimum cost. We will be using DP to store the results of subproblems and use them to solve bigger problems.
*/

// Question : Given an array of size n where the ith element represents the number of rows in the ith matrix and the (i+1)th element represents the number of columns in the ith matrix. Find the minimum cost to multiply all matrices.

/*
    ABCD
    (A*B)*(C*D)
    (A*(B*C))*D
    A*(B*(C*D))

    Multiple patter and we need to find the best

    Q : arr = {10, 20, 5, 15}, N=4 means dimention of N-1=3 matrices are given
    MAT1 : 10*20
    MAT2 : 20*5
    MAT3 : 5*15

    MAT(i) = arr[i-1] * arr[i] 
*/

/*
    Way to solve Partition DP
    1) Start with entire array / block (i=start, j=end)
    2) Divide in samller part and find the base condition
    3) Try all Partitions
    4) Retrun the best possible 2 partitions
*/

class Solution {
  private:
    int recursion(vector<int> &arr, int i, int j){
        if(i==j) return 0;
        
        int mini = INT32_MAX;
        
        for(int k=i; k<j; k++){
            int steps = arr[i-1]*arr[k]*arr[j] + 
                recursion(arr, i, k) +
                recursion(arr, k+1, j);
                
            mini = min(mini, steps);
        }
        
        return mini;
    }

    int memoization(vector<int> &arr, vector<vector<int>> &dp, int i, int j){
        if(i==j) return 0;
        
        if(dp[i][j]!=-1) return dp[i][j];
        
        int mini = INT32_MAX;
        
        for(int k=i; k<j; k++){
            int steps = arr[i-1]*arr[k]*arr[j] + 
                memoization(arr, dp, i, k) +
                memoization(arr, dp, k+1, j);
                
            mini = min(mini, steps);
        }
        
        return dp[i][j]=mini;
    }

    int tabulation(vector<int> &arr){
        int n = arr.size();
        vector<vector<int>> dp(n, vector<int>(n));

        for(int i=0; i<n; i++){
            dp[i][i] = 0;
        }

        for(int i=n-1; i>=1; i--){
            // As i<j, we will start j from i+1
            for(int j=i+1; j<n; j++){
                int mini = 1e9;

                for(int k=i; k<j; k++){
                    int steps = arr[i-1]*arr[k]*arr[j] + dp[i][k] + dp[k+1][j];
                    mini = min(mini, steps);
                }

                dp[i][j] = mini;
            }
        }

        return dp[1][n-1];
    }

  public:
    int matrixMultiplication(vector<int> &arr) {
        // code here
        if(arr.size()<=1) return 0;
        
        /*  
            // Recursion Solution
            // Time Complexity : O(2^n)
            // Space Complexity : O(n) for recursion stack
            
            return recursion(arr, 1, arr.size()-1);
        */

        /*
            // Memoization Solution
            // Time Complexity : O(n^3)
            // Space Complexity : O(n^2) for dp array + O(n) for recursion stack
            
            vector<vector<int>> dp(arr.size(), vector<int>(arr.size(), -1));
            return memoization(arr, dp, 1, arr.size()-1);
        */

        /*
            // Tabulation Solution
            // Time Complexity : O(n^3)
            // Space Complexity : O(n^2) for dp array
            
            */
       return tabulation(arr);    

       /*
            // Space Optimization : is not possible in this case as we are using 2D dp array and we need to access the previous row and column values to calculate the current value. So we cannot reduce the space complexity to O(n) or O(1).
       */
    }
};


int main(){
    vector<int> arr = {10, 20, 30, 40, 30};

    Solution sol;

    cout<<sol.matrixMultiplication(arr)<<endl;
}