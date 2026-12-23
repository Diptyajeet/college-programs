"""
Program : Prime number check
Idea    : A prime has no divisor from 2 up to its square root.
Time    : O(sqrt n)
"""

def is_prime(n):
    if n <= 1:
        return False                # 0, 1 and negatives are not prime

    i = 2
    while i * i <= n:               # i*i <= n means i <= sqrt(n)
        if n % i == 0:
            return False            # found a divisor, stop here
        i += 1
    return True


n = int(input("Enter a number: "))
if is_prime(n):
    print(n, "is prime")
else:
    print(n, "is not prime")

"""
OUTPUT
------
Enter a number: 29
29 is prime
"""
