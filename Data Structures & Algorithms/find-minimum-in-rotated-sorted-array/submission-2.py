class Solution:
    def findMin(self, nums: List[int]) -> int:
        l_pointer = 0
        r_pointer = len(nums) - 1
        res = nums[l_pointer]
        
        while l_pointer <= r_pointer:
            r_num = nums[r_pointer]
            l_num = nums[l_pointer]

            if r_num >= l_num:
                if l_num < res:
                    return l_num
                else:
                    return res

            mid_pointer = (l_pointer + r_pointer) // 2
            mid_num = nums[mid_pointer]
            
            if mid_num < res:
                res = mid_num

            # look right
            if mid_num >= l_num:
                l_pointer = mid_pointer + 1
            # look left
            else:
                r_pointer = mid_pointer - 1
        
        return res