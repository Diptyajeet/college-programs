"""
Program : Exception handling
Idea    : try the risky code, except handles the problem, finally always runs.
"""

def divide(a, b):
    try:
        result = a / b
    except ZeroDivisionError:
        print("Cannot divide by zero")
    except TypeError as e:              # e holds the error message
        print("Wrong type:", e)
    else:
        print("Answer =", result)       # only if there was NO error
    finally:
        print("Done")                   # always runs


divide(10, 4)
divide(10, 0)
divide(10, "2")


class LowBalance(Exception):            # our own error
    pass


def withdraw(balance, amount):
    if amount > balance:
        raise LowBalance(f"You have {balance}, but asked for {amount}")
    return balance - amount


try:
    withdraw(500, 900)
except LowBalance as e:
    print("Bank error:", e)

# Common use: check user input
for text in ["42", "4x"]:
    try:
        print("Number:", int(text))
    except ValueError:
        print(text, "is not a number")

"""
OUTPUT
------
Answer = 2.5
Done
Cannot divide by zero
Done
Wrong type: unsupported operand type(s) for /: 'int' and 'str'
Done
Bank error: You have 500, but asked for 900
Number: 42
4x is not a number
"""
