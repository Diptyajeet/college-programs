"""
Program : Cryptography: substitution and transposition
Idea    : Caesar replaces each letter with one 3 places ahead. Rail fence only changes the order of letters.
Time    : O(n)
"""

def caesar(text, key):
    result = ""
    for ch in text:
        if ch.isupper():            # letters A-Z only
            # % 26: after Z comes A
            result += chr((ord(ch) - ord("A") + key) % 26 + ord("A"))
        else:
            result += ch
    return result


def rail_fence(text):
    """2 rails: even positions first, then odd positions."""
    return text[0::2] + text[1::2]      # [start::step]


def rail_fence_decrypt(secret):
    half = (len(secret) + 1) // 2
    text = [""] * len(secret)
    text[0::2] = secret[:half]
    text[1::2] = secret[half:]
    return "".join(text)


text = "HELLOWORLD"
print("Plain text: ", text)

secret = caesar(text, 3)                # a negative key decrypts
print("Caesar:     ", secret, "->", caesar(secret, -3))

secret = rail_fence(text)
print("Rail fence: ", secret, "->", rail_fence_decrypt(secret))

"""
OUTPUT
------
Plain text:  HELLOWORLD
Caesar:      KHOORZRUOG -> HELLOWORLD
Rail fence:  HLOOLELWRD -> HELLOWORLD
"""
