"""
Program : List, tuple, set and dictionary
Idea    : list = ordered, tuple = cannot change, set = no duplicates, dict = key and value.
Time    : search: list O(n), set and dict O(1)
"""

# list: ordered, can change
marks = [78, 91, 66]
marks.append(85)
marks.sort()
print("list:", marks, " first =", marks[0], " last =", marks[-1])

# tuple: ordered, CANNOT change. Good for fixed data
point = (3, 4)
x, y = point                        # unpacking
print("tuple:", point, " x =", x, " y =", y)

# set: no duplicates, very fast search
a = {1, 2, 3, 3, 2}
b = {3, 4}
print("set:", a, " common:", a & b, " all:", a | b, " only in a:", a - b)

# dict: key -> value, very fast search
student = {"name": "Amit", "marks": 78}
student["city"] = "Kolkata"         # add a new key
print("dict:", student)
print("Safe reading:", student.get("phone", "not given"))   # no error
for key, value in student.items():
    print("  ", key, "->", value)

"""
OUTPUT
------
list: [66, 78, 85, 91]  first = 66  last = 91
tuple: (3, 4)  x = 3  y = 4
set: {1, 2, 3}  common: {3}  all: {1, 2, 3, 4}  only in a: {1, 2}
dict: {'name': 'Amit', 'marks': 78, 'city': 'Kolkata'}
Safe reading: not given
   name -> Amit
   marks -> 78
   city -> Kolkata
"""
