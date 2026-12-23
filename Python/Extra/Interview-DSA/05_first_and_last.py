"""
Program : First and last position using binary search
Idea    : When the key is found, save it and KEEP searching on the left (first) or right (last).
Time    : O(log n)
"""

def find(a, key, find_first):
    low, high = 0, len(a) - 1
    answer = -1
    while low <= high:
        mid = (low + high) // 2
        if a[mid] == key:
            answer = mid            # save it, but do not stop
            if find_first:
                high = mid - 1
            else:
                low = mid + 1
        elif a[mid] < key:
            low = mid + 1
        else:
            high = mid - 1
    return answer


a = [1, 2, 4, 4, 4, 7, 9]
key = 4
first, last = find(a, key, True), find(a, key, False)
print("Array:", *a)
print(f"First position of {key} =", first)
print(f"Last position of {key} =", last)
print("Count =", 0 if first == -1 else last - first + 1)
# Ready-made: bisect_left and bisect_right in the bisect module

"""
OUTPUT
------
Array: 1 2 4 4 4 7 9
First position of 4 = 2
Last position of 4 = 4
Count = 3
"""
