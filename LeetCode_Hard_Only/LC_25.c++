// Given the head of a linked list, reverse the nodes of the list k at a time, and return the modified list.

// k is a positive integer and is less than or equal to the length of the linked list. If the number of nodes is not a multiple of k then left-out nodes, in the end, should remain as it is.

// You may not alter the values in the list's nodes, only nodes themselves may be changed.

 

// Example 1:


// Input: head = [1,2,3,4,5], k = 2
// Output: [2,1,4,3,5]
// Example 2:


// Input: head = [1,2,3,4,5], k = 3
// Output: [3,2,1,4,5]
 

// Constraints:

// The number of nodes in the list is n.
// 1 <= k <= n <= 5000
// 0 <= Node.val <= 1000
 

// Follow-up: Can you solve the problem in O(1) extra memory space?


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
    ListNode* reverseKGroup(ListNode* head, int k) {
        
        int count = 0;

        ListNode* curr = head;

        while (curr && count < k) {
            count++;
            curr = curr->next;
        }

        if (count == k) {

            ListNode* prev = nullptr;
            ListNode* curr = head;
            ListNode* next_node = nullptr;
            count = 0;

            while (curr && count < k) {

                count++;
                next_node = curr->next;

                curr->next = prev;
                prev = curr;
                curr = next_node;
            }

            if (next_node) {
                head->next = reverseKGroup(next_node, k);
            }

            return prev;
        }

        return head;
    }
};



int main () {

    ListNode* head = new ListNode(1);
    head->next = new ListNode(2);
    head->next->next = new ListNode(3);
    head->next->next->next = new ListNode(4);
    head->next->next->next->next = new ListNode(5);
    head->next->next->next->next->next = new ListNode(6);
    head->next->next->next->next->next->next = new ListNode(7);
    head->next->next->next->next->next->next->next = new ListNode(8);

    ListNode* curr = head;

    cout << "Current Linked List is" << endl;

    while (curr) {
        cout << curr->val << " -> ";
        curr = curr->next;
    }

    cout << endl;


    Solution obj;
    
    int k = 2;
    ListNode* ans = obj.reverseKGroup(head, k);

    curr = ans;

    cout << "After reverse K Group my k is : " << k << endl;

    while (curr) {
        cout << curr->val << " -> ";
        curr = curr->next;
    }

    return 0;

}