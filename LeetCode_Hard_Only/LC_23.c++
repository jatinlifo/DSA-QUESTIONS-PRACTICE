// You are given an array of k linked-lists lists, each linked-list is sorted in ascending order.

// Merge all the linked-lists into one sorted linked-list and return it.

 

// Example 1:

// Input: lists = [[1,4,5],[1,3,4],[2,6]]
// Output: [1,1,2,3,4,4,5,6]
// Explanation: The linked-lists are:
// [
//   1->4->5,
//   1->3->4,
//   2->6
// ]
// merging them into one sorted linked list:
// 1->1->2->3->4->4->5->6
// Example 2:

// Input: lists = []
// Output: []
// Example 3:

// Input: lists = [[]]
// Output: []
 

// Constraints:

// k == lists.length
// 0 <= k <= 104
// 0 <= lists[i].length <= 500
// -104 <= lists[i][j] <= 104
// lists[i] is sorted in ascending order.
// The sum of lists[i].length will not exceed 104.


/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */




#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class ListNode {

public:

    ListNode* next;
    int val;

    ListNode(int x) {
        next = nullptr;
        val = x;
    }
};


class Solution {
public:
    ListNode* mergeKLists(vector<ListNode*>& lists) {
        

        auto lambda = [](ListNode* node1, ListNode* node2) {

            return node1->val > node2->val;
        };

        priority_queue<ListNode*, vector<ListNode*>, decltype(lambda)> pq(lambda);

        for (ListNode* node : lists) {

            if (node != nullptr) {
                pq.push(node);
            }
        }

        if (pq.empty()) {
            return nullptr;
        }

        ListNode* head = pq.top();
        pq.pop();

        if (head->next) {
            pq.push(head->next);
        }

        ListNode* tail = head;

        while (!pq.empty()) {

            ListNode* curr = pq.top();
            pq.pop();

            tail->next = curr;
            tail = tail->next;

            if (curr->next) {
                pq.push(curr->next);
            }
        }

        return head;
    }
};

int main () {

    vector<vector<int>> inputs = {
        {1, 2, 3},
        {1, 4, 5},
        {2, 6}
    };

    vector<ListNode*> lists;

    for (auto& arr : inputs) {

        ListNode* head = new ListNode(arr[0]);
        ListNode* tail = head;

        for (int i = 1; i < arr.size(); i++) {

            tail->next = new ListNode(arr[i]);
            tail = tail->next;
        }

        lists.push_back(head);
    }

    Solution obj;

    ListNode* ans = obj.mergeKLists(lists);

    ListNode* curr = ans;

    cout << "Sorted List is :" << endl;

    while (curr) {
        cout << curr->val << " -> ";

        curr = curr->next;
    }

    return 0;
}