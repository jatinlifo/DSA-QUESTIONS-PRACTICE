// You are given an integer array nums.

// Find the minimum length of a subarray that is not identical to any other subarray in nums.

// Return an integer denoting the minimum possible length of such a subarray.

// Two subarrays are considered identical if they have the same length and the same elements in corresponding positions.

 

// Example 1:

// Input: nums = [3,3,3]

// Output: 3

// Explanation:

// Subarrays of length 1: [3] → appears 3 times
// Subarrays of length 2: [3, 3] → appears 2 times
// Subarrays of length 3: [3, 3, 3] → appears once
// The subarray [3, 3, 3] is unique, so the smallest unique subarray length is 3.

// Example 2:

// Input: nums = [2,1,2,3,3]

// Output: 1

// Explanation:

// Subarrays of length 1:

// [2] → appears 2 times
// [1] → appears once
// [3] → appears 2 times
// The subarray [1] is unique, so the smallest unique subarray length is 1.
// Example 3:

// Input: nums = [1,1,2,2,1]

// Output: 2

// Explanation:

// Subarrays of length 1:

// [1] → appears 3 times
// [2] → appears 2 times
// Subarrays of length 2:

// [1, 1] → appears once
// [1, 2] → appears once
// [2, 2] → appears once
// [2, 1] → appears once
// There is at least one subarray of length 2 that is unique, so the smallest unique subarray length is 2.
 

// Constraints:

// 1 <= nums.length <= 105
// 1 <= nums[i] <= 105


#include <bits/stdc++.h>

using namespace std;

class Solution {
public:
    
    const int MOD = 1e9 + 7;
    long long findPower(long long a, long long b) {

        if (b == 0) {
            return 1;
        }

        long long half = findPower(a, b / 2);

        long long ans = (half * half) % MOD;

        if (b % 2 == 1) {
            ans = (ans * a) % MOD;
        }

        return ans;
    }

    bool can(vector<int>& nums, int k) {

        unordered_map<long long, int> map;
        int n = nums.size();

        long long base = 10;
        long long hash = 0;

        long long power = findPower(base, k-1);

        // for (int i = 1; i < k; ++i) {
        //     power = (power * base) % MOD;
        // }

        /*
        number will make 112
        for k = 3 and new number is 3 how to remove first one 
        i want to make 123 and remove first 1 then we can do this 
        power = pow(base, k-1)
        power = 100
        
        number = 112 - power + newVal
        number = 112 - 100 + newVal
        number = 12 * base + newVal
        number = 12 * 10 + 3
        123 number will become
        */

        for (int i = 0; i < k; i++)  {
            hash = (hash * base + nums[i]) % MOD;
        }

        map[hash]++;

        for (int i = k; i < n; i++) {

            int oldVal = nums[i-k];
            int newVal = nums[i];

            hash = (hash - oldVal * power % MOD + MOD) % MOD;

            hash = (hash * base + newVal) % MOD;

            map[hash]++;
        }

        for (auto& it : map) {

            if (it.second == 1) return true;
        }

        return false;
    }
    int smallestUniqueSubarray(vector<int>& nums) {
        
        int n = nums.size();

        int low = 1;
        int high = n;
        int ans = high;

        while (low <= high) {

            int mid = low + (high - low) / 2;

            if (can(nums, mid)) {
                ans = mid;
                high = mid -1;
            } else {
                low = mid + 1;
            }
        }

        return ans;
    }
};