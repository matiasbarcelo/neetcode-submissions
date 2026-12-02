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
        
        // the number of nodes is between 1 and 30
        ListNode* node_array[30];
        ListNode* result = nullptr;
        int count = 0;
        ListNode* current_node = head;

        // fills out node array, finds count
        while (current_node != nullptr){
            node_array[count] = current_node;
            current_node = current_node -> next;
            
            count++;
        }

        // the index of interest will be our count minus n
        int index_of_interest = count - n;

        if (index_of_interest != 0){
            ListNode* next_node = node_array[index_of_interest] -> next;
            delete node_array[index_of_interest];
            node_array[index_of_interest - 1] -> next = next_node;
            result = head;
        }
        // if it is the head
        else{
            result = head->next;
            delete head;
        }

        return result;
    }
};
