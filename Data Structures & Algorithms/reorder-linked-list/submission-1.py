# Definition for singly-linked list.
# class ListNode:
#     def __init__(self, val=0, next=None):
#         self.val = val
#         self.next = next

from collections import deque

class Solution:
    def reorderList(self, head: Optional[ListNode]) -> None:
        
        # first we put all of the values in the given linked list into a deque        
        node_queue = deque[ListNode]()

        current_node = head

        while current_node:
            node_queue.append(current_node)
            current_node = current_node.next

        current_node = node_queue.popleft()
        odd = False

        while node_queue:
            if odd:
                odd = False
                next_node = node_queue.popleft()
                current_node.next = next_node
                current_node = next_node
            elif not odd:
                odd = True
                next_node = node_queue.pop()
                current_node.next = next_node
                current_node = next_node

        current_node.next = None