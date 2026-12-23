"""
Program : Student records
Idea    : Keep related data (roll, name, marks) together as one record.
Time    : O(n)
"""

# A dictionary keeps related data together, like a struct in C
students = [
    {"roll": 1, "name": "Amit", "marks": 78.5},
    {"roll": 2, "name": "Priya", "marks": 91.0},
    {"roll": 3, "name": "Rahul", "marks": 66.0},
]
top = students[0]

print("Roll  Name    Marks")
for s in students:
    print(f"{s['roll']:<5} {s['name']:<7} {s['marks']}")    # :<5 = 5 places, left
    if s["marks"] > top["marks"]:
        top = s                     # remember the best student

print("Topper:", top["name"])

"""
OUTPUT
------
Roll  Name    Marks
1     Amit    78.5
2     Priya   91.0
3     Rahul   66.0
Topper: Priya
"""
