// Given a string containing just the characters '(' and ')', return the length of the longest valid (well-formed) parentheses substring.

 

// Example 1:

// Input: s = "(()"
// Output: 2
// Explanation: The longest valid parentheses substring is "()".
// Example 2:

// Input: s = ")()())"
// Output: 4
// Explanation: The longest valid parentheses substring is "()()".
// Example 3:

// Input: s = ""
// Output: 0
 

// Constraints:

// 0 <= s.length <= 3 * 104
// s[i] is '(', or ')'.


#include <iostream>
#include <stack>
#include <string>


using namespace std;

class Solution {
public:
    int longestValidParentheses(string s) {
        
        int n = s.length();
        int ans = 0;

        //Approach 1 using stack T.C O(n),   S.C O(n)
        stack<int> st;
        st.push(-1);

        for (int i = 0; i < n; ++i) {

            if (s[i] == '(') {
                st.push(i);
            } else {

                st.pop();

                if (st.empty()) { // substring ka start hona ka start - 1 wala index
                    st.push(i);
                }

                ans = max(ans, i - st.top());
            }
        }


        //Approach 2 using two variables only T.C O(n), S.C O(1)
        int open = 0;
        int close = 0;

        for (char& ch : s) {

            if (ch == '(') {
                open++;
            } else {
                close++;
            }

            if (open == close) {
                ans = max(ans, open + close);
            }

            if  (close > open) {
                open = 0;
                close = 0;
            }
        }

        open = 0;
        close = 0;

        for (int i = n-1; i >= 0; i--) {

            if (s[i] == '(') {
                open++;
            } else {
                close++;
            }

            if (open == close) {
                ans = max(ans, open + close);
            }

            if (open > close) {
                open = 0;
                close = 0;
            }
        }

        return ans;
    }
};


int main () {

    string s = "(()";

    Solution obj;

    int ans = obj.longestValidParentheses(s);

    cout << "Longest Length is : " << ans << endl;


    return 0;
}