// Given an array of integers arr, find the sum of min(b), where b ranges over every (contiguous) subarray of arr. Since the answer may be large, return the answer modulo 109 + 7.

 

// Example 1:

// Input: arr = [3,1,2,4]
// Output: 17
// Explanation: 
// Subarrays are [3], [1], [2], [4], [3,1], [1,2], [2,4], [3,1,2], [1,2,4], [3,1,2,4]. 
// Minimums are 3, 1, 2, 4, 1, 1, 2, 1, 1, 1.
// Sum is 17.
// Example 2:

// Input: arr = [11,81,94,43,3]
// Output: 444
 

// Constraints:

// 1 <= arr.length <= 3 * 104
// 1 <= arr[i] <= 3 * 104

#include <iostream>
#include <vector>
#include <stack>

using namespace std;


class Solution {
public:
    

    vector<int> getNextSmallerLeft(int n, vector<int>& arr) {

        vector<int> NSL(n, -1);
        stack<int> st;

        for (int i = 0; i < n; i++) {

            while (!st.empty() && arr[i] < arr[st.top()]) {
                st.pop();
            }

            if (!st.empty()) {
                NSL[i] = st.top();
            }

            st.push(i);
        }

        return NSL;
    }

    vector<int> getNextSmallerRight(int n, vector<int>& arr) {

        vector<int> NSR(n, n);
        stack<int> st;

        for (int i = n-1; i >= 0; i--) {

            while (!st.empty() && arr[i] <= arr[st.top()]) {
                st.pop();
            }

            if (!st.empty()) {
                NSR[i] = st.top();
            }

            st.push(i);
        }

        return NSR;
    }
    
    int sumSubarrayMins(vector<int>& arr) {
        

        int n = arr.size();

        vector<int> NSL = getNextSmallerLeft(n, arr);
        vector<int> NSR = getNextSmallerRight(n, arr);

        int MOD = 1e9 + 7;

        int ans = 0;

        for (int i = 0; i < n; ++i) {

            // left side ma kha tak current element contribute karega
            int leftCount = i - NSL[i];

            // right side ma kha tak current element contribute karega
            int rightCount = NSR[i] - i;

            int total = (leftCount * rightCount) % MOD;

            ans = (ans + 1LL * total * arr[i]) % MOD;
        }

        return ans;
    }
};

int main () {

    vector<int> arr = {3, 1, 2, 4};

    Solution obj;

    int ans = obj.sumSubarrayMins(arr);

    cout << "ANS is : " << ans;
}