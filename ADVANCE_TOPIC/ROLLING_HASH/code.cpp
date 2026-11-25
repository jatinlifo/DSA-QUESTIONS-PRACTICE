
#include <bits/stdc++.h>
using namespace std;

int main() {

    vector<int> nums = {1, 2, 3, 4, 5};

    int n = nums.size();
    int k = 3;

    long long base = 10;
    long long power = 1;
    long long hash = 0;

    // Calculate base^(k-1)
    for (int i = 1; i < k; i++) {
        power *= base;
    }

    // Calculate first window hash
    for (int i = 0; i < k; i++) {
        hash = hash * base + nums[i];
    }

    cout << "Hash: " << hash << endl;

    // Rolling Hash
    for (int i = k; i < n; i++) {

        long long oldVal = nums[i - k];
        long long newVal = nums[i];

        // Remove outgoing element
        hash = hash - oldVal * power;

        // Add incoming element
        hash = hash * base + newVal;

        cout << "Hash: " << hash << endl;
    }

    return 0;
}