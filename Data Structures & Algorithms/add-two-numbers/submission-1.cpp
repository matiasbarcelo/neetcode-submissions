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

#include <vector>

class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        // so the most a two nodes added together can be is 18 (9 + 9)
        // so if the sum // 10 is 1, then you will have a carry, otherwise you wont

        ListNode* current_l1_node = l1;
        ListNode* current_l2_node = l2;
        ListNode* res;
        ListNode* prior_res = nullptr;
        bool carry = false;
        int l1_num;
        int l2_num;
        int current_sum;
        int current_val;

        // while both are not nullptrs
        while (current_l1_node != nullptr or current_l2_node != nullptr){

            // get the current sum of three scenarios
            if (current_l1_node != nullptr and current_l2_node != nullptr){
                l1_num = current_l1_node -> val;
                l2_num = current_l2_node -> val;
                current_sum = l1_num + l2_num;
                current_l1_node = current_l1_node -> next;
                current_l2_node = current_l2_node -> next;
            }
            
            else if (current_l1_node != nullptr){
                current_sum = current_l1_node -> val;
                current_l1_node = current_l1_node -> next;
            }

            else{
                current_sum = current_l2_node -> val;
                current_l2_node = current_l2_node -> next;
            }

            
            // if there's a carry add one to current sum
            if (carry){
                current_sum++;
            }

            if (current_sum / 10 > 0){
                carry = true;
            }
            else{
                carry = false;
            }

            current_val = current_sum % 10;

            if (prior_res == nullptr){
                res = new ListNode(current_val);
                prior_res = res;
            }
            else{
                ListNode* current_node = new ListNode(current_val);
                prior_res -> next = current_node;
                prior_res = current_node;
            }
        }

        if (carry){
            ListNode* current_node = new ListNode(1);
            prior_res -> next = current_node;
        }

        return res;

    }
};
