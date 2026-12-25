"""
Program : LRU cache: remove the least recently used item
Idea    : A table finds an item fast, and a linked list keeps the order from newest to oldest.
Time    : O(1) for get and put
"""

from collections import OrderedDict


# OrderedDict is a dictionary with a linked list inside, so it remembers the order.
# The C version shows how to make both parts yourself.
class LRUCache:
    def __init__(self, capacity):       # capacity must be 1 or more
        self.capacity = capacity
        self.items = OrderedDict()      # first = oldest, last = newest

    def get(self, key):
        if key not in self.items:
            return -1
        self.items.move_to_end(key)     # used now, so it becomes the newest
        return self.items[key]

    def put(self, key, value):
        if key in self.items:
            self.items.move_to_end(key)
        elif len(self.items) == self.capacity:
            self.items.popitem(last=False)      # remove the oldest
        self.items[key] = value


c = LRUCache(2)
c.put(1, 10)
c.put(2, 20)
print("Get 1:", c.get(1))
c.put(3, 30)                            # full: 2 is the oldest, so it goes out
print("After putting 3, get 2:", c.get(2))
c.put(4, 40)                            # now 1 goes out
print("After putting 4, get 1:", c.get(1))
print("Get 3:", c.get(3))
print("Get 4:", c.get(4))

"""
OUTPUT
------
Get 1: 10
After putting 3, get 2: -1
After putting 4, get 1: -1
Get 3: 30
Get 4: 40
"""
