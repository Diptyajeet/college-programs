"""
Program : Cryptography: RSA
Idea    : Public key (e, n) locks, private key (d, n) unlocks. Tiny primes are used only for learning.
Time    : O(log e) per encryption
"""

from math import gcd

p, q = 61, 53                       # two primes (real RSA uses huge primes)
n = p * q
phi = (p - 1) * (q - 1)

e = 2
while gcd(e, phi) != 1:             # e must have no common factor with phi
    e += 1
d = 1
while d * e % phi != 1:             # d is the inverse of e
    d += 1

message = 65
cipher = pow(message, e, n)         # (message ^ e) % n
plain = pow(cipher, d, n)           # (cipher ^ d) % n

print(f"Public key  (e, n) = ({e}, {n})")
print(f"Private key (d, n) = ({d}, {n})")
print("Message =", message)
print("Encrypted =", cipher)
print("Decrypted =", plain)

"""
OUTPUT
------
Public key  (e, n) = (7, 3233)
Private key (d, n) = (1783, 3233)
Message = 65
Encrypted = 1317
Decrypted = 65
"""
