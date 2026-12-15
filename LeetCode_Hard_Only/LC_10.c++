// Given an input string s and a pattern p, implement regular expression matching with support for '.' and '*' where:

// '.' Matches any single character.​​​​
// '*' Matches zero or more of the preceding element.
// Return a boolean indicating whether the matching covers the entire input string (not partial).

 

// Example 1:

// Input: s = "aa", p = "a"
// Output: false
// Explanation: "a" does not match the entire string "aa".
// Example 2:

// Input: s = "aa", p = "a*"
// Output: true
// Explanation: '*' means zero or more of the preceding element, 'a'. Therefore, by repeating 'a' once, it becomes "aa".
// Example 3:

// Input: s = "ab", p = ".*"
// Output: true
// Explanation: ".*" means "zero or more (*) of any character (.)".
 

// Constraints:

// 1 <= s.length <= 20
// 1 <= p.length <= 20
// s contains only lowercase English letters.
// p contains only lowercase English letters, '.', and '*'.
// It is guaranteed for each appearance of the character '*', there will be a previous valid character to match.

#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Solution {
public:

    bool solve(int i, int j, string& s, string& p, vector<vector<int>>& dp) {

        if (j == p.length()) {
            return i == s.length();
        }

        if (dp[i][j] != -1) {
            return dp[i][j];
        }

        bool first_char_matched = false;

        if (i < s.length() && (s[i] == p[j] || p[j] == '.')) {
            first_char_matched = true;
        }

        if (j+1 < p.length() && p[j+1] == '*') {

            bool not_take = solve(i, j+2, s, p, dp);
            bool take =  first_char_matched && solve(i+1, j, s, p, dp);

            return dp[i][j] = not_take || take;
        }

        return dp[i][j] = first_char_matched && solve(i+1, j+1, s, p, dp);
    }

    bool isMatch(string s, string p) {
        
        vector<vector<int>> dp(s.length()+1, vector<int>(p.length()+1, -1));
        
        return solve(0, 0, s, p, dp);
    }
};

int main () {

    string s = "aa";
    string p = "a";

    Solution obj;

    bool ans = obj.isMatch(s, p);

    if (ans) {
        cout << "S is find in pattern P";
    } else {
        cout << "S is not find in pattern P";
    }

    return 0;
}