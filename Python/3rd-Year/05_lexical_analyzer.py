"""
Program : Compiler: simple lexical analyzer
Idea    : Read characters and group them into tokens: keyword, identifier, number, operator, symbol.
Time    : O(n)
"""

import re                           # regular expressions find text patterns

KEYWORDS = {"int", "float", "if", "else", "while", "return"}

# (token name, pattern)
RULES = [
    ("Number", r"\d+"),
    ("Identifier", r"[A-Za-z_]\w*"),
    ("Operator", r"[+\-*/=<>]"),
    ("Space", r"\s+"),
    ("Symbol", r"."),               # anything else
]
# (?P<Name>...) gives a name to each pattern, | means OR
pattern = "|".join(f"(?P<{name}>{rule})" for name, rule in RULES)

code = "int total = a1 + 25;"
print("Code:", code)
for match in re.finditer(pattern, code):
    kind, text = match.lastgroup, match.group()
    if kind == "Space":
        continue                    # ignore spaces
    if text in KEYWORDS:
        kind = "Keyword"
    print(f"{kind:<10} {text}")

"""
OUTPUT
------
Code: int total = a1 + 25;
Keyword    int
Identifier total
Operator   =
Identifier a1
Operator   +
Number     25
Symbol     ;
"""
