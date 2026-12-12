#include <set>

class Solution {
public:
    int findDuplicate(vector<int>& nums) {
        // floyd's algorithm
        int index_slow = 0;
        int index_fast = 0;
        bool same = false;

        while (not same){
            // slow just gets the next index
            index_slow = nums.at(index_slow);

            // slow does two index increments
            index_fast = nums.at(index_fast);
            index_fast = nums.at(index_fast);

            if (index_slow == index_fast){
                same = true;
            }
        }

        same = false;
        int second_slow_pointer = 0;

        while (not same){
            index_slow = nums.at(index_slow);
            second_slow_pointer = nums.at(second_slow_pointer);

            if(index_slow == second_slow_pointer){
                same = true;
            }
        }

        return second_slow_pointer;
    }
};
