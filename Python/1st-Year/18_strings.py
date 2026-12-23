"""
Program : String length, reverse, palindrome and vowels
Idea    : A string is a list of characters, so we can visit it with a loop.
Time    : O(n)
"""

word = input("Enter a word: ")

reversed_word = ""
vowels = 0
for ch in word:
    reversed_word = ch + reversed_word      # add each letter at the front
    if ch in "aeiouAEIOU":
        vowels += 1

print("Length =", len(word))
print("Reverse =", reversed_word)           # short way: word[::-1]
print("Vowels =", vowels)

if word == reversed_word:
    print(word, "is a palindrome")
else:
    print(word, "is not a palindrome")

"""
OUTPUT
------
Enter a word: madam
Length = 5
Reverse = madam
Vowels = 2
madam is a palindrome
"""
