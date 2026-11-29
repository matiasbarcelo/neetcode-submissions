class Solution:
    def findMin(self, nums: List[int]) -> int:
        # For edge case where there is only one num, that only num will be the min num
        if len(nums) == 1:
            return nums[0]

        # Get a first max and first min to get an "initial" range
        # then analyze that with the "left over" or "inverse" range

        # first find the first range's max O(logn)
        curr_max_index = (len(nums) - 1) // 2
        curr_max = nums[curr_max_index]
        
        # get a l and r bound
        r_bound = len(nums) - 1
        l_bound = curr_max_index + 1

        while l_bound <= r_bound:
            # get the next index and its num
            next_index = (l_bound + r_bound) // 2
            next_num = nums[next_index]

            # if its less than the curr_max, set right bound just to the left of next_index
            if next_num < curr_max:
                r_bound = next_index - 1
            # otherwise, make it the curr_max_index and curr_max & set l_bound just to the right of next_index
            elif next_num >= curr_max:
                curr_max_index = next_index
                curr_max = next_num
                l_bound = next_index + 1

        # next find the first range's min O(logn)
        curr_min_index = (len(nums) - 1) // 2
        curr_min = nums[curr_max_index]
        
        # get a l and r bound
        r_bound = curr_min_index - 1
        l_bound = 0

        while l_bound <= r_bound:
            # get the next index and its num
            next_index = (l_bound + r_bound) // 2
            next_num = nums[next_index]

            # if its less than the curr_max, set right bound just to the left of next_index
            if next_num > curr_max:
                l_bound = next_index + 1
            # otherwise, make it the curr_max_index and curr_max & set l_bound just to the right of next_index
            elif next_num <= curr_max:
                curr_min_index = next_index
                curr_min = next_num
                r_bound = next_index - 1

        # we know if it's the entire range for the first range, it rotated n times and thus the minimum
        # will be the first index

        if curr_min_index == 0 and curr_max_index == len(nums) - 1:
            return nums[0]

        # otherwise we have to find the "left over" or "inverse range" and compare its
        # lowest index to the lowest index of this first found range

        # there's two scenarios, with m being a point between zero and n
        # either this first found range is [0,m] or [m,n]
        # case 1: if initial is [0,m], then the "left over" will be [m+1,n] 
        # case 2: if initial is [m,n], then the "left over" will be [0,m-1]

        # Either nums[0] is compared to m+1 or m depending on case 1 or 2
        compare_index = None

        # if curr_min_index == 0, case 1
        if curr_min_index == 0:
            compare_index = curr_max_index + 1
        # otherwise, case 2
        else:
            compare_index = curr_min_index

        first_num = nums[0]
        compare_num = nums[compare_index]

        if first_num <= compare_num:
            return first_num
        else:
            return compare_num
        