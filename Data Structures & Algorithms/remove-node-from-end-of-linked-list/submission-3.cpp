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

class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        
        /*
        if its just a single node, nth node will always be that node;
        so, just return a nullptr
        */

        if (head->next == nullptr){
            return nullptr;
        }

        // now assuming we aren't given the size of the list

        // dummy node that points to head, first left node
        ListNode* dummy_node = new ListNode(0, head);
        ListNode* left_node = dummy_node;
        ListNode* right_node = head;
        int count = 1;

        while (count != n){
            right_node = right_node->next;
            count++;
        }

        ListNode* prior_node = nullptr;
        
        while (right_node != nullptr){
            prior_node = left_node;
            left_node = left_node->next;

            right_node = right_node -> next;
        }

        // got to the nullptr now
        prior_node -> next = left_node -> next;
        delete left_node;

        return dummy_node -> next;
    }
};
