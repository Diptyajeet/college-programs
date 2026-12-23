"""
Program : Uppercase, lowercase or neither
Idea    : Characters are stored as numbers (ASCII): A-Z is 65-90 and a-z is 97-122.
Time    : O(1)
"""

ch = input("Enter a character: ")

print("ASCII value =", ord(ch))     # ord() gives the number behind a character

if "a" <= ch <= "z":                # Python allows this short form
    print(ch, "is lowercase")
elif "A" <= ch <= "Z":
    print(ch, "is uppercase")
else:
    print(ch, "is not an alphabet")

"""
OUTPUT
------
Enter a character: g
ASCII value = 103
g is lowercase
"""
