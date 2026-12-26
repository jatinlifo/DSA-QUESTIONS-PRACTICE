// Given n non-negative integers representing an elevation map where the width of each bar is 1, compute how much water it can trap after raining.

 

// Example 1:


// Input: height = [0,1,0,2,1,0,1,3,2,1,2,1]
// Output: 6
// Explanation: The above elevation map (black section) is represented by array [0,1,0,2,1,0,1,3,2,1,2,1]. In this case, 6 units of rain water (blue section) are being trapped.
// Example 2:

// Input: height = [4,2,0,3,2,5]
// Output: 9
 

// Constraints:

// n == height.length
// 1 <= n <= 2 * 104
// 0 <= height[i] <= 105


#include <iostream>
#include <vector>

using namespace std;

class Solution {
public:
    
    vector<int> getLeftMax(int& n, vector<int>& height) {

        vector<int> leftMax(n);

        leftMax[0] = height[0];

        for (int i = 1; i  < n; ++i) {
            leftMax[i] = max(height[i], leftMax[i-1]);
        }

        return leftMax;
    }

    vector<int> getRightMax(int& n, vector<int>& height) {

        vector<int> rightMax(n);

        rightMax[n-1] = height[n-1];

        for (int i = n-2; i >= 0; i--) {
            rightMax[i] = max(height[i], rightMax[i+1]);
        }

        return rightMax;
    }
    
    int trap(vector<int>& height) {
        
        int n = height.size();

        // vector<int> leftMax = getLeftMax(n, height);
        // vector<int> rightMax = getRightMax(n, height);


        // int totalWater = 0;

        // for (int i = 0; i < n; ++i) {

        //     totalWater += min(leftMax[i], rightMax[i]) - height[i];
        // }

         //Approach 2 using two pointer track current max left and right side

        int leftMax = 0;
        int rightMax = 0;
        int totalWater = 0;
        int left = 0;
        int right = n-1;

        while (left <= right) {

            leftMax = max(leftMax, height[left]);
            rightMax = max(rightMax, height[right]);

            if (leftMax <= rightMax) {
                totalWater += leftMax - height[left];
                left++;
            } else {
                totalWater += rightMax - height[right];
                right--;
            }
        }

        return totalWater;
    }
};

int main () {

    vector<int> height = {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1};

    Solution obj;

    int ans = obj.trap(height);

    cout << "Maximum Water is : " << ans << endl;

    return 0;
}