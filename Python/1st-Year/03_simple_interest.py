"""
Program : Simple interest
Idea    : SI = (P x R x T) / 100.
Time    : O(1)
"""

principal, rate, time = map(float, input("Enter principal, rate and time: ").split())

interest = (principal * rate * time) / 100

print(f"Simple interest = {interest:.2f}")
print(f"Total amount = {principal + interest:.2f}")

"""
OUTPUT
------
Enter principal, rate and time: 1000 5 2
Simple interest = 100.00
Total amount = 1100.00
"""
