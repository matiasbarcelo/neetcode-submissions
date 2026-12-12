#include <set>

class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        set<int> given_nums;
        for (const auto& num : nums){
            if (given_nums.find(num) == given_nums.end()){
                given_nums.insert(num);
            }
            else{
                return num;
            }
        }
    }
};
