// Given an unsorted integer array nums. Return the smallest positive integer that is not present in nums.

// You must implement an algorithm that runs in O(n) time and uses O(1) auxiliary space.

 

// Example 1:

// Input: nums = [1,2,0]
// Output: 3
// Explanation: The numbers in the range [1,2] are all in the array.
// Example 2:

// Input: nums = [3,4,-1,1]
// Output: 2
// Explanation: 1 is in the array but 2 is missing.
// Example 3:

// Input: nums = [7,8,9,11,12]
// Output: 1
// Explanation: The smallest positive integer 1 is missing.
 

// Constraints:

// 1 <= nums.length <= 105
// -231 <= nums[i] <= 231 - 1


#include <iostream>
#include <vector>
#include <unordered_set>

using namespace std;

class Solution {
public:
    int firstMissingPositive(vector<int>& nums) {
        
        // Approach 1 using set T.C O(n), S.C O(n)
        unordered_set<int> set(begin(nums), end(nums));

        int i = 1;
        while (true) {

            if (!set.count(i)) {
                return i;
            }

            i++;
        }

        // Approach 2 using cricular sorting T.C O(n), S.C O(1)
        int n = nums.size();

        for (int i = 0; i < n; ++i) {

            while (nums[i] > 0 && nums[i] <= n && nums[i] != nums[nums[i] - 1]) {
                swap(nums[i], nums[nums[i] - 1]);
            }
        }

        for (int i = 0; i < n; ++i) {

            if (i+1 != nums[i]) return i + 1;
        }

        return n + 1;
    }
};


int main () {

    vector<int> nums = {1, 2, 0};

    Solution obj;

    int ans = obj.firstMissingPositive(nums);

    cout << "First Missing is : " << ans;

    return 0;
}