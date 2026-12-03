class Solution {
public:
    int search(vector<int>& nums, int target) {
        // initialize l and r pointers
        int l_pointer = 0;
        int r_pointer = nums.size() - 1;
        int m_pointer;
        int l_num;
        int r_num;
        int m_num;

        while (l_pointer <= r_pointer){
            // get middle pointer
            m_pointer = (l_pointer + r_pointer) / 2;

            // get all the nums
            l_num = nums.at(l_pointer);
            m_num = nums.at(m_pointer);
            r_num = nums.at(r_pointer);

            // first check to see if m_num is the target
            if (m_num == target){
                return m_pointer;
            }
            if (l_num == target){
                return l_pointer;
            }
            if (r_num == target){
                return r_pointer;
            }

            // if the target we are looking for is less than
            // the l_num & the m_num is greater than or equal to l_num
            // we shift our l_pointer = m_pointer + 1
            // and search right.
            if (target < l_num and m_num >= l_num){
                l_pointer = m_pointer + 1;
                continue;
            }

            // search right inclusive
            if (target < l_num and m_num < l_num){
                int index_prior_to_m = m_pointer - 1;
                if (nums.at(index_prior_to_m) <= m_num){
                    l_pointer = m_pointer - 1;
                }
                else{
                    l_pointer = m_pointer;
                }
                continue;
            }

            // If target is greater than or equal to l_num and m_num greater or equal to
            // l_num, and target less than or equal to m_num then r_pointer = m_pointer and
            // we search left inclusive
            if (target >= l_num and m_num >= l_num and target < m_num){
                r_pointer = m_pointer - 1;
                continue;
            }

            // If target is greater than or equal to l_num and m_num greater than or equal to
            // l_num, and target more than m_num then we shift our l_pointer = m_pointer + 1
            // and search right.
            if (target >= l_num and m_num >= l_num and target > m_num){
                l_pointer = m_pointer + 1;
                continue;
            }
            
            // search left
            if (target >= l_num and m_num < l_num){
                r_pointer = m_pointer - 1;
                continue;
            }
        }
        return -1;
    }
};
