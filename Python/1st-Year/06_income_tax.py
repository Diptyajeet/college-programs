"""
Program : Income tax using slabs
Idea    : Each part of the income is taxed at the rate of its own slab (0%, 5%, 20%, 30%). Slabs are for practice only.
Time    : O(1)
"""

income = float(input("Enter yearly income: "))
tax = 0

# Start from the highest slab. Tax only the part above the limit,
# then bring income down to that limit for the next slab.
if income > 1000000:
    tax += 0.30 * (income - 1000000)
    income = 1000000
if income > 500000:
    tax += 0.20 * (income - 500000)
    income = 500000
if income > 250000:
    tax += 0.05 * (income - 250000)

print(f"Income tax = {tax:.2f}")

"""
OUTPUT
------
Enter yearly income: 1200000
Income tax = 172500.00
"""
