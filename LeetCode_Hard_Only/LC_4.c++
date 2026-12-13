// LeetCode ============  4. 

// Given two sorted arrays nums1 and nums2 of size m and n respectively, return the median of the two sorted arrays.

// The overall run time complexity should be O(log (m+n)).

// Example 1:

// Input: nums1 = [1,3], nums2 = [2]
// Output: 2.00000
// Explanation: merged array = [1,2,3] and median is 2.
// Example 2:

// Input: nums1 = [1,2], nums2 = [3,4]
// Output: 2.50000
// Explanation: merged array = [1,2,3,4] and median is (2 + 3) / 2 = 2.5.
 

// Constraints:

// nums1.length == m
// nums2.length == n
// 0 <= m <= 1000
// 0 <= n <= 1000
// 1 <= m + n <= 2000
// -106 <= nums1[i], nums2[i] <= 106


#include <iostream>
#include <vector>
#include <climits>

using namespace std;

class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        

        // we will maintain always nums1 is smaller than nums2 because we will apply binary search always nums1 that why take T.C log(min(m, n)) 

        /*
        key inutation of this question take 1 element from nums1 and try to find medain
        again take 2 ..... m tak this is linear way to take 1 ... 2.. 3 and so an so we can apply
        binary search for this case

        we are try to put 1 to m element in left part and try to find medain on the basis of indexing
        before understand that approach you should draw run one to two test cases easily you got it

        T.C O(log(min(n, m)))
        S.C O(1)

        
        */

        if (nums1.size() > nums2.size()) {
            return findMedianSortedArrays(nums2, nums1);
        }

        int m = nums1.size();
        int n = nums2.size();

        int low = 0;
        int high = m;

        while (low <= high) {

            int mid = low + (high - low) / 2;

            int Px = mid;
            int Py = (m + n + 1)/2 - Px;

            // left half
            int x1 = (Px == 0) ? INT_MIN : nums1[Px - 1];
            int x2 = (Py == 0) ? INT_MIN : nums2[Py - 1];

            // right half
            int x3 = (Px == m) ? INT_MAX : nums1[Px];
            int x4 = (Py == n) ? INT_MAX : nums2[Py];

            if (x1 <= x4 && x2 <= x3) {

                // odd number of elements
                if ((m + n) % 2 == 1) {
                    return max(x1, x2);
                } else {
                    return (max(x1, x2) + min(x3, x4)) / 2.0;
                }
            }

            if (x1 > x4) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }

        return -1;
    }
};

int main () {

    vector<int> nums1 = {1, 2};
    vector<int> nums2 = {3, 4};

    Solution obj;

    double medain = obj.findMedianSortedArrays(nums1, nums2);


    cout << "Medain of two arrays is : " << medain << endl;
}