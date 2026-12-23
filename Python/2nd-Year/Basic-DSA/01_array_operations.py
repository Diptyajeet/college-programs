"""
Program : Array insert, delete and traverse
Idea    : Insert shifts elements right. Delete shifts elements left.
Time    : O(n)
"""

def insert(a, pos, value):
    a.append(None)                          # make one extra place
    for i in range(len(a) - 1, pos, -1):    # shift right from the end
        a[i] = a[i - 1]
    a[pos] = value


def delete_at(a, pos):
    for i in range(pos, len(a) - 1):        # shift left to fill the gap
        a[i] = a[i + 1]
    a.pop()                                 # remove the extra last place


a = [10, 20, 30, 40]
print("Start:             ", *a)
insert(a, 2, 25)
print("Insert 25 at 2:    ", *a)
delete_at(a, 0)
print("Delete at index 0: ", *a)

# Ready-made: a.insert(2, 25) and a.pop(0)

"""
OUTPUT
------
Start:              10 20 30 40
Insert 25 at 2:     10 20 25 30 40
Delete at index 0:  20 25 30 40
"""
