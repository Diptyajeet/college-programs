"""
Program : Decorators
Idea    : A decorator wraps a function to add work before or after it, without changing its code.
"""

from functools import lru_cache, wraps


def show_call(func):
    """Takes a function and gives back a new function with extra work."""
    @wraps(func)                            # keeps the original name
    def wrapper(*args, **kwargs):           # accepts any arguments
        print(f"Calling {func.__name__}{args}")
        result = func(*args, **kwargs)      # run the original function
        print("Result:", result)
        return result
    return wrapper


@show_call                                  # same as: add = show_call(add)
def add(a, b):
    return a + b


add(4, 5)

calls = 0


@lru_cache(None)                            # ready-made: remembers old answers
def fibonacci(n):
    global calls
    calls += 1
    return n if n < 2 else fibonacci(n - 1) + fibonacci(n - 2)


print("fibonacci(30) =", fibonacci(30))
print("Function calls =", calls, "(without the cache: more than 2 million)")

"""
OUTPUT
------
Calling add(4, 5)
Result: 9
fibonacci(30) = 832040
Function calls = 31 (without the cache: more than 2 million)
"""
