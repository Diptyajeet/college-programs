"""
Program : Greatest of four numbers
Idea    : Assume the first is greatest, then replace it whenever a bigger one is found.
Time    : O(1)
"""

numbers = list(map(int, input("Enter four numbers: ").split()))

# Our own logic
greatest = numbers[0]               # assume the first is greatest
for x in numbers:
    if x > greatest:
        greatest = x
print("Greatest number =", greatest)

# Python also has a ready-made max()
print("Using max() =", max(numbers))

"""
OUTPUT
------
Enter four numbers: 12 45 7 30
Greatest number = 45
Using max() = 45
"""
