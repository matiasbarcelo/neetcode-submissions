/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

#include <tuple>

class Solution {
public:

     tuple<bool, bool, TreeNode*> dfsLRN(TreeNode* node, TreeNode* p, TreeNode* q) {
 
         if (node == nullptr) {
             return {false, false, nullptr};
         }
 
         // we have l and r nodes to check
         tuple<bool, bool, TreeNode*> l_node_check = dfsLRN(node->left, p, q);
         tuple<bool, bool, TreeNode*> r_node_check = dfsLRN(node->right, p, q);
 
         // check to see if the answer is already there, if so just return it
         bool l_answer = get<1>(l_node_check);
         bool r_answer = get<1>(r_node_check);
 
         if (l_answer){
             return l_node_check;
         }
         
         if (r_answer){
             return r_node_check;
         }
 
         // if both l and r's first bool are true and we haven't found an answer yet, then it is this node
         bool l_first_bool = get<0>(l_node_check);
         bool r_first_bool = get<0>(r_node_check);
 
         if (l_first_bool and r_first_bool) {
             return {true, true, node};
         }
 
         // now we check to see if current node is p or q
         bool node_is_p_or_q;
 
         if (node == p or node == q) {
             node_is_p_or_q = true;
         }
         else {
             node_is_p_or_q = false;
         }
 
         /*
            if one of l and r's first bool are true and this node is p or q and we haven't found an answer yet,
            then it is this node
         */
 
         if ((l_first_bool or r_first_bool) and node_is_p_or_q){
             return {true, true, node};
         }
         /*
            if any of the priors were p or q, or if we found it as this node return the
            first node as true
        */
         else if (l_first_bool or r_first_bool or node_is_p_or_q){
             return {true, false, nullptr};
         }
         // otherwise, return everything false and nullptr
         else {
             return {false, false, nullptr};
         }
 
     }

    TreeNode* lowestCommonAncestor(TreeNode* root, TreeNode* p, TreeNode* q) {
        // we do depth first search
        tuple<bool, bool, TreeNode*> dfs_res = dfsLRN(root, p, q);

        // result should be third element in tuple
        return get<2>(dfs_res);
    }
};
