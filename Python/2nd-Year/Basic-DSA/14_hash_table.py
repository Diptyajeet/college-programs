"""
Program : Hash table with linear probing
Idea    : index = key % size. If the slot is taken (collision), try the next slot.
Time    : average O(1), worst O(n)
"""

SIZE = 7
EMPTY = None
DELETED = "deleted"                 # was used before, so keep searching past it

table = [EMPTY] * SIZE


def search(key):
    for i in range(SIZE):
        index = (key + i) % SIZE    # i = how many slots we skipped
        if table[index] == key:
            return index
        if table[index] is EMPTY:
            return -1
    return -1


def insert(key):
    if search(key) != -1:
        return                      # already there
    for i in range(SIZE):
        index = (key + i) % SIZE
        if table[index] in (EMPTY, DELETED):
            table[index] = key
            print(f"Insert {key} at index {index} (skipped {i})")
            return
    print("Table is full")


def delete(key):
    index = search(key)
    if index != -1:
        table[index] = DELETED


insert(50)                          # 50 % 7 = 1
insert(15)                          # 15 % 7 = 1, collision!
insert(22)                          # 22 % 7 = 1, collision again
insert(12)

print("Search 22: index", search(22))
delete(15)
print("After deleting 15")
print("Search 15: index", search(15), "(-1 = not found)")
print("Search 22: index", search(22))

# Ready-made: a Python dictionary {} is a hash table

"""
OUTPUT
------
Insert 50 at index 1 (skipped 0)
Insert 15 at index 2 (skipped 1)
Insert 22 at index 3 (skipped 2)
Insert 12 at index 5 (skipped 0)
Search 22: index 3
After deleting 15
Search 15: index -1 (-1 = not found)
Search 22: index 3
"""
