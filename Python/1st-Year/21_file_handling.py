"""
Program : Write to a file and read it back
Idea    : Open -> write -> close, then open -> read -> close.
Time    : O(n)
"""

import os

# "with" closes the file by itself, even if there is an error
with open("notes.txt", "w") as f:       # "w" = write (creates the file)
    f.write("Hello MAKAUT\n")
    f.write("Python file handling is easy\n")

with open("notes.txt", "a") as f:       # "a" = append (add at the end)
    f.write("This line was added later\n")

count = 0
with open("notes.txt", "r") as f:       # "r" = read
    for line in f:
        count += 1
        print(f"{count}: {line.strip()}")   # strip() removes the \n
print("Total lines =", count)

os.remove("notes.txt")                  # delete the practice file

"""
OUTPUT
------
1: Hello MAKAUT
2: Python file handling is easy
3: This line was added later
Total lines = 3
"""
