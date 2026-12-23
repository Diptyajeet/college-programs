"""
Program : Trie (prefix tree)
Idea    : Each node is one letter, so words with the same start share the same path.
Time    : O(length of the word)
"""

class Trie:
    def __init__(self):
        self.child = {}             # letter -> next Trie node
        self.is_word = False        # True = a word ends here

    def insert(self, word):
        node = self
        for ch in word:
            if ch not in node.child:
                node.child[ch] = Trie()
            node = node.child[ch]
        node.is_word = True

    def walk(self, text):
        """Follows the letters. None means the path does not exist."""
        node = self
        for ch in text:
            if ch not in node.child:
                return None
            node = node.child[ch]
        return node

    def has_word(self, text):
        node = self.walk(text)
        return node is not None and node.is_word

    def has_prefix(self, text):
        return self.walk(text) is not None


t = Trie()
for word in ["car", "card", "care"]:
    t.insert(word)
print("Words: car card care")

for s in ["car", "ca", "dog"]:
    word = "Yes" if t.has_word(s) else "No"
    prefix = "Yes" if t.has_prefix(s) else "No"
    print(f"{s}: word = {word}, prefix = {prefix}")

"""
OUTPUT
------
Words: car card care
car: word = Yes, prefix = Yes
ca: word = No, prefix = Yes
dog: word = No, prefix = No
"""
