// Given an input string (s) and a pattern (p), implement wildcard pattern matching with support for '?' and '*' where:

// '?' Matches any single character.
// '*' Matches any sequence of characters (including the empty sequence).
// The matching should cover the entire input string (not partial).

 

// Example 1:

// Input: s = "aa", p = "a"
// Output: false
// Explanation: "a" does not match the entire string "aa".
// Example 2:

// Input: s = "aa", p = "*"
// Output: true
// Explanation: '*' matches any sequence.
// Example 3:

// Input: s = "cb", p = "?a"
// Output: false
// Explanation: '?' matches 'c', but the second letter is 'a', which does not match 'b'.
 

// Constraints:

// 0 <= s.length, p.length <= 2000
// s contains only lowercase English letters.
// p contains only lowercase English letters, '?' or '*'.

#include <iostream>
#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    
    bool solve(int i, int j, string& s, string& p, vector<vector<int>>& dp) {

        // if both have mathced return true
        if (i == s.length() && j == p.length()) {
            return true;
        }

        // my pattern is complete but s still remaining return false
        if (j == p.length()) {
            return false;
        }

        // my s is complete but pattern is not complete there are two options pattern ka last ma *** huva toh
        // ya empty substrings ko bhi represent kar sakta hai isliya we need to check last tak kitna * hai
        // inka bich koi bhi char aaya like **a* toh return false yahi kar dega q ki is a ko hum match nahi kar 
        // sakta bcz my s complete ho chuka hai

        if (i == s.length()) {

            while (j < p.length() && p[j] == '*') {
                j++;
            }

            return j == p.length();
        }

        if (dp[i][j] != -1) {
            return dp[i][j];
        }

        if (s[i] == p[j]) {
            return dp[i][j] = solve(i+1, j+1, s, p, dp);
        }

        if (p[j] == '?') {
            return dp[i][j] = solve(i+1, j+1, s, p, dp);
        }

        if (p[j] == '*') {
            bool take = solve(i+1, j, s, p, dp);
            bool not_take = solve(i, j+1, s, p, dp);

            return dp[i][j] = take || not_take;
        }

        return dp[i][j] = false;
    }
    bool isMatch(string s, string p) {
        

        int n = s.length();
        int m = p.length();


        // Top Down 
        // vector<vector<int>> dp(n+1, vector<int>(m+1, -1));

        // return solve(0, 0, s, p, dp);

        // Bottom up

        //     vector<vector<int>> dp(n+1, vector<int>(m+1, 0));

        //     dp[n][m] = 1;
            
        //     int j = m-1;

        //     while (j >= 0 && p[j] == '*') j--;
            
        //     j++;

        //     // base case string like abc*** c ka bad ka pattern toh alwasy valid hoga
        //     while (j <= m) {
        //         dp[n][j] = 1;
        //         j++;
        //     }


        //     for (int i = n-1; i >= 0; i--) {
        //         for (int j = m-1; j >= 0; j--) {

        //             if (s[i] == p[j]) {
        //                 dp[i][j] = dp[i+1][j+1];
        //             } else if (p[j] == '?') {
        //                 dp[i][j] = dp[i+1][j+1];
        //             } else if (p[j] == '*') {

        //                 bool take = dp[i+1][j];
        //                 bool not_take = dp[i][j+1];

        //                 dp[i][j] = take || not_take;
        //             } else {
        //                 dp[i][j] = false;
        //             }
        //         }
        //     }

        //     return dp[0][0];
        // }


        //Approach 3 reduce space 2d to 1d dp
        vector<int> next(m+1, 0);
        vector<int> curr(m+1, 0);

        next[m] = 1;
        
        int j = m-1;

        while (j >= 0 && p[j] == '*') j--;
        
        j++;

        // base case string like abc*** c ka bad ka pattern toh alwasy valid hoga
        while (j <= m) {
            next[j] = 1;
            j++;
        }


        for (int i = n-1; i >= 0; i--) {
            for (int j = m-1; j >= 0; j--) {

                if (s[i] == p[j]) {
                    curr[j] = next[j+1];
                } else if (p[j] == '?') {
                    curr[j] = next[j+1];
                } else if (p[j] == '*') {

                    bool take = next[j];
                    bool not_take = curr[j+1];

                    curr[j] = take || not_take;
                } else {
                    curr[j] = false;
                }
            }

            next = curr;
        }

        return next[0];

    }
};

int main () {

    string s = "aa";
    string p = "a";

    Solution obj;

    bool ans = obj.isMatch(s, p);

    if (ans) {
        cout << "Matched successfully" << endl;
    } else {
        cout << "Matched Failed" << endl;
    }

    return 0;
}