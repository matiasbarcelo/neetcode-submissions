/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* next;
    Node* random;
    
    Node(int _val) {
        val = _val;
        next = NULL;
        random = NULL;
    }
};
*/

/* 
    I have map 1 - a map with a key of the OG address already passed and a value of the copied address &
    map 2 - a map of where those passed addresses point randomly originally and a value of their copies

    0: address of null
    1: address of 3
    2: address of 0, 0 in set 1 so point at that copy
    3: address of 1, 1 in set 1 so point at that copy, 3 is in the addres point rand
    4: null
*/ 

#include <map>
#include <vector>

class Solution {
public:
    Node* copyRandomList(Node* head) {
        if (head == nullptr){
            return nullptr;
        }
        Node* current_node = head;
        Node* prior_node = nullptr;
        Node* copy_head;
        map<Node*, Node*> map_1;
        map<Node*, vector<Node*>> map_2;

        while (current_node != nullptr){
            // creates a copy
            Node* copy_current_node = new Node(current_node -> val);
            
            // if we have already passed and thus made a copy of what the current node
            // random points to, make the copy point at that
            if (map_1.contains(current_node -> random)){
                copy_current_node -> random = map_1[current_node -> random];
            }
            // otherwise, that means random is in the future and must be in kept track of
            // in map_2

            // doesn't work when it's pointed at randomly more than one time without using vector
            // we can make it a vector and just go through it
            else{
                // unless it's nullptr obv
                if (current_node -> random != nullptr){
                    map_2[current_node -> random].push_back(current_node);
                }
            }

            // then add the copy to the 1st map since we've "passed it" now
            map_1[current_node] = copy_current_node;

            // if the current node we are looking at was pointed at randomly by a prior node
            if (map_2.contains(current_node)){
                // the value in map_2 should be the OG addresses which we can look up the copy
                // of in map_1
                vector<Node*> og_addresses_list = map_2[current_node];

                // iterate through the vector and do the following
                for (const auto& address : og_addresses_list){
                    Node* copy_of_address = map_1[address];
                    // now the copy of the og address must point at the current node's copy
                    copy_of_address -> random = copy_current_node;
                }
            }
            
            // here we just make sure we can return the copy head
            if (current_node == head){
                copy_head = copy_current_node;
                prior_node = copy_current_node;
                current_node = current_node -> next;
                continue;
            }
            else{
                prior_node -> next = copy_current_node;
                prior_node = copy_current_node;
            }

            current_node = current_node -> next;
        }

        return copy_head;
        
    }
};
